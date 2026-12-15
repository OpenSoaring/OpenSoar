// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#include "UIReceiveBlackboard.hpp"
#include "Interface.hpp"
#include "UIState.hpp"
#include "ActionInterface.hpp"
#include "ApplyVegaSwitches.hpp"
#include "ApplyExternalSettings.hpp"
#include "InfoBoxes/InfoBoxManager.hpp"
#include "Device/MultipleDevices.hpp"
#include "Input/TaskEventObserver.hpp"
#include "Task/ProtectedTaskManager.hpp"
#include "Components.hpp"
#include "BackendComponents.hpp"
#include "FlarmProgressOverlay.hpp"
#include "util/StaticString.hxx"

#ifdef HAVE_REMOTE_STICK
#include "Device/Driver/SteFly/Host.hpp"
#include "Input/InputQueue.hpp"
#endif

#if defined(__linux__) && defined(USE_POLL_EVENT) && !defined(KOBO)
#include "lib/dbus/Connection.hxx"
#include "lib/dbus/TimeDate.hxx"
#include "LogFile.hpp"
#include "system/Error.hxx"
#include "io/UniqueFileDescriptor.hxx"

#include <linux/rtc.h> // for RTC_SET_TIME
#include <sys/ioctl.h>
#include <stdexcept>
#include <time.h> // for clock_settime()
#include <unistd.h> // for geteuid()

/**
 * Set the kernel clock directly, bypassing systemd-timedated.
 */
static void
SetKernelClock(std::chrono::system_clock::time_point t)
{
  const auto usec = std::chrono::duration_cast<std::chrono::microseconds>(
    t.time_since_epoch()).count();
  const struct timespec ts{
    time_t(usec / 1000000),
    long(usec % 1000000) * 1000,
  };
  if (clock_settime(CLOCK_REALTIME, &ts) < 0)
    throw MakeErrno("clock_settime() failed");
}

/**
 * Write the time to the battery-backed real-time clock, in UTC as
 * systemd keeps it by default.  timedated does this as part of
 * SetTime(); when the kernel clock had to be set directly, the RTC
 * would otherwise keep its wrong time until the device reaches an NTP
 * server, and the next start without network would begin with it
 * again.
 */
static void
SetHardwareClock(std::chrono::system_clock::time_point t)
{
  UniqueFileDescriptor fd;
  if (!fd.OpenReadOnly("/dev/rtc0"))
    throw MakeErrno("Failed to open /dev/rtc0");

  const time_t seconds = std::chrono::system_clock::to_time_t(t);
  struct tm tm;
  if (gmtime_r(&seconds, &tm) == nullptr)
    throw std::runtime_error("gmtime_r() failed");

  struct rtc_time rt{};
  rt.tm_sec = tm.tm_sec;
  rt.tm_min = tm.tm_min;
  rt.tm_hour = tm.tm_hour;
  rt.tm_mday = tm.tm_mday;
  rt.tm_mon = tm.tm_mon;
  rt.tm_year = tm.tm_year;

  if (ioctl(fd.Get(), RTC_SET_TIME, &rt) < 0)
    throw MakeErrno("Failed to set the real-time clock");
}
#endif

static TaskEventObserver task_event_observer;

/** Display force last written by the speed-command switch. */
static DisplayMode owned_speed_command_page = DisplayMode::NONE;

/**
 * While Display mode is selected, the page follows the current
 * cruise/climb report.  Releasing the setting clears only that force.
 *
 * @return true when force_display_mode changed
 */
static bool
ApplySpeedCommandDisplay() noexcept
{
  const auto &basic = CommonInterface::Basic();
  const auto setting = CommonInterface::GetComputerSettings()
    .circling.speed_command_switch;
  UIState &ui = CommonInterface::SetUIState();

  DisplayMode want = DisplayMode::NONE;
  if (setting == CirclingSettings::SpeedCommandSwitch::DISPLAY_MODE &&
      !basic.gps.replay) {
    switch (basic.switch_state.SpeedCommandPage()) {
    case SwitchState::FlightMode::CRUISE:
      want = DisplayMode::CRUISE;
      break;

    case SwitchState::FlightMode::CIRCLING:
      want = DisplayMode::CIRCLING;
      break;

    case SwitchState::FlightMode::UNKNOWN:
      break;
    }
  }

  if (want == DisplayMode::NONE) {
    if (owned_speed_command_page == DisplayMode::NONE ||
        ui.force_display_mode != owned_speed_command_page) {
      owned_speed_command_page = DisplayMode::NONE;
      return false;
    }

    ui.force_display_mode = DisplayMode::NONE;
    owned_speed_command_page = DisplayMode::NONE;
    return true;
  }

  if (ui.force_display_mode == want &&
      owned_speed_command_page == want)
    return false;

  ui.force_display_mode = want;
  owned_speed_command_page = want;
  return true;
}

#ifdef HAVE_REMOTE_STICK

/**
 * Turn the system keys of a SteFly device, which the driver noted in
 * the thread of its port, into input events of the main thread.  The
 * event files decide what they do ("type=ne", "STEFLY_POWER_MENU").
 */
static void
ApplySteFlySystemKeys() noexcept
{
  using SteFly::SystemKey;
  static constexpr struct {
    SystemKey key;
    unsigned event;
  } events[] = {
    { SystemKey::APP_SWITCH, NE_STEFLY_APP_SWITCH },
    { SystemKey::APP_HIDE, NE_STEFLY_APP_HIDE },
    { SystemKey::POWER_MENU, NE_STEFLY_POWER_MENU },
  };

  /* several presses between two updates act once: each opens the
     same dialog or does the same thing again */
  for (const auto &i : events)
    if (SteFly::TakeSystemKeyPresses(i.key) > 0)
      InputEvents::processNmea(i.event);
}

#endif

void
UIReceiveSensorData(OperationEnvironment &env)
{
  XCSoarInterface::ReceiveGPS();

  ApplyVegaSwitches();
#ifdef HAVE_REMOTE_STICK
  ApplySteFlySystemKeys();
#endif

  if (ApplySpeedCommandDisplay()) {
    ActionInterface::UpdateDisplayMode();
    ActionInterface::SendUIState();
  }

#if defined(__linux__) && defined(USE_POLL_EVENT) && !defined(KOBO)
  static bool clock_set = false;
  if (const auto &basic = CommonInterface::Basic();
      !clock_set &&
      basic.gps.real &&
      basic.time_available &&
      CommonInterface::Basic().date_time_utc.IsDatePlausible() &&
      geteuid() == 0) {
    /* copy the GPS clock to the system clock if NTP synchronizarion
       hasn't been done yet (maybe because we are airborne and have no
       internet connection); this feature is designed for OpenVario
       where geteuid()==0 */

    clock_set = true;

    try {
      auto connection = ODBus::Connection::GetSystem();
      if (!TimeDate::IsNTPSynchronized(connection)) {
        const auto gps_time =
          CommonInterface::Basic().date_time_utc.ToTimePoint();
        try {
          TimeDate::SetTime(connection, gps_time);
        } catch (...) {
          /* timedated refuses SetTime() while automatic time
             synchronization is switched on, even if systemd-timesyncd
             has never reached a server - which is the normal case on
             an OpenVario without network.  Without a battery-backed
             RTC the clock then resumes at the time it was switched
             off, and log files and NMEA logs carry wrong dates.
             Setting the kernel clock directly does not disturb
             timesyncd: it still corrects the clock when it reaches a
             server. */
          LogError(std::current_exception(),
                   "timedated refused the GPS time, setting the clock "
                   "directly");
          SetKernelClock(gps_time);

          /* a failure here is only logged: the system clock is right
             now, and a board without RTC has no /dev/rtc0 at all */
          try {
            SetHardwareClock(gps_time);
          } catch (...) {
            LogError(std::current_exception(),
                     "Failed to write the GPS time to the RTC");
          }
        }
        LogFormat("System clock set from GPS");
      }
    } catch (...) {
      LogError(std::current_exception(), "Failed to set the system clock from GPS");
    }
  }
#endif

  bool modified = ApplyExternalSettings(env);

  /* Most InfoBoxes are refreshed by calculated updates.  Merge-rate STF
     (MoreData::V_stf) also dirties boxes when availability or value changes.
     Compare as bool so Validity timestamps alone do not thrash redraws. */
  static bool last_stf_available = false;
  static double last_stf = 0;
  const auto &basic = CommonInterface::Basic();
  const bool stf_available = (bool)basic.V_stf_available;
  const bool stf_changed = stf_available != last_stf_available ||
    (stf_available && basic.V_stf != last_stf);
  last_stf_available = stf_available;
  if (stf_available)
    last_stf = basic.V_stf;

  if (modified || !basic.location_available || stf_changed) {
    InfoBoxManager::SetDirty();
    InfoBoxManager::ProcessTimer();
  }

  {
    static bool flarm_progress_visible = false;
    const auto &progress = CommonInterface::Basic().flarm.progress;

    if (progress.available) {
      StaticString<128> msg;
      if (!progress.info.empty())
        msg.Format("FLARM %s: %s (%u%%)",
                   progress.operation.c_str(),
                   progress.info.c_str(),
                   progress.progress);
      else
        msg.Format("FLARM %s (%u%%)",
                   progress.operation.c_str(),
                   progress.progress);

      FlarmProgressOverlay::Show(msg.c_str(), progress.progress);
      flarm_progress_visible = true;
    } else if (flarm_progress_visible) {
      FlarmProgressOverlay::Close();
      flarm_progress_visible = false;
    }
  }
}

void
UIReceiveCalculatedData()
{
  XCSoarInterface::ReceiveCalculated();

  const bool speed_command_page_changed = ApplySpeedCommandDisplay();
  ActionInterface::UpdateDisplayMode();
  if (speed_command_page_changed)
    ActionInterface::SendUIState();
  else
    ActionInterface::ScheduleSendUIState();

  if (backend_components->devices)
    backend_components->devices->NotifyCalculatedUpdate(CommonInterface::Basic(),
                                                        CommonInterface::Calculated());

  if (backend_components->protected_task_manager) {
    const ProtectedTaskManager::Lease lease{*backend_components->protected_task_manager};
    task_event_observer.Check(lease);
  }
}

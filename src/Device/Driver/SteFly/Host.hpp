// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#pragma once

#include <string_view>

/**
 * The host system a SteFly device is attached to, and the system keys
 * that depend on it.
 *
 * Since firmware 4.5.0 (SteFlyRemoteCore 1.5.0) a RemoteStick or
 * RotaryPanel sends the key combination of the system it is attached
 * to for its system keys APP-SWITCH, APP-HIDE and POWER-MENU, and no
 * key at all where that system has no safe combination.  The device
 * cannot find out the system by itself, so the program reports it with
 * "$PSRCS,S,Host,<n>"; the device keeps the value in its EEPROM.
 * Before it sends a system key, the device reports it on the serial
 * line as "$PSRCK,A,AppSwitch", "AppHide" or "PowerMenu", so that the
 * program can do what the system has no key for.
 */
namespace SteFly {

/**
 * The numbers are part of the protocol: the firmware has one table of
 * key combinations per number, and a new system gets the next free
 * number.
 *
 * Android is ANDROID_OS, because the Android build defines the macro
 * ANDROID on the command line, and a value of that name does not
 * compile there.
 */
enum class HostSystem : unsigned {
  /** not reported; the firmware behaves as before 4.5.0 */
  UNKNOWN = 0,
  ANDROID_OS = 1,
  WINDOWS = 2,
  MACOS = 3,
  /** Linux without a graphical session: OpenVario, Kobo, a console */
  LINUX_CONSOLE = 4,
  /** Linux with a desktop that is none of the following */
  LINUX_DESKTOP = 5,
  LINUX_GNOME = 6,
  LINUX_KDE = 7,
  LINUX_XFCE = 8,
};

/** the highest number this program knows */
static constexpr unsigned HOST_SYSTEM_MAX = 8;

enum class SystemKey : unsigned {
  APP_SWITCH,
  APP_HIDE,
  POWER_MENU,
  COUNT,
};

/**
 * Classify a Linux system by its environment: without a Wayland or X11
 * display there is no desktop that could take a key combination, and
 * the desktop is named in XDG_CURRENT_DESKTOP, a colon separated list
 * such as "ubuntu:GNOME".  Each argument may be nullptr.
 */
[[gnu::pure]]
HostSystem
ClassifyLinux(const char *wayland_display, const char *display,
              const char *current_desktop) noexcept;

/**
 * The system this program runs on.  It is determined once, at the
 * first call, because the environment of a running program does not
 * change.
 */
[[gnu::pure]]
HostSystem
GetHostSystem() noexcept;

/**
 * Does the device send no key combination for this key on this
 * system, only the serial message?  Only then the program reacts to
 * the message, or the key would act twice.
 */
[[gnu::const]]
bool
IsSerialOnly(HostSystem host, SystemKey key) noexcept;

/**
 * The name of the system with the given protocol number, for the
 * manage dialog; nullptr for a number this program does not know.
 */
[[gnu::const]]
const char *
GetHostSystemName(unsigned n) noexcept;

/**
 * Parse the key name of a "$PSRCK,A,<name>" message.
 */
bool
ParseSystemKey(std::string_view name, SystemKey &key) noexcept;

/**
 * Note a system key the program shall act on.  Called by the driver,
 * in the thread of the port.
 */
void
NoteSystemKey(SystemKey key) noexcept;

/**
 * Take the system key presses noted since the last call.  Called in
 * the main thread, which turns them into input events.
 *
 * @return the number of presses
 */
unsigned
TakeSystemKeyPresses(SystemKey key) noexcept;

} // namespace SteFly

// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#include "Device/Driver/SteFly/Host.hpp"
#include "TestUtil.hpp"

#include <cstring>

using SteFly::HostSystem;
using SteFly::SystemKey;

static void
TestClassifyLinux()
{
  /* no display: OpenVario, Kobo, a console */
  ok1(SteFly::ClassifyLinux(nullptr, nullptr, nullptr) ==
      HostSystem::LINUX_CONSOLE);
  ok1(SteFly::ClassifyLinux("", "", "GNOME") == HostSystem::LINUX_CONSOLE);

  /* a display, but no desktop name */
  ok1(SteFly::ClassifyLinux(nullptr, ":0", nullptr) == HostSystem::LINUX_DESKTOP);
  ok1(SteFly::ClassifyLinux("wayland-0", nullptr, "") == HostSystem::LINUX_DESKTOP);

  ok1(SteFly::ClassifyLinux("wayland-0", nullptr, "GNOME") ==
      HostSystem::LINUX_GNOME);
  ok1(SteFly::ClassifyLinux(nullptr, ":0", "ubuntu:GNOME") ==
      HostSystem::LINUX_GNOME);
  ok1(SteFly::ClassifyLinux(nullptr, ":0", "KDE") == HostSystem::LINUX_KDE);
  ok1(SteFly::ClassifyLinux(nullptr, ":0", "xfce") == HostSystem::LINUX_XFCE);

  /* only whole names count: "LXQt" contains no desktop of the table */
  ok1(SteFly::ClassifyLinux(nullptr, ":0", "LXQt") == HostSystem::LINUX_DESKTOP);
  ok1(SteFly::ClassifyLinux(nullptr, ":0", "GNOMEISH") == HostSystem::LINUX_DESKTOP);
}

static void
TestSerialOnly()
{
  for (unsigned k = 0; k < unsigned(SystemKey::COUNT); ++k) {
    const SystemKey key = SystemKey(k);
    ok1(SteFly::IsSerialOnly(HostSystem::LINUX_CONSOLE, key));
    ok1(!SteFly::IsSerialOnly(HostSystem::UNKNOWN, key));
    ok1(!SteFly::IsSerialOnly(HostSystem::ANDROID_OS, key));
    ok1(!SteFly::IsSerialOnly(HostSystem::WINDOWS, key));
    ok1(!SteFly::IsSerialOnly(HostSystem::MACOS, key));
    ok1(!SteFly::IsSerialOnly(HostSystem::LINUX_KDE, key));
  }

  ok1(!SteFly::IsSerialOnly(HostSystem::LINUX_DESKTOP, SystemKey::APP_SWITCH));
  ok1(SteFly::IsSerialOnly(HostSystem::LINUX_DESKTOP, SystemKey::APP_HIDE));
  ok1(SteFly::IsSerialOnly(HostSystem::LINUX_DESKTOP, SystemKey::POWER_MENU));

  ok1(!SteFly::IsSerialOnly(HostSystem::LINUX_GNOME, SystemKey::APP_HIDE));
  ok1(SteFly::IsSerialOnly(HostSystem::LINUX_GNOME, SystemKey::POWER_MENU));
  ok1(!SteFly::IsSerialOnly(HostSystem::LINUX_XFCE, SystemKey::APP_SWITCH));
  ok1(SteFly::IsSerialOnly(HostSystem::LINUX_XFCE, SystemKey::POWER_MENU));
}

static void
TestNames()
{
  ok1(std::strcmp(SteFly::GetHostSystemName(1), "Android") == 0);
  ok1(std::strcmp(SteFly::GetHostSystemName(8), "Linux XFCE") == 0);
  ok1(SteFly::GetHostSystemName(9) == nullptr);

  SystemKey key;
  ok1(SteFly::ParseSystemKey("AppSwitch", key) && key == SystemKey::APP_SWITCH);
  ok1(SteFly::ParseSystemKey("AppHide", key) && key == SystemKey::APP_HIDE);
  ok1(SteFly::ParseSystemKey("PowerMenu", key) && key == SystemKey::POWER_MENU);
  ok1(!SteFly::ParseSystemKey("AppSwitch2", key));
}

static void
TestPresses()
{
  ok1(SteFly::TakeSystemKeyPresses(SystemKey::POWER_MENU) == 0);
  SteFly::NoteSystemKey(SystemKey::POWER_MENU);
  SteFly::NoteSystemKey(SystemKey::POWER_MENU);
  ok1(SteFly::TakeSystemKeyPresses(SystemKey::APP_HIDE) == 0);
  ok1(SteFly::TakeSystemKeyPresses(SystemKey::POWER_MENU) == 2);
  ok1(SteFly::TakeSystemKeyPresses(SystemKey::POWER_MENU) == 0);
}

int
main()
{
  plan_tests(10 + 6 * 3 + 7 + 7 + 4);

  TestClassifyLinux();
  TestSerialOnly();
  TestNames();
  TestPresses();

  return exit_status();
}

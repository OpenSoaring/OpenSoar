// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#include "Host.hpp"

#include <array>
#include <atomic>
#include <cstdlib>

namespace SteFly {

static bool
IsSet(const char *value) noexcept
{
  return value != nullptr && *value != '\0';
}

/**
 * Does the colon separated list contain the given name, ignoring the
 * case?  XDG_CURRENT_DESKTOP is "KDE" on Plasma, "XFCE" on Xfce and
 * "GNOME", "ubuntu:GNOME" or "GNOME-Classic:GNOME" on GNOME.
 */
static bool
ListContains(std::string_view list, std::string_view name) noexcept
{
  while (!list.empty()) {
    const auto colon = list.find(':');
    const auto item = list.substr(0, colon);
    list = colon == list.npos ? std::string_view{} : list.substr(colon + 1);

    if (item.size() != name.size())
      continue;

    bool equal = true;
    for (std::size_t i = 0; i < item.size() && equal; ++i) {
      char a = item[i], b = name[i];
      if (a >= 'a' && a <= 'z')
        a = char(a - 'a' + 'A');
      if (b >= 'a' && b <= 'z')
        b = char(b - 'a' + 'A');
      equal = a == b;
    }

    if (equal)
      return true;
  }

  return false;
}

HostSystem
ClassifyLinux(const char *wayland_display, const char *display,
              const char *current_desktop) noexcept
{
  if (!IsSet(wayland_display) && !IsSet(display))
    return HostSystem::LINUX_CONSOLE;

  if (!IsSet(current_desktop))
    return HostSystem::LINUX_DESKTOP;

  const std::string_view desktop{current_desktop};
  if (ListContains(desktop, "GNOME"))
    return HostSystem::LINUX_GNOME;
  if (ListContains(desktop, "KDE"))
    return HostSystem::LINUX_KDE;
  if (ListContains(desktop, "XFCE"))
    return HostSystem::LINUX_XFCE;

  return HostSystem::LINUX_DESKTOP;
}

static HostSystem
DetectHostSystem() noexcept
{
#if defined(ANDROID)
  return HostSystem::ANDROID_OS;
#elif defined(_WIN32)
  return HostSystem::WINDOWS;
#elif defined(__APPLE__)
  return HostSystem::MACOS;
#elif defined(KOBO)
  return HostSystem::LINUX_CONSOLE;
#else
  /* the OpenVario and every other framebuffer or DRM build run
     without WAYLAND_DISPLAY and DISPLAY and end up as a console */
  return ClassifyLinux(std::getenv("WAYLAND_DISPLAY"),
                       std::getenv("DISPLAY"),
                       std::getenv("XDG_CURRENT_DESKTOP"));
#endif
}

HostSystem
GetHostSystem() noexcept
{
  static const HostSystem host = DetectHostSystem();
  return host;
}

bool
IsSerialOnly(HostSystem host, SystemKey key) noexcept
{
  /* the table of the firmware 4.5.0: "nur seriell" there means the
     device sends no key combination and only reports the key */
  switch (host) {
  case HostSystem::LINUX_CONSOLE:
    return true;

  case HostSystem::LINUX_DESKTOP:
    return key != SystemKey::APP_SWITCH;

  case HostSystem::LINUX_GNOME:
  case HostSystem::LINUX_XFCE:
    return key == SystemKey::POWER_MENU;

  case HostSystem::UNKNOWN:
  case HostSystem::ANDROID_OS:
  case HostSystem::WINDOWS:
  case HostSystem::MACOS:
  case HostSystem::LINUX_KDE:
    break;
  }

  return false;
}

const char *
GetHostSystemName(unsigned n) noexcept
{
  /* names of systems and desktops, the same in every language */
  static constexpr const char *names[] = {
    "-",
    "Android",
    "Windows",
    "macOS",
    "Linux console",
    "Linux",
    "Linux GNOME",
    "Linux KDE Plasma",
    "Linux XFCE",
  };
  static_assert(std::size(names) == HOST_SYSTEM_MAX + 1);

  return n <= HOST_SYSTEM_MAX ? names[n] : nullptr;
}

bool
ParseSystemKey(std::string_view name, SystemKey &key) noexcept
{
  if (name == "AppSwitch")
    key = SystemKey::APP_SWITCH;
  else if (name == "AppHide")
    key = SystemKey::APP_HIDE;
  else if (name == "PowerMenu")
    key = SystemKey::POWER_MENU;
  else
    return false;

  return true;
}

/* written in the thread of the port, read in the main thread */
static std::array<std::atomic<unsigned>, unsigned(SystemKey::COUNT)> presses{};

void
NoteSystemKey(SystemKey key) noexcept
{
  presses[unsigned(key)].fetch_add(1, std::memory_order_relaxed);
}

unsigned
TakeSystemKeyPresses(SystemKey key) noexcept
{
  return presses[unsigned(key)].exchange(0, std::memory_order_relaxed);
}

} // namespace SteFly

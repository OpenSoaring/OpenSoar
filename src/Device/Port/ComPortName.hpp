// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#pragma once

#include <string_view>

/**
 * The number of a Windows serial port given by its name, or 0 if the
 * name is not one.
 *
 * OpenSoar names a serial port "COMn", as the Device Manager does, and
 * only the call that opens it uses the device path "\\.\COMn" (see
 * SerialPort::Open()).  Older versions and XCSoar wrote "COMn:" (a
 * leftover of Windows CE) for COM1 to COM9 and "\\.\COMn" from COM10
 * on, and those spellings are still found in existing device settings,
 * so all three are understood here, in upper or lower case.
 *
 * This is the only definition; PortName.hpp includes it for the hotplug
 * code.  A second, out-of-line definition with the same signature broke
 * the one definition rule and left the linker to pick one of the two.
 */
[[gnu::pure]]
constexpr unsigned
ParseComPortNumber(std::string_view name) noexcept
{
  if (name.starts_with("\\\\.\\"))
    name.remove_prefix(4);

  /* Windows does not tell upper from lower case in a device name */
  if (name.size() < 3 ||
      (name[0] != 'C' && name[0] != 'c') ||
      (name[1] != 'O' && name[1] != 'o') ||
      (name[2] != 'M' && name[2] != 'm'))
    return 0;
  name.remove_prefix(3);

  if (name.ends_with(':'))
    name.remove_suffix(1);

  /* Windows numbers its ports up to COM255 */
  if (name.empty() || name.size() > 3)
    return 0;

  unsigned number = 0;
  for (const char ch : name) {
    if (ch < '0' || ch > '9')
      return 0;
    number = number * 10 + unsigned(ch - '0');
  }

  return number;
}

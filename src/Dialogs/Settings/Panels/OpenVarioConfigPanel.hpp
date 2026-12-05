// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#pragma once

#include <memory>

class Widget;

/**
 * The page System > OpenVario: the program the image starts after
 * boot (with the versions installed), the image the device runs with
 * the firmware upgrade behind it, the services sensord and variod as
 * switches and the sensor calibration.  Only OpenVario builds
 * (IS_OPENVARIO) have the page.  Without the image, on a PC with Linux
 * or Windows, it shows the same rows, and their functions say that they
 * are not available.
 */
std::unique_ptr<Widget>
CreateOpenVarioConfigPanel() noexcept;

/**
 * The page OpenVario > File Transfers of the group "OpenVario": the
 * backup of the system to a USB stick and its restore, and the
 * transfers of the Data Management dialog (flight export, data import,
 * backup manager), whose buttons it repeats with the same functions.
 */
std::unique_ptr<Widget>
CreateOpenVarioFileTransferPanel() noexcept;

/**
 * Choose a firmware image and quit for the upgrade, as the image row
 * of System > OpenVario does.
 */
void
OpenVarioUpgradeFirmware() noexcept;

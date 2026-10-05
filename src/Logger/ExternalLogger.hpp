// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#pragma once

#include <cstdint>

class DeviceDescriptor;
struct Declaration;
struct Waypoint;
struct NMEAInfo;

namespace ExternalLogger {

/**
 * The logger's own fix, not a fix merged from another GPS.
 * A location with no quality sentence still counts.
 */
[[gnu::pure]] bool
LoggerHasFix(const NMEAInfo &info) noexcept;

/**
 * @param confirm Ask before each logger. A saved option passes
 * false and reports success without that question. Loggers that
 * have no GPS fix are left alone in that case, and a missing
 * logger stays quiet.
 * @param attempted Device indices already asked. Bits are set as
 * each logger is asked. A logger without a fix, and an LXNAV whose
 * FLARM behind it has not spoken yet, stay clear. Null for the
 * manual button.
 * @return true when a logger accepted the declaration
 */
bool
Declare(const Declaration &decl, const Waypoint *home,
        bool confirm = true, unsigned *attempted = nullptr);

/**
 * Caller is responsible for calling DeviceDescriptor::Borrow() and
 * DeviceDescriptor::Return().
 */
void DownloadFlightFrom(DeviceDescriptor &device);

/**
 * Download the newest flight of the logger (the one just landed)
 * without asking, and add it to the log book.  Errors are not
 * shown: this runs on its own after the landing.
 *
 * Caller is responsible for calling DeviceDescriptor::Borrow() and
 * DeviceDescriptor::Return().
 *
 * @param recorder the recorder as in the A record ("LXVJNI"), to
 * skip a flight downloaded before; nullptr if unknown
 * @return true if a flight was downloaded
 */
bool DownloadNewestFlight(DeviceDescriptor &device, const char *recorder);

/**
 * Download from Recorder 1 or 2 of the logger settings, from the
 * device given there.
 *
 * @param index 0 for Recorder 1, 1 for Recorder 2
 * @param automatic true after the landing: only the newest flight,
 * without questions and without error messages; false: the list of
 * flights, as from the device list
 * @return true if a flight was downloaded (automatic only)
 */
bool DownloadFromRecorder(unsigned index, bool automatic);

/**
 * Is the device of Recorder 1 or 2 configured and connected?
 */
[[gnu::pure]]
bool IsRecorderReady(unsigned index) noexcept;
} // namespace ExternalLogger

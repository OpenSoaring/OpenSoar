// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#pragma once

#include "Logger/GRecord.hpp"
#include "IGCFix.hpp"
#include "io/FileOutputStream.hxx"
#include "io/BufferedOutputStream.hxx"

#include <array>
#include <cstddef>
#include <string_view>

class Path;
struct GPSState;
struct BrokenDateTime;
struct NMEAInfo;
struct GeoPoint;

class IGCWriter {
  FileOutputStream file;
  BufferedOutputStream buffered;

  GRecord grecord;

  IGCFix fix;

  std::array<char, 255> buffer;

public:
  /**
   * Throws on error.
   */
  explicit IGCWriter(Path path);

  /**
   * Selects the constructor that continues an existing file.
   */
  struct Append {};

  /**
   * Continue an IGC file that a restart of the program interrupted.
   * The file must have been prepared with PrepareAppend(), so that it
   * ends with a complete line and has no G record.  The G record that
   * Sign() writes later covers the old records as well, because they
   * are fed into its digest here.
   *
   * Throws on I/O error.
   */
  IGCWriter(Path path, Append);

  /**
   * How much of an interrupted IGC file can be continued: the file up
   * to its last complete line, without a G record at its end.  A
   * power cut can cut the last B record in half, and a normal
   * shutdown has already signed the file; neither may stay in the
   * middle of the continued file.
   *
   * @return the number of bytes to keep, or 0 if @p igc does not
   * look like an IGC file (it must start with an A record)
   */
  [[gnu::pure]]
  static std::size_t FindAppendPoint(std::string_view igc) noexcept;

  /**
   * Cut an interrupted IGC file to FindAppendPoint(), so that
   * IGCWriter(path, Append{}) can continue it.  The file is replaced
   * atomically, so a power cut during this leaves the old file.
   *
   * Throws on I/O error.
   *
   * @return false if the file is not an IGC file that can be
   * continued; it is left unchanged then
   */
  static bool PrepareAppend(Path path);

  void Flush() {
    buffered.Flush();
  }

  void Sign();

private:
  /**
   * Finish writing the line.
   */
  void CommitLine(std::string_view line);

  void WriteLine(const char *line);
  void WriteLine(const char *a, const char *b);

  static const char *GetHFFXARecord();
  static const char *GetIRecord();
  static double GetEPE(const GPSState &gps);
  /** Satellites in use if logger fix quality is a valid gps */
  static int GetSIU(const GPSState &gps);

public:
  /**
   * @param logger_id the ID of the logger, consisting of exactly 3
   * alphanumeric characters (plain ASCII)
   */
  void WriteHeader(const BrokenDateTime &date_time,
                   const char *pilot_name,
                   const char *copilot_name,
                   const char *aircraft_model,
                   const char *aircraft_registration,
                   const char *competition_id,
                   const char *logger_id, const char *driver_name,
                   bool simulator);

  void AddDeclaration(const GeoPoint &location, const char *ID);
  void StartDeclaration(const BrokenDateTime &date_time,
                        const int number_of_turnpoints);
  void EndDeclaration();

  void LoggerNote(const char *text);

  /**
   * Note that another device supplies the GPS fix from now on.  The
   * IGC specification allows HFGPS only once, in the header, but an L
   * record anywhere after it (A3, A4.5).
   *
   * @param device the device letter, 'A' to 'H'
   */
  void LogGPSSource(const BrokenTime &time, char device, const char *name);

  /**
   * Note in an L record that the file was continued after a restart
   * of the program, so that a gap in the B records has an
   * explanation.
   */
  void LogResume(const BrokenTime &time);

  void LogPoint(const IGCFix &fix, int epe, int satellites);
  /**
   * @return true if a B record was written
   */
  bool LogPoint(const NMEAInfo &gps_info);
  void LogEvent(const IGCFix &fix, int epe, int satellites, const char *event);
  void LogEvent(const NMEAInfo &gps_info, const char *event);

  void LogEmptyFRecord(const BrokenTime &time);
  void LogFRecord(const BrokenTime &time, const int *satellite_ids);

protected:
  void LogEvent(const BrokenTime &time, const char *event = "");
};

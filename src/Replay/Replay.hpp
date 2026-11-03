// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#pragma once

#include "ui/event/Timer.hpp"
#include "NMEA/Info.hpp"
#include "time/PeriodClock.hpp"
#include "time/Stamp.hpp"
#include "system/Path.hpp"
#include "NmeaReplaySources.hpp"

#include "NMEA/CirclingInfo.hpp"

#include <atomic>
#include <functional>

class DeviceBlackboard;
class Logger;
class ProtectedTaskManager;
class AbstractReplay;
class CatmullRomInterpolator;
class MergeThread;
class CalculationThread;
class JobRunner;
class OperationEnvironment;
class Error;
struct DeviceConfig;
class MultipleDevices;

class Replay final
{
  DeviceBlackboard &device_blackboard;

  /**
   * The devices whose "NMEA output" ports get the replayed sentences
   * and stop passing on the live ones while a replay runs, or nullptr.
   */
  MultipleDevices *const devices;

  UI::Timer timer{[this]{ OnTimer(); }};

  double time_scale = 1;

  /**
   * The option "NMEA output": does the replayed flight go out on the
   * ports with the "NMEA output" driver at all?  Off by default, since
   * most pilots replay a flight only to watch it, and a device behind
   * such a port would otherwise follow the replay unasked.  While it is
   * off, the live data passes on to these ports as without a replay.
   */
  bool nmea_output = false;

  /**
   * The option "current time on the NMEA output" (see NmeaReplay):
   * false sends the replayed sentences with the times recorded in the
   * file, true with the time of now.
   */
  bool output_current_time = false;

  /**
   * The sources of the NMEA log being replayed, with their rank and
   * whether they take part (see NmeaReplaySources).  They belong to
   * the file in #nmea_sources_path and are kept while that file is
   * replayed, also across the jumps back that start it anew; another
   * file starts with its own sources in the order they had in flight.
   */
  NmeaReplaySources nmea_sources;
  AllocatedPath nmea_sources_path = nullptr;

  /**
   * What this replay sends to the "NMEA output" ports besides the
   * replay marker (see OutputState()).
   */
  enum class OutputKind {
    /** an NMEA log: it passes on its own lines (see NmeaReplay) */
    LINES,

    /** an IGC file: position and barometric altitude */
    IGC,

    /** a Larus sensor log: position and the sentences of a Larus */
    SENSOR_LOG,
  } output_kind = OutputKind::LINES;

  /** the flight time of the last sentences built for the output */
  TimeStamp last_output_time = TimeStamp::Undefined();

  AbstractReplay *replay = nullptr;

  Logger *const logger;
  ProtectedTaskManager &task_manager;

  AllocatedPath path = nullptr;

  /**
   * The device configuration passed to Start(), reused when a seek
   * restarts the recording.  The caller's configuration must outlive
   * the replay.
   */
  const DeviceConfig *device_config = nullptr;

  /**
   * The time of day according to replay input.  This is negative if
   * unknown.
   */
  TimeStamp virtual_time;

  /**
   * If this value is not negative, then we're in fast-forward mode:
   * replay is going as quickly as possible.  This value denotes the
   * time stamp when we will stop going fast-forward.  If
   * #virtual_time is negative, then this is the duration, and
   * #virtual_time will be added as soon as it is known.
   */
  TimeStamp fast_forward;

  /**
   * Keeps track of the wall-clock time between two Update() calls.
   */
  PeriodClock clock;

  /**
   * The last NMEAInfo returned by the #AbstractReplay instance.  It
   * is held back until #virtual_time has passed #next_data.time.
   */
  NMEAInfo next_data;

  /**
   * The number of fixes read from the #AbstractReplay since Start().
   * Used to scale the seek progress bar.
   */
  unsigned fixes_read;

  /**
   * Is a seek scanning the recording right now?  While this is set,
   * the #AbstractReplay and the interpolator are in use by the scan,
   * which may run in a worker thread, so they must not be deleted.
   */
  bool seeking = false;

  /**
   * Shall a seek search the contest only every
   * #THIN_CONTEST_INTERVAL of recording time instead of on every
   * fix?  Everything else (trail, statistics, wind, flight phases,
   * the log book) is still computed on every fix.
   */
  bool thin_seek = false;

  /** the recording time of the last fix a seek searched the contest
      on */
  TimeStamp last_contest_solve = TimeStamp::Undefined();

  static constexpr FloatDuration THIN_CONTEST_INTERVAL{60};

  /**
   * Was Stop() called while #seeking?  The scan polls this flag and
   * stops, and the seek then performs the deferred Stop().
   */
  std::atomic<bool> stop_pending{false};

  CatmullRomInterpolator *cli = nullptr;

  /**
   * Cheap parse-only summary of a recording, used to scale the seek
   * progress bar and to find the time of the first fix.
   */
  struct RecordingScan {
    /**
     * The number of lines that will produce replay fixes (IGC B
     * records); 0 if unknown for this file type.
     */
    unsigned fix_lines = 0;

    /**
     * The time of day of the first fix, or undefined if unknown.
     */
    TimeStamp start_time = TimeStamp::Undefined();

    /**
     * The time of day of the last fix, or undefined if unknown.
     */
    TimeStamp end_time = TimeStamp::Undefined();
  };

  /**
   * The scan of #path, filled by the first seek and reused by the
   * following ones; invalidated when Start() loads another file.
   */
  RecordingScan recording_scan;
  bool recording_scan_valid = false;

public:
  Replay(DeviceBlackboard &_device_blackboard,
         Logger *_logger, ProtectedTaskManager &_task_manager,
         MultipleDevices *_devices=nullptr)
    :device_blackboard(_device_blackboard),
     devices(_devices),
     logger(_logger), task_manager(_task_manager) {}

  ~Replay() {
    Stop();
  }

  bool IsActive() const {
    return replay != nullptr;
  }

private:
  bool Update();

public:
  void Stop();

  /**
   * Throws std::runtime_error on error.
   *
   * @param keep_scan retain the recording scan for an internal rewind
   * of the same file. A public open drops it, including a same-path
   * open, so a replaced file is not seeked with the previous bounds.
   */
  void Start(Path _path, const DeviceConfig &device,
             bool keep_scan = false);

  Path GetFilename() const {
    return path;
  }

  double GetTimeScale() const {
    return time_scale;
  }

  bool GetNMEAOutput() const noexcept {
    return nmea_output;
  }

  /** takes effect at once, also in a running replay */
  void SetNMEAOutput(bool value) noexcept;

  bool GetOutputCurrentTime() const noexcept {
    return output_current_time;
  }

  /** takes effect at once, also in a running replay */
  void SetOutputCurrentTime(bool value) noexcept {
    output_current_time = value;
  }

  /**
   * The sources of the NMEA log being replayed; empty for any other
   * replay.  Changes take effect with the next line of the log.
   */
  NmeaReplaySources &GetNmeaSources() noexcept {
    return nmea_sources;
  }

  /**
   * Read the sources of this NMEA log, so that they can be arranged
   * before the replay starts; for any other file, clear them.  Keeps
   * the arrangement if the file is the one already prepared.  Must not
   * be called while a replay runs, whose sources these are.
   */
  void PrepareNmeaSources(Path path) noexcept;

private:
  /**
   * Once per second of the flight: tell the "NMEA output" ports that a
   * replay is running, and send the replayed state as sentences for a
   * replay whose input has none (see #output_kind).
   */
  void OutputState(const NMEAInfo &state) noexcept;

public:
  void SetTimeScale(const double _time_scale) {
    time_scale = _time_scale;
  }

  /**
   * Start fast-forwarding the replay by the specified number of
   * seconds.  This replays the given amount of time from the input
   * time as quickly as possible.  Returns false if unable to fast forward.
   */
  bool FastForward(FloatDuration delta_s) noexcept {
    if (!IsActive())
      return false;

    if (virtual_time.IsDefined()) {
      fast_forward = virtual_time + delta_s;
      return true;
    } else {
      fast_forward = TimeStamp{delta_s};
      return false;
    }
  }

  TimeStamp GetVirtualTime() const noexcept {
    return virtual_time;
  }

  /**
   * Feed every fix from the current replay file through merge and
   * calculation without virtual-time skipping.  For trail testing.
   * Returns the number of fixes processed (0 if replay is inactive or
   * demo mode).  \a merge_thread and \a calc_thread must be suspended.
   */
  unsigned ProcessAllFixes(MergeThread &merge_thread,
                           CalculationThread &calc_thread);

  /**
   * The largest flight minute SeekToFlightElapsedMinutes() accepts,
   * and the upper bound the dialog offers.
   */
  static constexpr unsigned MAX_SEEK_MINUTES = 24 * 60;

  /**
   * Seek to the given number of minutes after the first fix of the
   * current recording, merging every fix into the blackboard.  A
   * target ahead of the current position is reached by scanning
   * forward, keeping the flight state accumulated so far; only a
   * target behind it restarts the recording and replays it from the
   * beginning.  The scan is run through the given #JobRunner, which
   * may report progress and allow cancelling; a cancelled seek keeps
   * the position that was reached.
   */
  bool SeekToFlightElapsedMinutes(unsigned minutes,
                                  MergeThread &merge_thread,
                                  CalculationThread &calculation_thread,
                                  JobRunner &runner) noexcept;

  /**
   * Replay forward from the current position until the flight mode
   * changes to the requested state (circling or cruise).  The scan is
   * run through the given #JobRunner, which may allow cancelling; a
   * cancelled seek keeps the position that was reached.
   *
   * @return false when the recording ends without the requested
   * phase.  Cancellation returns true.
   */
  bool SeekToNextFlightMode(CirclingMode mode,
                            MergeThread &merge_thread,
                            CalculationThread &calculation_thread,
                            JobRunner &runner) noexcept;

  /**
   * Skip the replay forward by the given duration from the current
   * position, applying every fix on the way.  Unlike FastForward(),
   * this jumps immediately instead of playing back faster.  The scan
   * is run through the given #JobRunner, which may report progress
   * and allow cancelling; reaching the end of the recording is not
   * an error.
   */
  bool SeekForward(FloatDuration delta,
                   MergeThread &merge_thread,
                   CalculationThread &calculation_thread,
                   JobRunner &runner) noexcept;

  /**
   * Jump back by the given duration, rounded down to a whole flight
   * minute, through SeekToFlightElapsedMinutes(): the recording
   * restarts and is replayed up to there, so the trail and the
   * statistics stay complete.  A jump beyond the first fix lands on
   * the first fix.
   */
  bool SeekBackward(FloatDuration delta,
                    MergeThread &merge_thread,
                    CalculationThread &calculation_thread,
                    JobRunner &runner) noexcept;

  /**
   * Jump to the takeoff: the first fix after which the computers
   * consider the aircraft flying.  When the takeoff lies behind the
   * current position, the recording restarts first.
   *
   * @return false when the recording ends without a takeoff
   */
  bool SeekToTakeoff(MergeThread &merge_thread,
                     CalculationThread &calculation_thread,
                     JobRunner &runner) noexcept;

  /**
   * Apply the rest of the recording at once, so the whole flight
   * lands in the trail and the statistics, and hold at its end.
   */
  bool SeekToEnd(MergeThread &merge_thread,
                 CalculationThread &calculation_thread,
                 JobRunner &runner) noexcept;

  /**
   * Thin out the work of a seek: the contest is then searched only
   * once per minute of the recording instead of on every fix, which
   * makes long jumps several times faster.  The contest result is
   * completed by the normal calculation after the seek.
   */
  void SetThinSeek(bool _thin_seek) noexcept {
    thin_seek = _thin_seek;
  }

  bool IsThinSeek() const noexcept {
    return thin_seek;
  }

  /** the number of fixes read from the recording so far */
  unsigned GetFixCount() const noexcept {
    return fixes_read;
  }

  bool IsPaused() const noexcept {
    return time_scale <= 0;
  }

  /** is a seek running right now? */
  bool IsSeeking() const noexcept {
    return seeking;
  }

  /**
   * How much of the recording has been played: 0..1, or a negative
   * value when that is unknown.  An IGC file counts its B records,
   * other formats ask their reader.
   */
  [[gnu::pure]]
  double GetProgress() const noexcept;

private:
  /**
   * Fill #recording_scan, reading the file once.  The first 500 ms
   * run on the caller; a longer read continues in \a runner, which
   * can cancel it.  \a cancelled is set when that read is cancelled.
   *
   * @return true when the cache is valid
   */
  bool PrepareRecordingScan(JobRunner &runner, bool &cancelled) noexcept;

  /**
   * Shall the seek search the contest on the fix with this recording
   * time?  Always true unless #thin_seek is set.
   */
  bool IsContestDue(TimeStamp time) noexcept;

  /**
   * Read the next fix from the #AbstractReplay, keeping #fixes_read
   * up to date.  An I/O or parser error ends the recording just like
   * reaching its end, so seeks can be noexcept.
   */
  bool ReadNextFix(NMEAInfo &data) noexcept;

  /**
   * Apply fixes forward from the current position through merge and
   * calculation until the given predicate matches the state after a
   * fix, the recording ends, time warps or the scan is cancelled.
   * The worker threads are suspended while scanning, and the reached
   * position becomes the new playback position.  Call only while the
   * replay is active with a defined #virtual_time and not in demo
   * mode.
   *
   * @param warped set when a genuine backward time jump stops the scan
   * @return true if the predicate matched or the scan was cancelled
   */
  bool ForwardScan(MergeThread &merge_thread,
                   CalculationThread &calculation_thread,
                   JobRunner &runner,
                   std::function<bool(OperationEnvironment &)> matched,
                   bool &warped,
                   CirclingMode *start_phase = nullptr) noexcept;

  /**
   * Scan forward from the current position until the given time of
   * day, showing progress scaled to \a progress_end (usually the
   * target, clamped at the recording end).  Reaching the end of the
   * recording before the target is not an error.
   */
  bool ForwardScanToTime(TimeStamp target_ts, TimeStamp progress_end,
                         MergeThread &merge_thread,
                         CalculationThread &calculation_thread,
                         JobRunner &runner) noexcept;

  void OnTimer();
};

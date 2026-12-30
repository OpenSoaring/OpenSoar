// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

/*
 * FlyingComputer::RestoreTakeoff(): a flight that a restart of the
 * program interrupted keeps its takeoff, and ends with a landing like
 * any other flight.
 */

#include "Computer/FlyingComputer.hpp"
#include "NMEA/FlyingState.hpp"
#include "Engine/Navigation/Aircraft.hpp"
#include "TestUtil.hpp"

using std::chrono::seconds;

static constexpr double TAKEOFF_SPEED = 10;

static const GeoPoint takeoff_location{Angle::Degrees(9.43),
                                       Angle::Degrees(48.69)};
static const GeoPoint restart_location{Angle::Degrees(9.8),
                                       Angle::Degrees(48.9)};

/**
 * Feed @p n seconds of fixes, one per second, starting at @p t.
 *
 * @return the time after the last fix
 */
static TimeStamp
Fly(FlyingComputer &computer, FlyingState &state, TimeStamp t,
    unsigned n, double speed, double altitude)
{
  AircraftState aircraft;
  aircraft.Reset();
  aircraft.location = restart_location;
  aircraft.ground_speed = speed;
  aircraft.altitude = altitude;

  for (unsigned i = 0; i < n; ++i) {
    aircraft.time = t;
    computer.Compute(TAKEOFF_SPEED, aircraft, FloatDuration{1}, state);
    t = t + FloatDuration{1};
  }

  return t;
}

/**
 * Without the restore, the restart itself counts as the takeoff:
 * this is what the restore exists for.
 */
static void
TestWithoutRestore()
{
  FlyingComputer computer;
  computer.Reset();
  FlyingState state;
  state.Reset();

  const TimeStamp restart{seconds{3600}};
  Fly(computer, state, restart, 20, 30, 3000);
  ok1(state.flying);
  ok1(state.takeoff_time == restart);
  ok1(state.takeoff_altitude == 3000);
}

static void
TestRestore()
{
  FlyingComputer computer;
  computer.Reset();
  FlyingState state;
  state.Reset();

  const TimeStamp takeoff{seconds{1000}};
  const TimeStamp restart{seconds{3600}};
  computer.RestoreTakeoff(state, restart, takeoff, takeoff_location, 512);

  ok1(state.flying);
  ok1(!state.on_ground);
  ok1(state.takeoff_time == takeoff);
  ok1(state.takeoff_location == takeoff_location);
  ok1(state.takeoff_altitude == 512);
  ok1(state.flight_time == FloatDuration{2600});
  ok1(!state.release_time.IsDefined());
  ok1(!state.landing_time.IsDefined());

  /* flying on: no new takeoff, the flight time counts from the
     restored takeoff */
  TimeStamp t = Fly(computer, state, restart, 60, 30, 3000);
  ok1(state.flying);
  ok1(state.takeoff_time == takeoff);
  ok1(state.takeoff_altitude == 512);
  ok1(state.flight_time == (t - FloatDuration{1}) - takeoff);

  /* resting: no landing before the moving clock has run down, as
     after a takeoff that the computer has seen itself */
  const TimeStamp landing = t;
  t = Fly(computer, state, t, 20, 0, 480);
  ok1(state.flying);

  t = Fly(computer, state, t, 20, 0, 480);
  ok1(!state.flying);
  ok1(state.landing_time == landing);
  ok1(state.flight_time == landing - takeoff);
  ok1(state.takeoff_time == takeoff);
}

/**
 * A restart on the ground after the landing: the restored flight ends
 * with the landing that follows at once.
 */
static void
TestRestoreOnGround()
{
  FlyingComputer computer;
  computer.Reset();
  FlyingState state;
  state.Reset();

  const TimeStamp takeoff{seconds{1000}};
  const TimeStamp restart{seconds{9000}};
  computer.RestoreTakeoff(state, restart, takeoff, takeoff_location, 512);
  ok1(state.flying);

  Fly(computer, state, restart, 60, 0, 480);
  ok1(!state.flying);
  ok1(state.landing_time == restart);
  ok1(state.on_ground);
}

int
main()
{
  plan_tests(3 + 17 + 4);

  TestWithoutRestore();
  TestRestore();
  TestRestoreOnGround();

  return exit_status();
}

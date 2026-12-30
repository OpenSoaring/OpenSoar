// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#include "IGC/IGCWriter.hpp"
#include "system/FileUtil.hpp"
#include "NMEA/Info.hpp"
#include "io/FileLineReader.hpp"
#include "io/FileOutputStream.hxx"
#include "util/SpanCast.hxx"
#include "util/StringCompare.hxx"
#include "TestUtil.hpp"
#include "util/PrintException.hxx"

#include <cassert>
#include <cstdio>

static void
CheckTextFile(Path path, const char *const* expect)
{
  FileLineReaderA reader(path);

  const char *line;
  while ((line = reader.ReadLine()) != NULL) {
    if (*line == 'G')
      break;

    ok1(*expect != NULL);

    if (StringIsEqual(*expect, "HFFTYFRTYPE:", 12)) {
      ok1(StringIsEqual(line, "HFFTYFRTYPE:", 12));
    } else {
      if (strcmp(line, *expect)) {
        printf("# \"%s\" fails to match with \"%s\"\n", line, *expect);
      }
      ok1(strcmp(line, *expect) == 0);
    }

    ++expect;
  }

  ok1(*expect == NULL);
}

static const char *const expect[] = {
  "AXCSFOO",
  "HFDTE040910",
  "HFFXA050",
  "HFPLTPILOTINCHARGE:Pilot Name",
  "HFCM2CREW2:CoPilot Name",
  "HFGTYGLIDERTYPE:ASK-21",
  "HFGIDGLIDERID:D-1234",
  "HFCIDCOMPETITIONID:34",
  "HFFTYFRTYPE:XCSOAR XCSOAR",
  "HFGPS:bar",
  "HFDTM100DATUM:WGS-1984",
  "I023638FXA3940SIU",
  "C040910112233000000000001",
  "C0000000N00000000ETAKEOFF",
  "C5103117N00742367EBERGNEUSTADT",
  "C5037932N01043567ESUHL",
  "C5103117N00742367EBERGNEUSTADT",
  "C0000000N00000000ELANDING",
  "F112233",
  "B1122385103117N00742367EA004900048700000",
  "E112243my_event",
  "B1122435103117N00742367EA004900048700000",
  "LPLTmy_note",
  "LXCS112248GPS:B FLARM",
  "F112253121701",
  "B1122535103117S00742367WA004900048700000",
  "B1122585103117S00742367WA004900000000000",
  "B1123035103117S00742367WA004900048700000",
  NULL
};

static void
Run(IGCWriter &writer)
{
  static const GeoPoint home(Angle::Degrees(7.7061111111111114),
                             Angle::Degrees(51.051944444444445));
  static const GeoPoint tp(Angle::Degrees(10.726111111111111),
                           Angle::Degrees(50.6322));

  static NMEAInfo i;
  i.clock = i.time = TimeStamp{std::chrono::seconds{1}};
  i.time_available.Update(i.clock);
  i.date_time_utc.year = 2010;
  i.date_time_utc.month = 9;
  i.date_time_utc.day = 4;
  i.date_time_utc.hour = 11;
  i.date_time_utc.minute = 22;
  i.date_time_utc.second = 33;
  i.location = home;
  i.location_available.Update(i.clock);
  i.gps_altitude = 487;
  i.gps_altitude_available.Update(i.clock);
  i.gps_ellipsoid_altitude = 487;
  i.gps_ellipsoid_altitude_available.Update(i.clock);
  i.ProvidePressureAltitude(490);
  i.ProvideBaroAltitudeTrue(400);

  writer.WriteHeader(i.date_time_utc, "Pilot Name", "CoPilot Name", "ASK-21",
                     "D-1234", "34", "FOO", "bar", false);
  writer.StartDeclaration(i.date_time_utc, 3);
  writer.AddDeclaration(home, "Bergneustadt");
  writer.AddDeclaration(tp, "Suhl");
  writer.AddDeclaration(home, "Bergneustadt");
  writer.EndDeclaration();

  writer.LogEmptyFRecord(i.date_time_utc);

  /* no time: no B record, so no L record for a new GPS source */
  NMEAInfo no_time = i;
  no_time.time_available.Clear();
  ok1(!writer.LogPoint(no_time));

  i.date_time_utc.second += 5;
  ok1(writer.LogPoint(i));
  i.date_time_utc.second += 5;
  writer.LogEvent(i, "my_event");
  i.date_time_utc.second += 5;
  writer.LoggerNote("my_note");
  writer.LogGPSSource(i.date_time_utc, 'B', "FLARM");

  int satellites[GPSState::MAXSATELLITES];
  for (unsigned i = 0; i < GPSState::MAXSATELLITES; ++i)
    satellites[i] = 0;

  satellites[2] = 12;
  satellites[4] = 17;
  satellites[7] = 1;

  i.date_time_utc.second += 5;
  writer.LogFRecord(i.date_time_utc, satellites);

  i.location = GeoPoint(Angle::Degrees(-7.7061111111111114),
                        Angle::Degrees(-51.051944444444445));
  writer.LogPoint(i);

  /* A true-zero ellipsoid height must be written as 00000, not
     replaced by AMSL + geoid. */
  i.date_time_utc.second += 5;
  i.gps_ellipsoid_altitude = 0;
  i.gps_ellipsoid_altitude_available.Update(i.clock);
  writer.LogPoint(i);

  /* Unknown ellipsoid height is derived as AMSL + FakeGeoid (0). */
  i.date_time_utc.minute += 1;
  i.date_time_utc.second = 3;
  i.gps_ellipsoid_altitude_available.Clear();
  writer.LogPoint(i);

  writer.Flush();
  writer.Sign();
  writer.Flush();
}

static void
Run(Path path)
{
  IGCWriter writer(path);
  Run(writer);
}

static void
TestIGCFixApplyEllipsoid()
{
  NMEAInfo basic{};
  basic.clock = TimeStamp{std::chrono::seconds{1}};
  basic.time = TimeStamp{std::chrono::seconds{1}};
  basic.time_available.Update(basic.clock);
  basic.date_time_utc.year = 2010;
  basic.date_time_utc.month = 9;
  basic.date_time_utc.day = 4;
  basic.date_time_utc.hour = 11;
  basic.date_time_utc.minute = 22;
  basic.date_time_utc.second = 33;
  basic.location = GeoPoint(Angle::Degrees(7.7061111111111114),
                             Angle::Degrees(51.051944444444445));
  basic.location_available.Update(basic.clock);
  basic.gps_altitude = 487;
  basic.gps_altitude_available.Update(basic.clock);

  IGCFix fix;
  fix.Clear();
  ok1(fix.Apply(basic));
  ok1(!fix.gps_ellipsoid_altitude_available);
  ok1(fix.gps_ellipsoid_altitude == 0);
  ok1(fix.gps_altitude == 487);

  basic.gps_ellipsoid_altitude = 0;
  basic.gps_ellipsoid_altitude_available.Update(basic.clock);
  ok1(fix.Apply(basic));
  ok1(fix.gps_ellipsoid_altitude_available);
  ok1(fix.gps_ellipsoid_altitude == 0);
}

static void
TestFindAppendPoint()
{
  using std::string_view;

  ok1(IGCWriter::FindAppendPoint("") == 0);
  ok1(IGCWriter::FindAppendPoint("B1122385103117N\n") == 0);
  ok1(IGCWriter::FindAppendPoint("AXCSFOO") == 0);

  const string_view complete = "AXCSFOO\nB11223851\n";
  ok1(IGCWriter::FindAppendPoint(complete) == complete.size());

  /* a power cut in the middle of a B record */
  ok1(IGCWriter::FindAppendPoint("AXCSFOO\nB11223851\nB1122") ==
      complete.size());

  /* signed at a normal shutdown */
  ok1(IGCWriter::FindAppendPoint("AXCSFOO\nB11223851\nGabc\nGdef\n") ==
      complete.size());

  /* cut while signing */
  ok1(IGCWriter::FindAppendPoint("AXCSFOO\nB11223851\nGabc\nGd") ==
      complete.size());

  ok1(IGCWriter::FindAppendPoint("AXCSFOO\r\nB11223851\r\nGabc\r\n\r\n") ==
      string_view{"AXCSFOO\r\nB11223851\r\n"}.size());

  ok1(IGCWriter::FindAppendPoint("AXCSFOO\n\n") ==
      string_view{"AXCSFOO\n"}.size());
}

static unsigned
CountLines(Path path, const char *prefix) noexcept
{
  FileLineReaderA reader(path);
  unsigned n = 0;
  const char *line;
  while ((line = reader.ReadLine()) != nullptr)
    if (StringStartsWith(line, prefix))
      ++n;
  return n;
}

/**
 * Continue the signed file of Run() after a restart that cut a B
 * record in half: one file, one valid G record over all of it.
 */
static void
TestResume(Path path)
{
  {
    FileOutputStream file(path, FileOutputStream::Mode::APPEND_EXISTING);
    file.Write(AsBytes(std::string_view{"B11231"}));
    file.Commit();
  }

  const unsigned b_before = CountLines(path, "B") - 1;

  ok1(IGCWriter::PrepareAppend(path));

  {
    IGCWriter writer(path, IGCWriter::Append{});

    static NMEAInfo i;
    i.clock = i.time = TimeStamp{std::chrono::seconds{1}};
    i.time_available.Update(i.clock);
    i.date_time_utc = BrokenDateTime(2010, 9, 4, 11, 25, 0);
    i.location = GeoPoint(Angle::Degrees(7.7061111111111114),
                          Angle::Degrees(51.051944444444445));
    i.location_available.Update(i.clock);
    i.gps_altitude = 1487;
    i.gps_altitude_available.Update(i.clock);

    writer.LogResume(i.date_time_utc);
    writer.LogPoint(i);
    writer.Flush();
    writer.Sign();
    writer.Flush();
  }

  ok1(CountLines(path, "LXCS112500RESUMED AFTER RESTART") == 1);
  ok1(CountLines(path, "B") == b_before + 1);
  ok1(CountLines(path, "G") == GRecord::DIGEST_LENGTH / 16);

  /* the G record stands at the end only */
  {
    FileLineReaderA reader(path);
    bool in_g = false, g_inside = false;
    const char *line;
    while ((line = reader.ReadLine()) != nullptr) {
      if (*line == 'G')
        in_g = true;
      else if (in_g)
        g_inside = true;
    }
    ok1(!g_inside);
  }

  GRecord grecord;
  grecord.Initialize();
  grecord.VerifyGRecordInFile(path);

  /* something that is not an IGC file is left alone */
  const Path other("output/test/not-igc.txt");
  {
    FileOutputStream file(other);
    file.Write(AsBytes(std::string_view{"hello\nworld"}));
    file.Commit();
  }
  ok1(!IGCWriter::PrepareAppend(other));
  ok1(CountLines(other, "world") == 1);
}

int main()
try {
  plan_tests(53 + 2 + 4 + 7 + 9 + 7);

  const Path path("output/test/test.igc");
  File::Delete(path);

  Run(path);

  CheckTextFile(path, expect);

  TestIGCFixApplyEllipsoid();

  GRecord grecord;
  grecord.Initialize();
  grecord.VerifyGRecordInFile(path);

  TestFindAppendPoint();
  TestResume(path);

  return exit_status();
} catch (...) {
  PrintException(std::current_exception());
  return EXIT_FAILURE;
}

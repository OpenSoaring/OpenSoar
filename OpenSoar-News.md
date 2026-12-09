# OpenSoar News

OpenSoar is built ON TOP of XCSoar: every OpenSoar version is the
current XCSoar master plus a small, well-defined stack of OpenSoar
additions (see `OpenSoar-AddOn.md` for the complete list of
differences).  This file therefore lists ONLY the OpenSoar additions
and changes per version - everything the XCSoar base brings along is
documented upstream in `NEWS.txt`.

House rule: as soon as a feature listed here is merged into XCSoar
itself, it stops being an OpenSoar item - it is removed from
`OpenSoar-AddOn.md` and future entries here simply ride along with the
XCSoar base.  Entries marked `[upstream PR]` are already submitted to
XCSoar and expected to disappear from this list.

Only releases are listed.  A test version (vX.Y.Z.tN) shows the
release it is heading for, in whatever state the list has reached.

The pre-7.45 history (OpenSoar 7.43/7.44 with its merge-based
bookkeeping) lives in the old repository and is not repeated here -
7.45.25 is the first release built with the rebase workflow.

---

## OpenSoar 7.45.25 - not released yet

Base: XCSoar master, state of 2026-08-28 (past the 7.45 feature set:
OpenGL rendering on all targets, upstream SkySight, reworked
data-file layout, PEV, dark mode, ...).  The base already contains
the OpenSoar fixes merged upstream in August 2026 (startup exit
code, migration-before-profile-load, CUPX binary mode).

### Test versions

v7.45.25.t2 (not released yet)

* rebased onto current XCSoar master (2026-08-28) - the base now
  includes the two OpenSoar fixes merged upstream (startup exit code,
  migration-before-profile-load); they are no longer OpenSoar deltas
* the CUPX binary-mode fix was retired: upstream fixed the underlying
  problem centrally in April 2026 (FileDescriptor opens O_BINARY),
  the local workaround is obsolete
* startup: the profile dialog is the start screen - it always
  appears, with a countdown (4 s, configurable as "Startup timeout"
  in System > Site Files > System; any input stops it, zero waits);
  `-profile=X` preselects X instead of skipping the dialog; the
  fly/simulator prompt appears only on request (`-ask`; `-simulator`
  still works)
* leaving the program: one power dialog offering Quit / Restart /
  Reboot / Shutdown, each only where the target can actually do it -
  Restart now also on Android, where the app launches a fresh
  instance of itself; quitting gives immediate feedback instead of a
  frozen screen, and the Windows system-menu close uses the same
  dialog.  Wherever XCSoar asks the user to quit and restart by hand
  (profile switch, changed system settings), OpenSoar offers the
  internal restart directly
* device settings out of the profile:
  - system settings of the device (XCSoar behaviour on/off, devices
    in the profile on/off) live in a file outside the data folder,
    so they survive profile changes and do not travel when the data
    folder is copied to another device; settings page under
    System > System
  - the NMEA devices and their ports live in `device_ports.xcd`,
    which is now a JSON file with only the non-default fields; an old
    key=value `device_ports.xcd` is converted automatically, and a
    per-device switch brings back the XCSoar way (ports in the
    profile) for machines that fly with several instrument sets
* file manager: downloads are checked - a repository entry whose
  name has no extension matching its type is refused with a message
  before the download (the file would never appear in any list), and
  after the download the content is compared with the declared type,
  so a "404" web page, an empty file or a wrong file type produces a
  clear error message instead of silent nothing
* frequency card: the OpenSoar frequency list is back as a second way
  next to the checklist links - one small file per competition
  (System > Site Files > Radio frequencies, `*.xcf`), one tap to the
  standby or active frequency.  The plain text list ("Stuttgart
  Info : 128.950") is read unchanged; alternatively the file can be
  JSON with comments shown as a second line.  Reachable via the new
  Info page 4/4, the RemoteStick menu and the `FrequencyCard` event
* German translations for everything above

v7.45.25.t1 (first test version of the rebased OpenSoar)

* complete rebuild on current XCSoar master; all OpenSoar features
  below are re-applied as a clean patch stack on top
* complete rebuild on current XCSoar master; all OpenSoar features
  below are re-applied as a clean patch stack on top
* startup: the profile dialog is the start screen - it always
  appears, with a countdown (4 s, configurable as "Startup timeout"
  in System > Site Files > System; any input stops it, zero waits);
  `-profile=X` preselects X instead of skipping the dialog; the
  fly/simulator prompt appears only on request (`-ask`; `-simulator`
  still works)
* leaving the program: one power dialog offering Quit / Restart /
  Reboot / Shutdown, each only where the target can actually do it -
  Restart also on Android, where the app launches a fresh instance
  of itself; quitting gives immediate feedback instead of a frozen
  screen, and the Windows system-menu close uses the same dialog.
  Wherever XCSoar asks the user to quit and restart by hand (profile
  switch, changed system settings), OpenSoar offers the internal
  restart directly
* device settings out of the profile:
  - system settings of the device (XCSoar behaviour on/off, devices
    in the profile on/off) live in a file outside the data folder,
    so they survive profile changes and do not travel when the data
    folder is copied to another device; settings page under
    System > System
  - the NMEA devices and their ports live in `device_ports.xcd`,
    which is now a JSON file with only the non-default fields; an old
    key=value `device_ports.xcd` is converted automatically, and a
    per-device switch brings back the XCSoar way (ports in the
    profile) for machines that fly with several instrument sets
* file manager: downloads are checked - a repository entry whose
  name has no extension matching its type is refused with a message
  before the download (the file would never appear in any list), and
  after the download the content is compared with the declared type,
  so a "404" web page, an empty file or a wrong file type produces a
  clear error message instead of silent nothing
* frequency card: the OpenSoar frequency list is back as a second way
  next to the checklist links - one small file per competition
  (System > Site Files > Radio frequencies, `*.xcf`), one tap to the
  standby or active frequency.  The plain text list ("Stuttgart
  Info : 128.950") is read unchanged; alternatively the file can be
  JSON with comments shown as a second line.  Reachable via the new
  Info page 4/4, the RemoteStick menu and the `FrequencyCard` event
* vario display page: a big round vario as a page of its own
  (Config > Look > Pages, main area "Vario") - scale ring with
  climb needle, 30 s averager and MacCready markers, speed command
  arc, wind arrow (absolute with North mark while circling, heading
  relative with a glider silhouette in cruise), wind and thermal
  climb / speed to fly read-outs, plus the final glide bar, flight
  mode icon and GPS state known from the map.  All four views
  (centre, top row, bottom row, right margin) are configurable per
  flight state - circling and straight flight separately, stored in
  the profile - through the gear button in the upper right corner of
  the page itself; the choices match the original's view lists
  (arrows, thermal assistants, and eighteen info line values from
  average climb to UTC time).  The design follows
  the display of the Larus frontend project
  (github.com/larus-breeze/sw_frontend_rs) - thanks for the
  inspiration!  The values come from OpenSoar's own computations, so
  the page works with any connected vario - with a Larus sensor box
  it shows that box's values  [upstream PR planned]
* instantaneous wind: sensors that deliver the live wind next to the
  average (Larus PLARW "I" sentence, Anemoi) feed it to the map,
  which now shows two arrows - the average in light blue (gray when
  OpenSoar estimated it itself), the live wind in light green - and
  to the vario display page, whose centre arrow prefers it
* replay: flight sensor logs in the LRSX format (*.lrsx) play
  directly - pick the file in the replay dialog like an IGC or NMEA
  log, no external player needed.  The raw GNSS fixes, pressures,
  supply voltage, g load and (with a D-GNSS compass) the true
  heading feed the replay; vario, wind and circling come from the
  usual computations.  The replay dialog is a tape deck for all
  replay files, its buttons drawn as icons in one row: |< start,
  T/O takeoff, << back 10 minutes (jumps work backwards too), a
  play/pause toggle, >> forward 10 minutes, and >| plays the rest
  at once, so the whole flight lands in the trail and the
  statistics (barogram, distances, speeds).  "Hide" closes only the
  window and leaves the replay running; "Cancel" ends it
* devices
  - SteFly device family: RemoteStick (auto-detected on its own
    device slot, never occupying a user-configurable port) and
    RotaryPanel, incl. Manage dialog (Send/Receive/Restart)
  - Anemoi (RS-Flight) realtime wind driver
  - Becker AR62xx radio driver
  - FreeVario driver
* branding / user interface
  - OpenSoar name, graphics and icons on all screens; start screen
    shows the full version number prominently
  - test versions (vX.Y.Z.tN) use the red "testing" flavor including
    red application icons; releases are green
  - the "what's new" quick guide only appears when the XCSoar base
    version (major.minor) changes - not for every OpenSoar update
  - the About page names OpenSoar and its web site, shows the sponsor
    logo next to the OpenSoar logo, and carries these OpenSoar news
    as a page of its own; logos scale with the display density
* fixes (also submitted to XCSoar)
  - status messages: the same message arriving many times in a row
    (a condition monitor firing behind a modal dialog, say) is shown
    once instead of filling the message window with a hundred
    identical lines
  - weather overlays stayed empty after a fresh CMake build: libtiff
    was configured without zlib, so the DEFLATE compression of the
    downloaded forecast images could neither be written nor read
    ("requested compression method is not configured"); the SkySight
    display now also says in the log why an overlay is missing
  - block images in rich text (checklists, About page) keep their
    physical size on high-density displays instead of shrinking to
    thumbnails; two images on one line are laid out side by side
* OpenVario: the system backup asks which folders of the data
  partition to copy besides the settings (none by default, each with
  its size), always writes a list of all files on the data partition,
  and shows its progress; before, it copied the whole data partition
  without a sign of life, which took hours
* OpenVario: Setup > Screen > Touch screen tells the program whether a
  touch panel is connected (the OpenVario cannot detect it); without
  one the controls are drawn for keys and the remote stick, and the
  touch screen calibration is not offered
* download lists: the file manager offers the packages of the current
  OpenSoar release for this platform (stored in "programs"); with
  System > System > Test versions also the test versions and the
  OpenVario test images
* Linux: the installed program shows its translations (it looked for
  xcsoar.mo, but opensoar.mo is installed)
* fixes: the Kobo menu starts OpenSoar from the KoboRoot.tgz (it
  looked for a program called xcsoar)
* infrastructure
  - Windows: native CMake/MSVC build (Visual Studio 2022/2026),
    OpenGL-only; third-party libraries build automatically
  - OpenGL everywhere, also in the make build: TARGET=WIN64 is the
    OpenGL/ANGLE build (upstream's WIN64OPENGL) - the GDI flavor and
    the *OPENGL alias targets are gone.  Without OpenGL there were
    no weather map overlays (SkySight forecasts downloaded fine but
    never appeared)
  - GitHub CI: every release tag builds and publishes the Windows
    package automatically; testing tags become pre-releases
  - downloads: build/cmake/MakeAll.sh builds Android, Win32, Win64,
    Linux and Kobo and collects the packages under names with the
    version - Windows as a zip with the ANGLE DLLs (`make dist`),
    Linux as a Debian package whose libraries apt installs
    (`make deb`), Kobo as KoboRoot.tgz
* German translations for everything above

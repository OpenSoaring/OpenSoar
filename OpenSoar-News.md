# OpenSoar News

OpenSoar v7.47.27 is built on top of XCSoar 7.47, so it brings along
everything that is new in XCSoar 7.47 (see `NEWS.txt`): signing in to
WeGlide with a QR code and its Copilot layers on the map,
SoaringScoring, live tracking with LiveTrack24 again, Open Glider
Network traffic, the restore question for an unfinished flight, the
waypoint type filter, seeking in a replay, the full-screen horizon and
much more.  The OpenSoar additions of 7.46.26 are carried over unless
the list below says otherwise; several of them are part of XCSoar now.

OpenSoar is built ON TOP of XCSoar: every OpenSoar release is an
XCSoar release plus a small, well-defined stack of OpenSoar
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

## OpenSoar 7.47.27 - not released yet

Base: XCSoar 7.47 of 2026-12-06, the release (see `NEWS.txt`, the
one of XCSoar 7.47, unchanged).  This list names what changed in
OpenSoar since 7.46.26.2; the fixes of 7.46.26.1 and 7.46.26.2 are
part of 7.47.27 as well, and everything listed for 7.46.26 and
7.45.25 is still part of OpenSoar unless it is named here.

* now part of XCSoar and therefore no longer OpenSoar items: the
  instantaneous wind of an external sensor as a second arrow on the
  map, the keys of the airspace warning banner, the symbols of the
  on-screen keyboard, the keyboard layout of libinput and xkb on the
  console, and the one pixel airspace outlines drawn as closed lines
  on Android; settings no longer ask for a restart when the
  configuration is closed, because XCSoar applies them at once (the
  OpenVario switch "Touch screen", which still needs one, offers the
  restart itself)
* replay: the tape deck stays (|< start, T/O takeoff, << back and >>
  forward 10 minutes, play/pause, >| the rest at once), but every jump
  now sends the fixes on the way through the computers, so that the
  trail, the statistics, the wind and the flight phases stay complete;
  a long jump shows its progress and can be cancelled.  Below the deck
  are jumps to the next thermal, to the next glide and to a flight
  minute
* replay: the option "Fast jumps" (on by default) searches the contest
  only once per minute of the flight during a jump, which makes a jump
  over a long flight several times faster; the contest is completed
  after the jump
* replay: the NMEA log lines carry the time, the slot letter and the
  driver of their device, and an NMEA log is replayed device by device:
  "Data sources" in the replay options lists the devices of the log,
  which can be switched off and moved up or down while the replay runs
* replay: when switched on in the replay options ("NMEA output"), the
  replayed flight goes out on the ports with the driver "NMEA Out" - an
  NMEA log line by line, an IGC file as position and barometric
  altitude, a Larus sensor log as the sentences of a Larus, each with a
  replay marker and with the original or the current time; meanwhile
  the live data is not passed on to these ports
* input: the STF switch of 7.44 is back - the keys S (speed to fly),
  V (vario) and T (toggle) of the remote stick set the audio vario to
  that mode and pass it to a Larus or FreeVario; XCSoar's text size
  keys S and T move to D and U.  The switch also has a button again,
  in the menu "Audio / MC" of the OpenVario and on the last
  configuration page elsewhere, and that menu shows the MacCready value
  again
* devices: the hotplug of 7.44 is back - a serial port that is plugged
  in is opened at once and one that is pulled out is closed at once,
  instead of at the next periodic attempt up to a minute later; it also
  works on the OpenVario and the Kobo, on Windows with the OpenGL
  window, and for a SteFly Remote Stick or Rotary Panel plugged in
  while the program runs
* devices: the SteFly devices are asked for their info, settings and
  layout when their manage dialog opens, and the device list looks for
  new SteFly devices whenever it opens
* devices: a SteFly RemoteStick or RotaryPanel with firmware 4.5.0 is
  told the system it is attached to (Android, Windows, macOS, Linux
  with its desktop, or a Linux console such as the OpenVario and the
  Kobo), so that its system keys send the key combinations of that
  system; the manage dialog shows the system.  Where the system has no
  combination for a key, the device reports the key on its serial line
  and OpenSoar acts on it: POWER-MENU opens the power dialog, and the
  event files can bind STEFLY_APP_SWITCH, STEFLY_APP_HIDE and
  STEFLY_POWER_MENU ("type=ne")
* devices: a SteFly device whose firmware sends a heartbeat, every 10 s,
  has its port opened again when it falls silent for 20 s: a USB reset
  of the device, seen behind a USB hub, which Android does not report
  as unplugging, or another app that took the port for a moment -
  Android starts the app that is assigned to the USB device when it is
  plugged in, and with two OpenSoar variants installed both may claim
  it.  Until now the port stayed silent until the device was unplugged,
  while its keys still worked.  An info block that
  arrives without the device name right after opening is asked for
  again, and the manage dialog shows the USB diagnostics of firmware
  4.5.0: slow keys, lost lines and the run in which the host last
  stopped reading
* Android: a USB serial port whose read requests fail - the kernel took
  the interface back after such a USB reset - is reported as failed and
  opened again at once, for every USB device; the UsbSerial library now
  comes from the OpenSoaring fork
* devices: the port monitor has a "Send" button again, which writes a
  typed NMEA sentence to the device, also to a FLARM
* audio: one setting "Audio vario" chooses Off, Program or OpenVario
  (variod); the program's own sound is the default, also on the
  OpenVario, and never both play at once.  The vario volume goes in
  steps of 3 dB, Android has a master volume in Setup > Audio, and
  sensord's 99 m/s without sensors counts as no vario and mutes variod
* audio: the quick menu opens an audio dialog with the master and the
  vario volume as plain bars up to 100 percent, heard at once, each
  with a mute button; a tap on a volume in Setup > Audio opens it too,
  and it closes 10 seconds after the last change
* flight: the session file is stored as grouped JSON and records the
  takeoff with pilot and aircraft, so that a restart in the air keeps
  the real takeoff and the restore question names it; a restored flight
  ends once the aircraft is known to be on the ground.  A flight that is
  continued after a restart keeps its takeoff, so that flight time and
  takeoff altitude no longer start at the moment of the restart, and the
  logger continues the IGC file of the flight instead of beginning a
  second one; trace, barogram, contest and task progress of the time
  before the restart are not restored yet
* horizon: the tapes show the heading and the indicated airspeed, as
  on an attitude indicator, with N, E, S and W on the heading tape; a
  gear button on the horizon chooses what the tapes show.  The heading
  says where it comes from - HDG from a compass, HDG* for the track
  corrected for the wind, TRK* for the track alone - on the horizon and
  in a new Heading InfoBox, which replaces OpenSoar's "True heading"
* vario display page: its settings are behind a gear button on the
  page itself instead of in the configuration and the menu
* map: the airspace fill mode "Thin lines" always fills the airspaces
  that warn or that the glider is inside, so that "Thin lines, fill
  warnings" is no longer a separate entry; the flight mode icon keeps a
  minimum physical size on dense screens
* quick menu: XCSoar's new button "Traffic" has its place, and the log
  book shows in the complete quick menu again (it was hidden behind
  "Arrange InfoBoxes")
* profiles: System > System shows the profile in use and opens the
  profile list; the profiles are shown by their names without ".prf",
  with the cursor on the profile in use
* Android: a mouse wheel or a rotary encoder scrolls and zooms, and
  sets the volume bars; a restart no longer crashes because of a
  second audio vario player
* look: the logo and its title are drawn sharp on narrow screens, the
  white titles carry a light version number, and a page with arrows
  turns to landscape only when the screen is clearly wider than high
* fixes: the German texts of the base map choices are back

## OpenSoar 7.46.26.2 - 2026-12-10

A bugfix release on the base of 7.46.26.1, for pilots who stay on the
7.46 line.  Base: XCSoar 7.46.1 of 2026-10-30, unchanged.

* fixes: on Android the thin airspace borders and other one pixel
  outlines are drawn complete again; they came out with gaps, and on a
  SteFlyNav whole sections of a border were missing
* fixes: airspace borders and topography lines stay sharp while the map
  moves or turns; they are no longer drawn from a cached image that made
  thin lines faint and dashed.  Only the OpenVario keeps that cache,
  because it needs the speed
* the "Thin lines" fill modes draw the outlines one pixel wide; on the
  OpenVario, which still draws from the cache, as wide as a border width
  of 1, so that they stay visible there
* fixes: the airspace warning banner ("Inside: ..." with ACK, Ack Day,
  Clearance and More) stays at the bottom edge of the screen on the
  map, with the menu open and over a dialog; it no longer changes
  places, and the InfoBoxes, the map and the menu buttons move up above
  it while it is shown instead of being covered by it
* fixes: the Becker AR62xx driver sends each frequency command
  complete; a zero byte in a channel number or in the checksum cut it
  short, and the radio ignored it while the program reported success
* OpenVario: the configuration group "OpenVario" is back, for pilots
  who look there for the settings of the device.  System (with a
  button for the firmware upgrade) and Network are the pages of the
  System and Setup groups; File Transfers holds the system backup and
  restore, which leave System > OpenVario for it, and repeats the
  transfers of Data Management.  Every button calls the same function
  as elsewhere, no more the shell commands of the old menu
* OpenVario: the switches of the services name their daemons,
  "Sensors (sensord)" and "Vario data and sound (variod)", and are
  check boxes; variod was called "Audio vario", but it also passes the
  sensor data on to the program, so switching it off now asks first

## OpenSoar 7.46.26.1 - 2026-11-06

A bugfix release on the base of 7.46.26, for pilots who stay on the
7.46 line.  Base: XCSoar 7.46.1 of 2026-10-30, which brings the fixes
of the XCSoar 7.46 branch (see `NEWS.txt`, the one of XCSoar 7.46.1,
unchanged); the OpenSoar additions of 7.46.26 are carried over
unchanged.

* fixes: on OpenGL (Windows, Android, OpenVario) the airspaces, the
  topography and its labels no longer vanish from the map for a moment
  now and then, which happened most often when zoomed out, in replay
  and while panning or zooming

## OpenSoar 7.46.26 - 2026-10-30

Base: XCSoar 7.46 of 2026-10-19 plus the fixes of the XCSoar 7.46
branch up to 2026-10-21 (the map no longer crashes on PowerVR Rogue
tablets while panning with topography).  This list names what changed
in OpenSoar since 7.45.25; everything listed for 7.45.25 is still
part of OpenSoar unless it is named here.  The NEWS.txt of this
release is the one of XCSoar 7.46, unchanged.

* now part of XCSoar and therefore no longer OpenSoar items: the
  InfoBoxGeometry, DarkMode and TextSize input events, the country and
  text filter of the download picker, the backup that leaves out the
  files in use, the angle comparison fix for gcc 15, the retry of a
  Windows serial write that moved no byte, the SDL timers under a
  steady stream of events, and the Android display that reports the
  placeholder 213 dpi (XCSoar now takes the density the device is set
  to whenever the reported value is far from it)
* OpenVario: XCSoar 7.46 moved the display settings from Look >
  Display to Setup > Screen, and the OpenSoar switch "Touch screen"
  moved with them; the page System > OpenVario (program after boot,
  firmware, sensor calibration, backup and restore) stays as it was
* leaving the program: the power dialog shows its actions as a grid
  of buttons as in XCSoar, two per row, and counts down ten seconds to
  the preferred action, which it then carries out: the button with the
  focus, at first the one the dialog was opened for (X shutdown, Q
  quit); moving the focus starts the countdown again, and with the
  focus on Cancel the dialog closes without an action
* restart: the program restarts within the running process again, as
  OpenSoar did up to 7.44, on every target - quicker than a new start,
  and also where nobody would start it again, such as the OpenVario
  test builds on a PC; this holds for the Restart button as well as
  for the restart after activating another profile
* log book: `logbook.csv` and its index `logbook-files.txt` are kept
  directly in the data directory, where a pilot looks for them after a
  flight, instead of between the NMEA logs in "logs"; a log book of
  7.45.25 is moved over the first time it is needed, both files
  together, and only if the data directory holds none yet
* input: the key K steps back through the InfoBox layouts, the
  counterpart of L
* devices: a Larus sensor box can be managed in the device list; the
  dialog shows the firmware version the box sends in $PLARF - thanks
  to Blaubart
* devices: the SteFly Rotary Panel is found by itself like the
  Remote Stick, on a device slot of its own with the driver
  "RotaryPanel"; the slot cannot be edited, and the manage dialog sets
  the key configuration, shows the device information and restarts the
  panel
* devices: the manage dialog of the SteFly Remote Stick and Rotary Panel
  also sets the double click time, the long press time and the mouse
  step of the device (firmware with SteFlyRemoteCore 1.1 or later), and
  it shows the serial number the device reports
* devices: on Windows a serial port is called "COM7" everywhere, also
  from COM10 on, and is opened by its device path, so a device on
  COM10 or above opens again - the SteFly Remote Stick and Rotary Panel
  were found there, but opening the port failed with "file not found";
  the old spellings "COM7:" and "\\.\COM12" in existing settings are
  corrected by themselves
* devices: on Windows the port list shows what is behind a port, e.g.
  "COM3 (USB)" or "COM10 (Larus)" for a paired Bluetooth device, instead
  of the kernel's device name; the incoming port Windows creates next to
  every Bluetooth device is left out, as no device calls in (as in
  OpenSoar 7.44)
* devices: the device list sets the SteFly devices apart from the
  regular ports with a gap and a colour of their own, and names them
  alike, "SteFly Remote Stick" and "SteFly Rotary Panel"
* devices: the manage dialog of the SteFly devices offers the key
  layouts the attached device reports, so the choice matches its
  firmware (the Rotary Panel has no starter key layouts); this needs
  firmware with SteFlyRemoteCore 1.2, older firmware keeps its layout
* SkySight: the live layers (satellite, rain) load their tiles at most
  at tile level 7 - finer levels showed no more detail but cost four
  times the requests against SkySight's download limit per minute; the
  time row shows the time of the live images, "Live (hh:mm)"
* fixes: on the OpenVario the system clock is set from the GPS again.
  systemd refused it while automatic time synchronization was switched
  on, even without network, so the clock resumed at the time the device
  was switched off and OpenSoar.log and the NMEA logs carried dates
  weeks in the past (IGC files and the log book use the GPS time and
  were right); the GPS time is now written to the battery-backed clock
  as well, so a device with a working backup battery starts with the
  right time
* the "what's new" page after an update shows these OpenSoar news of
  the release; it showed the first block of XCSoar's NEWS.txt, which
  named an XCSoar version still in preparation and none of the OpenSoar
  changes
* fixes: on Android, the USB serial library is back at the state of
  XCSoar 7.45.3 - OpenSoar 7.45.25 had fallen back to an older state
  without the shorter latency timer for FTDI adapters, which belongs to
  XCSoar's fix for unreliable FLARM IGC downloads over a USB cable

## OpenSoar 7.45.25 - 2026-10-21

Base: XCSoar 7.45.3 of 2026-09-22, that is XCSoar master as of
2026-08-28 (the 7.45 feature set: OpenGL rendering on all targets,
upstream SkySight, reworked data-file layout, PEV, dark mode, ...)
plus the fixes of 7.45.1 to 7.45.3.  This list names everything
OpenSoar 7.45.25 adds to or changes in XCSoar 7.45.3; the NEWS.txt
of this release is the one of XCSoar 7.45.3, unchanged.  The base
already contains the OpenSoar fixes merged upstream in August 2026
(startup exit code, migration-before-profile-load, CUPX binary mode).

* complete rebuild on XCSoar 7.45.3; all OpenSoar features below are
  re-applied as a clean patch stack on top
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
  restart directly.  On the OpenVario the dialog offers Shutdown
  first, because that is how the instrument is switched off after the
  flight; the keys Q and X open it with the focus on Quit or Shutdown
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
  - on the OpenVario these settings live on the data partition
    (`~/data/.config/opensoar`), so a firmware upgrade keeps them; an
    installation that only has the old folder is moved over once
  - the cache (map tiles, weather files) is no longer kept inside the
    data folder: it goes to `~/data/.cache/OpenSoar` on the OpenVario
    and to `$XDG_CACHE_HOME/OpenSoar` or `~/.cache/OpenSoar` on a Linux
    PC, so it does not travel when the data folder is copied
* OpenVario: the system functions are one page, System > OpenVario,
  instead of the OpenVario menu of OpenSoar 7.44 and the separate
  OpenVarioBaseMenu; WiFi and the data transfer use the regular
  XCSoar pages (Setup > Network, Data Management), so switching
  between XCSoar and OpenSoar on the same device shows the same menus
  [upstream PR]
  - the program the image starts after boot (XCSoar or OpenSoar), each
    choice with the version installed
  - the running image and the firmware upgrade: a click opens the list
    of images in the download directory (`data/download`) and on the
    USB stick, with Download, Delete and a filter for the hardware of
    the device; OpenSoar saves the profile, quits, and the start script
    runs the upgrade on the console
  - sensord and variod as switches; switching a service on restarts
    it and enables it for the next boot, and if it does not stay
    running, the message says why
  - sensor calibration, and backup and restore of the system to a USB
    stick; the backup asks which folders of the data partition to copy
    besides the settings (each with its size, the data folder of the
    program ticked), shows the free space on the stick and refuses to
    start when the folders do not fit, always writes a list of all
    files on the data partition, and shows its progress
  - a USB stick without a partition table (formatted as a whole) is
    found as well
  - Look > Display turns the display and sets the brightness while the
    row changes, so a wrong orientation is seen at once (leaving
    without saving turns it back), calibrates the touch screen and
    keeps the display orientation over a reboot; the SSH server is a
    switch on Setup > Network
  - Look > Display > Touch screen tells the program whether a touch
    panel is connected (the OpenVario cannot detect it); without one
    the controls are drawn for keys and the remote stick, and the
    touch screen calibration is not offered
  - a keyboard attached to the device types lower case letters and all
    symbols in the layout given by XKB_DEFAULT_LAYOUT [upstream PR]
  - its own key, menu and gesture configuration, in files by topic
    (`Data/Input/OpenVario/*.xci`), built in for the OpenVario targets
* map
  - the map is drawn in the Web Mercator projection, the projection of
    slippy map tiles, and the zoom steps are the tile zoom levels, one
    factor of two apart (the map title shows the level, e.g. "Z12"),
    so raster tiles appear pixel for pixel; topography no longer
    drifts away from waypoints and airspaces towards the screen edges
  - a base map per page: terrain and topography, topography only, an
    empty background, or OpenStreetMap tiles, which are downloaded
    while online and kept in the cache
  - much faster at large map scales on OpenGL: topography, airspaces
    and the topography labels are drawn from cached images and only
    redrawn when the view really changes, instead of with every GPS
    fix.  On an OpenVario zoomed out to 737 km the program took one
    full core before and about 9 % now, so the zoom limit for the
    Mali-400 GPU is no longer needed and has been removed (the one for
    the PowerVR GE8300, a driver crash, stays)
  - new airspace fill modes "Thin lines" (no fill, outlines one pixel
    wide) and "Thin lines, fill warnings" (thin outlines, filled only
    where a warning applies or the glider is inside); the altitude
    labels are drawn only up to 100 km screen width, where they can
    still be read
  - a tap on the final glide bar opens the flight setup, which starts
    with the MacCready setting
  - weather and map overlays (SkySight, MBTiles) take their tile level
    from the map, so their tiles are no longer stretched and blurred
  - the flight mode and GPS icons in the corners keep a minimum
    physical size (about 7 mm) on desktop monitors
* glide computer
  - a takeoff starts a new trace and contest: the second flight of a
    session (the next winch launch, a relaunch) no longer counts the
    one before
  - a jump back in time of less than three minutes, which some loggers
    write, no longer ends the flight in the air
  - the release from the tow is looked for only 100 m above the
    takeoff, and a takeoff forgets the final glide of the last flight,
    so the release time of a flight is not set too early
* input
  - InfoBoxGeometry, DarkMode and TextSize input events (from XCSoar
    7.46): change the InfoBox layout, night mode and text size in
    flight, default keys L, N, T and S
  - the Analysis event takes a page name, e.g. "Analysis barograph"
  - with -touchscreen the mouse cursor stays visible on desktops (SDL),
    and Android detects cursor keys at startup, so the first dialog
    already shows its focus
* quick menu: the style "Dynamic" shows a list of its own before the
  flight, in flight and after the landing, follows takeoff and
  landing, and can be switched to the complete list; as many columns
  as fit, every button at its location, scrolling row by row, Quit as
  the last button.  The map display switches moved into the dialog
  "Map Display", "Page settings" replaces the terrain and topography
  toggles.  Several input events files are read in the order of their
  names, one topic per file, on top of XCSoar's unchanged default.xci
* log book: every flight in the Info menu and in `logbook.csv` (a table
  for a spreadsheet) - takeoff and landing with time and place, launch
  and release, crew, aircraft, flight recorder, free and DMSt distance
  with speed and points from the release (the best part between engine
  runs), maximum altitude and the log files.  It is built from the
  recorded IGC files and NMEA logs, one entry per flight from the most
  complete recording, and the files of Recorder 1 and 2 (logger
  settings) win; two minutes after the landing the newest flight is
  downloaded from them.  "Export" copies the log book to a USB stick,
  the WeGlide flight id is noted after the upload.  IGC files go to
  the folder "igc", apart from the NMEA logs in "logs"
* repository and downloads: the download lists also offer the OpenSoar
  repository and the OpenVario images (both on opensoar.de), the
  indexes are fetched again when a download page opens (in test
  versions every time), and every file shows its date and further
  details in a second row; data management and file manager are also
  pages of System in the configuration
* download picker: the list can be filtered by country and by text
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
  the profile - under Config > Look > Vario Display, also reachable
  through the quick menu button "Vario Display" and by a tap on the
  page itself; the choices match the original's view lists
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
* InfoBoxes: OpenSoar's own InfoBoxes are back, numbered from 500 so
  that XCSoar updates never shift them (old OpenSoar profiles keep
  working), with groups of their own in the picker
* devices
  - SteFly device family: RemoteStick (auto-detected on its own
    device slot, never occupying a user-configurable port) and
    RotaryPanel, incl. Manage dialog (Send/Receive/Restart)
  - Anemoi (RS-Flight) realtime wind driver
  - Becker AR62xx radio driver
  - FreeVario driver
  - the RemoteStick is also found at startup on Android and on Linux
    without libudev (OpenVario)
  - a configured device that is not connected is retried once a minute
    and logged once an hour, instead of three log lines every 30
    seconds
  - a Windows serial write that moves no byte (a USB adapter still
    coming up) is retried instead of stopping a debug build
  - the System page lists the devices in use by their drivers (the
    RemoteStick, which has its own slot, is left out) and opens the
    device list
  - display resolutions "140 dpi (5.7", 640x480 px)" and "180 dpi
    (7.0", 1024x600 px)" for devices such as the SteFlyNav, and a
    display resolution for the device itself in the system settings;
    an Android display that reports the placeholder 213 dpi gets the
    density the device is set to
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
  - backup: a running logger no longer fails the whole backup - the
    files being written right now (the NMEA log, the IGC file) are
    left out of the archive and named afterwards; any other
    unreadable file still fails it, and backup and restore refuse
    to run while flying [upstream PR]
  - weather overlays stayed empty after a fresh CMake build: libtiff
    was configured without zlib, so the DEFLATE compression of the
    downloaded forecast images could neither be written nor read
    ("requested compression method is not configured"); the SkySight
    display now also says in the log why an overlay is missing
  - angle comparison broken by newer compilers: a too-strong
    attribute on Angle::CompareRoughly ("const" instead of "pure" on
    a member function) let gcc 15 drop the store into the compared
    temporary - TestAngle failed, and FAI quadrants from .cup files
    silently became plain sectors; same fix in the histogram and the
    RASP store [upstream PR]
  - SDL event queue: timers no longer starve when events keep
    arriving faster than the timer period - the cached clock was
    only refreshed on an event-free timeout, so on busy displays
    (e.g. Windows/ANGLE) every timer slower than the event stream
    stood still: replay stuck after pause, process timer stalled
  - fix undefined behaviour when a terminal/grid widget grows from
    empty (port monitor crash on MSVC debug builds) [upstream PR]
  - block images in rich text (checklists, About page) keep their
    physical size on high-density displays instead of shrinking to
    thumbnails; two images on one line are laid out side by side
* dialogs: progress bars show their text inside the bar with the
  percentage behind it; the on-screen keyboard has a symbol page, so
  passwords and file names can contain all printable ASCII characters
  [upstream PR]; read-only fields open their full content only where
  the field cuts it off; the takeoff button of the replay shows a
  clearer departure symbol
* download lists: the file manager offers the packages of the current
  OpenSoar release for this platform (stored in "programs"); with
  System > System > Test versions also the test versions and the
  OpenVario test images.  The switch takes effect at once, like a new
  language, which the configuration shows as soon as it is picked
* System > Site Files no longer offers the RASP file; it is chosen on
  the RASP page of the weather settings, which could otherwise be
  overwritten with the old choice
* Linux: the installed program shows its translations (it looked for
  xcsoar.mo, but opensoar.mo is installed)
* fixes: the configuration dialog no longer crashes at the next
  download after it was closed (a page stayed registered with the
  download manager); the Kobo menu starts OpenSoar from the
  KoboRoot.tgz (it looked for a program called xcsoar)
* infrastructure
  - the log is OpenSoar.log, and the logs of the last nine runs are
    kept as OpenSoar-1.log to OpenSoar-9.log
  - map frames that take longer than 300 ms are logged, with the part
    of the drawing that took the time; the log also names the file of
    a TIFF read error
  - make: branded targets and package names from OpenSoar.config,
    OpenVario targets OPENVARIO and CUBIE2, `make install` under the
    program's own name; CI builds Android, Kobo, Linux and macOS as
    well; Android debug builds can be attached to by a debugger
  - Windows: native CMake/MSVC build (Visual Studio 2022/2026),
    OpenGL-only; third-party libraries build automatically; every
    branch builds in a directory and a solution of its own
    (OpenSoar-<branch>), and a build in the directory of another branch
    stops before anything is compiled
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

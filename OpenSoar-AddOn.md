# OpenSoar - differences to XCSoar

*Deutsche Fassung: siehe `OpenSoar-AddOn-de.md`.*

OpenSoar is XCSoar plus a small stack of additions.  This file is the
complete, current list of those differences - if something is not
listed here, it behaves exactly like XCSoar.

House rule: as soon as one of these items is merged into XCSoar, it
is no longer an add-on and gets REMOVED from this list.  Items marked
`[upstream PR]` are already submitted and expected to leave the list.

This version of the list belongs to OpenSoar 7.47.27, which is built
on XCSoar 7.47.

## Additional drivers

| Driver | Manufacturer | Remark |
|:------ |:------------ |:------ |
| **SteFly RemoteStick** | SteFly | stick remote control; auto-detected (USB 1209:8500) on a dedicated device slot - it never occupies one of the user-configurable ports; Manage dialog with key configuration, double click and long press time, mouse step, device information and Restart |
| **SteFly RotaryPanel** | SteFly | rotary control panel; auto-detected (USB 1209:8502) on a dedicated device slot of its own like the RemoteStick, not editable; same Manage dialog as the RemoteStick |
| **Anemoi** | RS-Flight | realtime wind measurement |
| **Becker AR62xx** | Becker | radio driver |
| **FreeVario** | Blaubart | FreeVario protocol |

## Branding and user interface

* OpenSoar name, logos and icons; the start screen shows the full
  version number prominently, the logo is drawn sharp also on narrow
  screens, and the white titles carry a light version number
* test versions (vX.Y.Z.tN) build the red "testing" flavor including
  red application icons - a test installation is recognizable at a
  glance; releases are green
* the "what's new" quick guide appears only when the underlying
  XCSoar base version (major.minor) changes, not for every OpenSoar
  update, and shows the OpenSoar news of the release
* the About page names OpenSoar and its web site, shows the sponsor
  logo next to the OpenSoar logo and carries the OpenSoar news as a
  page of its own

## Startup and leaving the program

* the profile dialog is the start screen: it always appears, with a
  configurable countdown ("Startup timeout"); any input stops the
  countdown, zero waits for the user; `-profile=X` preselects X
* the fly/simulator prompt appears only with the `-ask` command line
  option (`-simulator` works as before)
* one power dialog for leaving: Quit / Restart / Reboot / Shutdown,
  each only where the target can do it (Android: Quit and Restart;
  Kobo and OpenVario: all four; desktop: Quit and Restart); on the
  OpenVario Shutdown comes first, and the keys Q and X open the dialog
  on Quit or Shutdown
* wherever XCSoar asks the user to quit and restart by hand, OpenSoar
  offers the internal restart directly
* a per-device system setting restores the XCSoar behaviour for
  everybody who prefers it

## Device-specific settings outside the profile

* system settings (XCSoar behaviour, devices in the profile, display
  resolution of the device, test versions) live in a file outside the
  data folder - they belong to the device, not to a profile, and do
  not travel when the data folder is copied; the same page shows the
  profile in use and opens the profile list
* the NMEA devices and their ports live in `device_ports.xcd`, a JSON
  file carrying only non-default fields; an old key=value file is
  converted automatically; a switch brings back the XCSoar way
  (ports in the profile) per device
* on the OpenVario these files live on the data partition, so a
  firmware upgrade keeps them
* the cache (map tiles, weather files) is kept outside the data
  folder (`~/data/.cache/OpenSoar` on the OpenVario, the XDG cache
  folder on Linux)

## OpenVario

* the system functions are one configuration page, System >
  OpenVario, instead of a menu of their own and the separate
  OpenVarioBaseMenu; WiFi and data transfer use the regular XCSoar
  pages `[upstream PR]`:
  - which program the image starts after boot (XCSoar or OpenSoar)
  - the running image and the firmware upgrade from the download
    directory or a USB stick, with Download, Delete and a filter for
    the hardware of the device
  - sensord and variod as check boxes named after the daemons
    ("Vario data and sound (variod)": variod also passes the sensor
    data on to the program, so switching it off asks first), sensor
    calibration
* Setup > Screen turns the display and sets the brightness while the
  row changes, calibrates the touch screen and keeps the orientation
  over a reboot; a "Touch screen" switch tells the program whether a
  touch panel is connected; the SSH server is a switch on Setup >
  Network
* the configuration group OpenVario is back for pilots who look
  for the device settings there, with the pages System (the page
  above, with a button for the firmware upgrade), Network and File
  Transfers; every button calls the same function as its counterpart
  elsewhere.  File Transfers holds the backup and restore of the
  system to a USB stick: the folders of the data partition to copy
  are chosen with their sizes, the free space on the stick is shown
  and checked, and the progress is shown; sticks without a partition
  table are found as well.  It also repeats the flight export, the
  data import and the backup manager of Data Management
* own key, menu and gesture configuration for the OpenVario, in input
  files by topic; the menu "Audio / MC" carries the STF switch and the
  MacCready value
* one vario sound at a time, from the program or from variod (see
  Audio); sensord's 99 m/s without sensors counts as no vario and mutes
  variod

## Map

* Web Mercator projection with the tile zoom levels as zoom steps (the
  map title shows the level), so raster tiles appear pixel for pixel
  and topography no longer drifts against waypoints and airspaces
* a base map per page: terrain and topography, topography only, an
  empty background, or OpenStreetMap tiles kept in the cache
* topography, airspaces and their labels are drawn from cached layers
  and redrawn only when the view changes - much faster at large map
  scales, which made the zoom limit for the Mali-400 GPU unnecessary
* the airspace fill mode "Thin lines": outlines one pixel wide (on
  the OpenVario a little wider), with the airspaces filled that warn
  or that the glider is inside
* a tap on the final glide bar opens the flight setup, which starts
  with the MacCready setting
* weather and map overlays take their tile level from the map; the
  flight mode icon keeps a minimum physical size

## Glide computer

* a takeoff starts a new trace and contest, so a relaunch no longer
  counts the flight before
* a short jump back in time in a logger's data no longer ends the
  flight, and the release from the tow is looked for only 100 m above
  the takeoff

## Input and quick menu

* several input events files, read in the order of their names, one
  topic per file, on top of XCSoar's unchanged default.xci
* the quick menu style "Dynamic": a list of its own before the flight,
  in flight and after the landing, following takeoff and landing; as
  many columns as fit, every button at its location; the map display
  switches in the dialog "Map Display"
* the STF switch: the keys S (speed to fly), V (vario) and T (toggle)
  of the remote stick set the audio vario to that mode and pass it to a
  Larus or FreeVario; XCSoar's text size keys S and T are D and U in
  OpenSoar; the switch has a button in the menu as well
* the quick menu holds the log book and opens the audio dialog
* the Analysis event takes a page name; the key K steps back through
  the InfoBox layouts; with -touchscreen the mouse cursor stays
  visible on desktops
* Android: a mouse wheel or a rotary encoder scrolls and zooms, and
  sets the volume bars

## Log book

* every flight in the Info menu and in `logbook.csv` in the data
  directory: takeoff and landing, launch and release, crew, aircraft,
  flight recorder, free and DMSt distance with speed and points,
  maximum altitude and the log files; built from the recorded IGC
  files and NMEA logs, with the files of Recorder 1 and 2 taking
  precedence, exportable to a USB stick; IGC files go to the folder
  "igc"

## Flight session

* the session file is stored as grouped JSON and records the takeoff
  with pilot and aircraft, so that a restart in the air keeps the real
  takeoff and the restore question names it; a restored flight ends
  once the aircraft is known to be on the ground
* a flight continued after a restart keeps its takeoff (flight time,
  takeoff altitude), and the logger continues its IGC file with an L
  record at the restart instead of beginning a second file

## Vario display page

* a big round vario as a page of its own, after the display of the
  Larus frontend project, with views configurable per flight state
  behind a gear button on the page; it prefers the live wind of a
  sensor such as Larus or Anemoi `[upstream PR planned]`

## Horizon

* the tapes of the full-screen horizon show the heading, with N, E, S
  and W, and the indicated airspeed, as on an attitude indicator; a
  gear button chooses what the tapes show.  The heading says where it
  comes from - HDG from a compass, HDG* for the track corrected for the
  wind, TRK* for the track alone - on the horizon and in the Heading
  InfoBox `[upstream PR]`

## Audio

* one setting "Audio vario" chooses Off, Program or OpenVario
  (variod); the program's own sound is the default, also on the
  OpenVario, and never both play at once
* the vario volume goes in steps of 3 dB; Android has a master volume
  in Setup > Audio
* an audio dialog with the master and the vario volume as plain bars
  up to 100 percent, heard at once, each with a mute button; it opens
  from the quick menu and from a tap on a volume in Setup > Audio

## Replay

* the replay dialog is a tape deck on XCSoar's seek engine: |< start,
  T/O takeoff, << back and >> forward 10 minutes, play/pause, >| the
  rest at once, below it the jumps to the next thermal, the next glide
  and a flight minute; every jump sends the fixes on the way through
  the computers, so that trail, statistics, wind and flight phases
  stay complete
* "Fast jumps" (on by default) searches the contest only once per
  minute of the flight during a jump
* LRSX flight sensor logs play directly, with the winds estimated from
  the raw data
* NMEA log lines carry the time, the slot letter and the driver of
  their device; an NMEA log is replayed device by device, and "Data
  sources" in the replay options switches devices off or moves them
  while the replay runs
* "NMEA output" in the replay options sends the replayed flight to the
  ports with the driver "NMEA Out" - an NMEA log line by line, an IGC
  file as position and barometric altitude, a Larus sensor log as the
  sentences of a Larus - with a replay marker; meanwhile the live data
  is not passed on to these ports

## InfoBoxes

* OpenSoar's own InfoBoxes, numbered from 500 so that XCSoar updates
  never shift them, with groups of their own in the picker

## Devices

* a configured device that is not connected is retried once a minute
  and logged once an hour
* a serial port that is plugged in is opened at once, one that is
  pulled out is closed at once (Linux, OpenVario, Kobo, Windows,
  Android USB); a SteFly RemoteStick or RotaryPanel plugged in while
  the program runs is found the same way
* the System page lists the devices in use (without the RemoteStick
  and the RotaryPanel on their own slots) and opens the device list
* display resolutions for 5.7" and 7" devices such as the SteFlyNav,
  and a display resolution for the device itself in the system
  settings
* a Larus sensor box can be managed in the device list: the dialog
  shows the firmware version the box reported ($PLARF)
* the SteFly devices are asked for their info, settings and key layout
  when their manage dialog opens; the device list looks for new SteFly
  devices whenever it opens
* a SteFly device with firmware 4.5.0 is told the system it is attached
  to, so that its system keys send that system's key combinations;
  where there is none, POWER-MENU opens the power dialog, and the event
  files can bind the NMEA events STEFLY_APP_SWITCH, STEFLY_APP_HIDE and
  STEFLY_POWER_MENU
* a SteFly device that has sent heartbeats and then stays silent for
  20 s gets its port opened again; the manage dialog shows the USB
  diagnostics of firmware 4.5.0
* Android: a USB serial port whose read requests fail, for example
  after a USB reset behind a hub, is opened again at once, for every
  USB device (UsbSerial from the OpenSoaring fork)
* the port monitor has a "Send" button, which writes a typed NMEA
  sentence to the device
* Windows serial ports are labelled with what is behind them, named
  "COMn" and opened by their device path, so that ports from COM10 on
  work as well
* the system clock is set from GPS also when time sync is enabled, and
  written to the real-time clock as well

## Dialogs

* progress bars show their text and percentage inside the bar
* the profiles are shown by their names without ".prf", with the
  cursor on the profile in use
* read-only fields open their full content only where the field cuts
  it off; changing a language, the display orientation, the
  brightness or the test versions switch takes effect at once

## Repository and downloads

* the download lists also offer the OpenSoar repository, the
  OpenVario images and the packages of the current OpenSoar release
  (with System > System > Test versions also the test versions); every
  file shows its date and details in a second row
* repository entries are checked before and after the download: a
  name without an extension matching the declared type is refused
  with a message, and a downloaded file whose content does not match
  the type (a "404" web page, an empty file, the wrong format)
  produces a clear error message
* the RASP file is chosen only on the RASP page of the weather
  settings, no longer in Site Files

## Frequency card

* a small frequency list file per competition (`*.xcf`, selected
  under System > Site Files > Radio frequencies), one tap to the
  standby or active frequency; plain text ("name : frequency") or
  JSON; reachable via Info page 4/4, the RemoteStick menu and the
  `FrequencyCard` input event

## Fixes ahead of upstream

* the same status message arriving many times in a row is shown once
* weather overlays: libtiff is built with zlib, so the compressed
  forecast images can be read
* block images in rich text keep their physical size on high-density
  displays
* the configuration dialog no longer crashes at a later download, the
  Kobo menu starts the program under its own name, and the Linux
  build finds its translations

## Already in XCSoar

These OpenSoar changes were merged into XCSoar and left this list: the
startup exit code and the migration before loading the profile (in
XCSoar 7.45.3), and in XCSoar 7.46 the port monitor fix for empty
grids, the angle comparison broken by gcc 15, the backup that leaves
out files in use, the retried Windows serial write, the download
picker filter by country and text, and the SDL timers that starved
while events kept arriving.  The InfoBoxGeometry, DarkMode and
TextSize input events come from XCSoar 7.46 as well.  XCSoar 7.47
took over the instantaneous wind of an external sensor as a second
arrow on the map, the airspace warning banner at the bottom edge and
its keys, the symbols of the on-screen keyboard, the keyboard layout of
libinput and xkb on the console, the one pixel airspace outlines drawn
as closed lines on Android, and the settings that take effect without
a restart when the configuration is closed.  The former CUPX
binary-mode workaround became obsolete when upstream fixed the
underlying problem centrally.

## Build and release infrastructure

* native Windows build with CMake and Visual Studio (2022/2026),
  OpenGL rendering only; all third-party libraries are built
  automatically as part of the first build; every branch builds in a
  directory and a solution of its own, and a build in the directory
  of another branch stops before anything is compiled
* OpenGL everywhere, also in the make build (TARGET=WIN64 is the
  OpenGL/ANGLE build)
* make: branded targets and package names from `OpenSoar.config`,
  OpenVario targets OPENVARIO and CUBIE2; `MakeAll.sh` builds all
  published targets and collects the packages (Windows zip with the
  ANGLE DLLs, Debian package, KoboRoot.tgz)
* the log is OpenSoar.log with the logs of the last nine runs kept;
  slow map frames are logged with the part that took the time
* GitHub CI builds and publishes the Windows package for every
  release tag; `.tN` tags become pre-releases with the testing flavor
* versioning scheme: `MAJOR.MINOR` follow the XCSoar base version,
  the third number is the OpenSoar release counter, `.tN` marks the
  N-th test version, a numeric fourth field marks a bugfix release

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

The pre-7.45 history (OpenSoar 7.43/7.44 with its merge-based
bookkeeping) lives in the old repository and is not repeated here -
7.45.25 is the first release built with the rebase workflow.

---

## OpenSoar 7.45.25 - not released yet

Base: XCSoar master, state of 2026-08-27 (past the 7.45 feature set:
OpenGL rendering on all targets, upstream SkySight, reworked
data-file layout, PEV, dark mode, ...).

### Test versions

v7.45.25.t2 (not released yet)

* rebased onto current XCSoar master (2026-08-28) - the base now
  includes the two OpenSoar fixes merged upstream (startup exit code,
  migration-before-profile-load); they are no longer OpenSoar deltas
* the CUPX binary-mode fix was retired: upstream fixed the underlying
  problem centrally in April 2026 (FileDescriptor opens O_BINARY),
  the local workaround is obsolete

v7.45.25.t1 (first test version of the rebased OpenSoar)

* complete rebuild on current XCSoar master; all OpenSoar features
  below are re-applied as a clean patch stack on top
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

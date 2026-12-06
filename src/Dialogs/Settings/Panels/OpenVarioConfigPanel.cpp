// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#include "OpenVarioConfigPanel.hpp"
#include "Dialogs/DataManagement/BackupRestorePanel.hpp"
#include "Dialogs/DataManagement/ExportFlightsPanel.hpp"
#include "Dialogs/DataManagement/ImportDataPanel.hpp"
#include "Form/DataField/Boolean.hpp"
#include "Form/Edit.hpp"
#include "io/FileLineReader.hpp"
#include "util/StringCompare.hxx"
#include "Dialogs/Error.hpp"
#include "Dialogs/Message.hpp"
#include "Form/DataField/Enum.hpp"
#include "Interface.hpp"
#include "util/StaticString.hxx"
#include "Language/Language.hpp"
#include "UIGlobals.hpp"
#include "Version.hpp"
#include "Widget/RowFormWidget.hpp"
#include "util/StringAPI.hxx"

/* The functions behind this page belong to the Linux of the OpenVario
   image.  An OpenVario build for another system, above all a test
   build on Windows, shows the same rows, so that the page can be
   tried there; a row then does nothing or says that its function is
   not available. */
#if defined(__linux__) && !defined(__ANDROID__) && !defined(KOBO)
#define HAVE_OPENVARIO_SYSTEM
#endif

#ifdef HAVE_OPENVARIO_SYSTEM
#include "Dialogs/JobDialog.hpp"
#include "Dialogs/ProcessDialog.hpp"
#include "Dialogs/SystemdService.hpp"
#include "Dialogs/WidgetDialog.hpp"
#include "Form/Form.hpp"
#include "Formatter/ByteSizeFormatter.hpp"
#include "Hardware/SystemPower.hpp"
#include "Job/Job.hpp"
#include "LocalPath.hpp"
#include "Operation/Operation.hpp"
#include "OpenVario/Calibrate.hpp"
#include "OpenVario/FirmwareImage.hpp"
#include "OpenVario/FirmwareImagePicker.hpp"
#include "OpenVario/System.hpp"
#include "Profile/Profile.hpp"
#include "UIActions.hpp"
#include "system/Process.hpp"
#include "ui/window/SingleWindow.hpp"

#include <dirent.h>
#include <sys/statvfs.h>
#include <sys/stat.h>
#endif

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

/**
 * The values of "main_app" which ovmenu-ng.sh knows.  The enum ids
 * index this table.
 */
static constexpr const char *main_app_values[] = {
  "xcsoar",
  "OpenSoar",
};

/** how the programs are called on the screen, by the index of
    #main_app_values */
static constexpr const char *main_app_names[] = {
  "XCSoar",
  "OpenSoar",
};

/**
 * The opkg packages each program may come from, by the index of
 * #main_app_values; the image installs one of them.
 */
static constexpr const char *main_app_packages[][2] = {
  { "xcsoar", "xcsoar-testing" },
  { "opensoar", "opensoar-testing" },
};

/**
 * The script of the OpenVario image which copies the system settings
 * and the home directory to the USB stick and back.
 */
static constexpr const char *transfer_system = "/usr/bin/transfer-system.sh";

class OpenVarioConfigPanel final
  : public RowFormWidget {
  /* the rows Prepare() has added, or -1 */
  int main_app_row = -1;
  int sensord_row = -1;
  int variod_row = -1;

  unsigned main_app;

#ifdef HAVE_OPENVARIO_SYSTEM
  std::optional<SystemdService> sensord, variod;
#endif

public:
  OpenVarioConfigPanel() noexcept
    :RowFormWidget(UIGlobals::GetDialogLook()) {}

  /* virtual methods from class Widget */
  void Prepare(ContainerWindow &parent, const PixelRect &rc) noexcept override;
  bool Save(bool &changed) noexcept override;

private:
  void AddService(int &row, const char *id,
                  const char *display_name) noexcept;

  /**
   * The user has ticked or cleared the check box of a service.
   */
  void OnServiceSwitched(int row, const char *id, const char *display_name,
                         bool on) noexcept;
};

/**
 * The entry of #main_app_values for the program that is running.
 * The name is taken from the product token, because the PRODUCT_NAME
 * of the build only reaches a few files such as Version.cpp; elsewhere
 * the macro says "XCSoar" even in a renamed build.
 */
[[gnu::pure]]
static unsigned
RunningApp() noexcept
{
  const std::string_view token{XCSoar_ProductToken};
  const auto name = token.substr(0, token.find(' '));

  for (unsigned i = 0; i < std::size(main_app_values); ++i)
    if (name.size() == std::string_view{main_app_values[i]}.size() &&
        StringIsEqualIgnoreCase(name.data(), main_app_values[i],
                                name.size()))
      return i;

  return 0;
}

/**
 * Which entry of #main_app_values does the image start?  ovmenu-ng.sh
 * accepts "XCSoar" as well as "xcsoar", hence the comparison ignores
 * the case.  A missing or unknown value counts as the running
 * program: the image has started it.
 */
static unsigned
LoadMainApp() noexcept
#ifdef HAVE_OPENVARIO_SYSTEM
try {
  const std::string value = OpenvarioGetMainApp();
  for (unsigned i = 0; i < std::size(main_app_values); ++i)
    if (StringIsEqualIgnoreCase(value.c_str(), main_app_values[i]))
      return i;

  return RunningApp();
} catch (...) {
  return RunningApp();
}
#else
{
  return RunningApp();
}
#endif

/**
 * Tell the pilot that the function behind a row needs the OpenVario
 * image, on a test build on another system or on a PC with Linux.
 */
static void
ShowNotAvailable(const char *caption) noexcept
{
  ShowMessageBox(_("This function is not available on your platform yet."),
                 caption, MB_OK | MB_ICONINFORMATION);
}

/**
 * Is the OpenVario image there, with the scripts and files the rows
 * work with?  Elsewhere they only say that they are not available.
 */
[[gnu::pure]]
static bool
HasOpenVarioImage() noexcept
{
#ifdef HAVE_OPENVARIO_SYSTEM
  return IsOpenVario();
#else
  return false;
#endif
}

#ifdef HAVE_OPENVARIO_SYSTEM

static bool
CheckNotFlying(const char *caption) noexcept
{
  if (!CommonInterface::Calculated().flight.flying)
    return true;

  ShowMessageBox(_("Not available while flying."), caption,
                 MB_OK | MB_ICONWARNING);
  return false;
}

#endif

#ifdef HAVE_OPENVARIO_SYSTEM
/**
 * The exit code that asks ovmenu-ng.sh for a firmware upgrade
 * (START_UPGRADE of ExitValues.hpp, which defines it on the OpenVario
 * targets only).
 */
static constexpr unsigned EXIT_START_UPGRADE = 205;

/**
 * Put the chosen image into $HOME/data/images, copying it from the
 * USB stick first if necessary, in a thread so the progress shows.
 */
class StageFirmwareJob final : public Job {
  const Path image;

public:
  AllocatedPath entry;
  std::exception_ptr error;

  explicit StageFirmwareJob(Path _image) noexcept:image(_image) {}

  void Run(OperationEnvironment &env) override {
    try {
      entry = StageFirmwareImage(image, env);
    } catch (...) {
      error = std::current_exception();
    }
  }
};

/**
 * Let the pilot choose (or download) an image, put it into
 * $HOME/data/images and quit with EXIT_START_UPGRADE.  The upgrade
 * itself cannot run while the program is still on the screen: the
 * script draws on the console and rewrites the root file system.  So
 * ovmenu-ng.sh starts fw-upgrade.sh with the one image it finds in
 * data/images once the program has ended.
 */
void
OpenVarioUpgradeFirmware() noexcept
{
  if (!HasOpenVarioImage()) {
    ShowNotAvailable(_("Upgrade firmware"));
    return;
  }

  if (!CheckNotFlying(_("Upgrade firmware")))
    return;

  const auto image = PickFirmwareImage(_("Upgrade firmware"), nullptr);
  if (image == nullptr)
    return;

  StaticString<0x200> text;
  text.Format(_("Upgrade the firmware to\n%s?\n\n%s quits and the upgrade "
                "starts; the device reboots afterwards."),
              image.GetBase().c_str(), main_app_values[RunningApp()]);
  if (ShowMessageBox(text, _("Upgrade firmware"),
                     MB_OKCANCEL | MB_ICONQUESTION) != IDOK)
    return;

  StageFirmwareJob job{image};
  JobDialog(UIGlobals::GetMainWindow(), UIGlobals::GetDialogLook(),
            _("Upgrade firmware"), job, true);
  if (job.error) {
    ShowError(job.error, _("Upgrade firmware"));
    return;
  }

  if (job.entry == nullptr)
    /* cancelled while copying */
    return;

  /* nothing saves the profile once the upgrade has begun */
  Profile::Save();

  ContainerWindow::SetExitValue(EXIT_START_UPGRADE);
  /* no further "Quit?" question: the pilot has confirmed already */
  UIActions::SignalShutdown(true);
  /* SignalShutdown() closes the main window, but while dialogs are
     open that only cancels the top-most one; ending the event loop
     makes every modal loop return, the configuration dialog
     included, and the regular shutdown then runs with the exit value */
  UIGlobals::GetMainWindow().PostQuit();
}

/**
 * The firmware row starts the upgrade when it is clicked.
 *
 * Signature of WndProperty::EditCallback.
 */
static bool
EditFirmware([[maybe_unused]] const char *caption,
             [[maybe_unused]] DataField &df,
             [[maybe_unused]] const char *help_text) noexcept
{
  OpenVarioUpgradeFirmware();
  return false;
}

/**
 * Run transfer-system.sh with the given action in a process dialog.
 * Each name in #data_folders becomes a "--data" argument, which makes
 * the backup copy that folder of the data partition as well.
 *
 * @param keep_open leave the dialog open after success as well, so
 * that the pilot can read what was copied; otherwise it closes by
 * itself then, and stays open only to show an error
 * @return true if the script succeeded
 */
static bool
RunTransferSystem(const char *caption, const char *action,
                  bool keep_open = false,
                  const std::vector<std::string> &data_folders = {}) noexcept
{
  std::vector<const char *> argv{transfer_system, action};
  for (const auto &name : data_folders) {
    argv.push_back("--data");
    argv.push_back(name.c_str());
  }
  argv.push_back(nullptr);

  int result = EXIT_FAILURE;
  RunProcessDialog(UIGlobals::GetMainWindow(),
                   UIGlobals::GetDialogLook(),
                   caption, argv.data(),
                   [&result, keep_open](int status){
                     result = status;
                     return status == EXIT_SUCCESS && !keep_open ? mrOK : 0;
                   });
  return result == EXIT_SUCCESS;
}

/**
 * Where ovmenu-ng.sh mounts the data partition.  transfer-system.sh
 * takes the folders to back up by their names below this very path.
 */
static constexpr const char *data_partition = "/home/root/data";

struct DataFolder {
  std::string name;
  uint64_t size = 0;

  /** the folder holds the data of this program */
  bool own = false;
};

/**
 * The name of the folder below the data partition that holds the data
 * of this program: ovmenu-ng.sh starts OpenSoar with
 * -datapath=data/OpenSoarData.  Empty if the data lie elsewhere.
 */
static std::string
GetOwnDataFolder() noexcept
{
  char partition[PATH_MAX], data[PATH_MAX];
  if (realpath(data_partition, partition) == nullptr ||
      realpath(GetPrimaryDataPath().c_str(), data) == nullptr)
    return {};

  const std::string_view p{partition}, d{data};
  if (!d.starts_with(p) || d.size() <= p.size() || d[p.size()] != '/')
    return {};

  const auto rest = d.substr(p.size() + 1);
  return std::string{rest.substr(0, rest.find('/'))};
}

/**
 * The size of all files below a directory.  Symbolic links are
 * counted as nothing and not followed, as rsync copies them.
 */
static uint64_t
GetDirectorySize(const std::string &path,
                 OperationEnvironment &env) noexcept
{
  DIR *dir = opendir(path.c_str());
  if (dir == nullptr)
    return 0;

  uint64_t total = 0;
  while (const struct dirent *entry = readdir(dir)) {
    if (env.IsCancelled())
      break;

    if (StringIsEqual(entry->d_name, ".") ||
        StringIsEqual(entry->d_name, ".."))
      continue;

    const std::string child = path + '/' + entry->d_name;
    struct stat st;
    if (lstat(child.c_str(), &st) < 0)
      continue;

    if (S_ISDIR(st.st_mode))
      total += GetDirectorySize(child, env);
    else if (S_ISREG(st.st_mode))
      total += st.st_size;
  }

  closedir(dir);
  return total;
}

/**
 * Find the folders directly below the data partition and their sizes,
 * so that the pilot sees what a backup of each would cost.  Walking a
 * partition of a few gigabytes takes a moment on the SD card, hence a
 * job.
 */
class ListDataFoldersJob final : public Job {
public:
  std::vector<DataFolder> folders;

  /** the free space on the USB stick, if it could be found out */
  std::optional<uint64_t> usb_free;

  void Run(OperationEnvironment &env) override {
    /* a full stick stopped a backup only after half an hour; the
       pilot should see the room there next to the folder sizes */
    struct statvfs st;
    if (statvfs(openvario_usb_stick, &st) == 0)
      usb_free = uint64_t(st.f_bavail) * st.f_frsize;

    DIR *dir = opendir(data_partition);
    if (dir == nullptr)
      return;

    while (const struct dirent *entry = readdir(dir)) {
      /* "lost+found" belongs to the file system, not to the pilot */
      if (StringIsEqual(entry->d_name, ".") ||
          StringIsEqual(entry->d_name, "..") ||
          StringIsEqual(entry->d_name, "lost+found"))
        continue;

      const std::string path = std::string{data_partition} + '/' +
        entry->d_name;
      struct stat st;
      if (lstat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode))
        folders.push_back({entry->d_name, 0});
    }
    closedir(dir);

    std::sort(folders.begin(), folders.end(),
              [](const DataFolder &a, const DataFolder &b){
                return a.name < b.name;
              });

    const std::string own = GetOwnDataFolder();
    for (auto &folder : folders)
      folder.own = folder.name == own;

    for (auto &folder : folders) {
      if (env.IsCancelled())
        return;
      env.SetText(folder.name.c_str());
      folder.size = GetDirectorySize(std::string{data_partition} + '/' +
                                     folder.name, env);
    }
  }
};

/**
 * Lets the pilot tick the folders of the data partition that the
 * system backup copies besides the settings.  Only the data folder of
 * this program is ticked at first, because its profiles, tasks and
 * flights are what a pilot expects to find in a backup; the others,
 * with maps, images and caches, easily come to gigabytes, which take
 * hours on the USB stick.
 */
class DataFolderWidget final : public RowFormWidget {
  const std::vector<DataFolder> &folders;
  const std::optional<uint64_t> usb_free;

  /** the row of the first folder, after the explanation and the
      free space on the stick */
  static constexpr unsigned FIRST_FOLDER = 2;

public:
  DataFolderWidget(const DialogLook &look,
                   const std::vector<DataFolder> &_folders,
                   std::optional<uint64_t> _usb_free) noexcept
    :RowFormWidget(look), folders(_folders), usb_free(_usb_free) {}

  void Prepare([[maybe_unused]] ContainerWindow &parent,
               [[maybe_unused]] const PixelRect &rc) noexcept override {
    AddLabel(_("The settings are always backed up, together with a list "
               "of all files on the data partition.  Tick the folders to "
               "copy as well; large ones take a long time."), 3);

    char free_text[32] = "?";
    if (usb_free)
      FormatByteSize(free_text, sizeof(free_text), *usb_free);
    AddReadOnly(_("Free on the USB stick"), nullptr, free_text);

    for (const auto &folder : folders) {
      char size[32];
      FormatByteSize(size, sizeof(size), folder.size);
      StaticString<256> label;
      label.Format("%s (%s)", folder.name.c_str(), size);
      AddBoolean(label, nullptr, folder.own);
    }
  }

  std::vector<std::string> GetSelected() const noexcept {
    std::vector<std::string> selected;
    for (unsigned i = 0; i < folders.size(); ++i)
      if (GetValueBoolean(FIRST_FOLDER + i))
        selected.push_back(folders[i].name);
    return selected;
  }
};

/**
 * Ask which folders of the data partition go into the backup.
 *
 * @return false if the pilot cancelled the backup
 */
static bool
ChooseDataFolders(std::vector<std::string> &selected) noexcept
{
  const DialogLook &look = UIGlobals::GetDialogLook();

  ListDataFoldersJob job;
  if (!JobDialog(UIGlobals::GetMainWindow(), look,
                 _("System backup"), job, true))
    return false;

  if (job.folders.empty())
    /* no data partition, or nothing on it: just the settings */
    return true;

  TWidgetDialog<DataFolderWidget>
    dialog(WidgetDialog::Auto{}, UIGlobals::GetMainWindow(), look,
           _("System backup"));
  dialog.AddButton(_("Back up"), mrOK);
  dialog.AddButton(_("Cancel"), mrCancel);
  dialog.SetWidget(look, job.folders, job.usb_free);

  if (dialog.ShowModal() != mrOK)
    return false;

  selected = dialog.GetWidget().GetSelected();
  return true;
}

/**
 * transfer-system.sh does not check for the USB stick itself; without
 * one it would copy the backup into the empty mount point on the root
 * file system, or restore from there.
 */
static bool
CheckUsbStick(const char *caption) noexcept
{
  if (OpenvarioIsUsbStickMounted())
    return true;

  ShowMessageBox(_("No USB stick found.  Plug in a USB stick and try "
                   "again."),
                 caption, MB_OK | MB_ICONWARNING);
  return false;
}

static void
BackupSystem() noexcept
{
  if (!HasOpenVarioImage()) {
    ShowNotAvailable(_("System backup"));
    return;
  }

  if (!CheckNotFlying(_("System backup")) ||
      !CheckUsbStick(_("System backup")))
    return;

  std::vector<std::string> data_folders;
  if (!ChooseDataFolders(data_folders))
    return;

  /* the backup contains the profile; it should be the one the pilot
     sees, not the one from the last start */
  Profile::Save();

  RunTransferSystem(_("System backup"), "backup", true, data_folders);
}

/**
 * The restore writes the settings of the system and of both programs
 * back, the profile in the data directory included.  XCSoar must not
 * save its own profile over it afterwards, and the restored system
 * settings only take effect after a restart; so the device restarts
 * right away.
 */
static void
RestoreSystem() noexcept
{
  if (!HasOpenVarioImage()) {
    ShowNotAvailable(_("System restore"));
    return;
  }

  if (!CheckNotFlying(_("System restore")) ||
      !CheckUsbStick(_("System restore")))
    return;

  if (ShowMessageBox(_("This overwrites the settings of the system and "
                       "of both programs with the backup on the USB "
                       "stick.  The device restarts afterwards.  "
                       "Continue?"),
                     _("System restore"),
                     MB_YESNO | MB_ICONQUESTION) != IDYES)
    return;

  if (!RunTransferSystem(_("System restore"), "restore"))
    return;

  Profile::SetModified(false);

  if (!SystemPower::Reboot())
    ShowMessageBox(_("Please restart the device to apply the restored "
                     "settings."),
                   _("System restore"), MB_OK | MB_ICONINFORMATION);
}

#else

void
OpenVarioUpgradeFirmware() noexcept
{
  ShowNotAvailable(_("Upgrade firmware"));
}

static bool
EditFirmware([[maybe_unused]] const char *caption,
             [[maybe_unused]] DataField &df,
             [[maybe_unused]] const char *help_text) noexcept
{
  OpenVarioUpgradeFirmware();
  return false;
}

static void
CalibrateSensors() noexcept
{
  ShowNotAvailable(_("Calibrate sensors"));
}

static void
BackupSystem() noexcept
{
  ShowNotAvailable(_("System backup"));
}

static void
RestoreSystem() noexcept
{
  ShowNotAvailable(_("System restore"));
}

#endif

/**
 * The version of an installed package from the opkg status file, the
 * revision ("-r25.13") left out.  Empty if the package is not
 * installed or the status file cannot be read.
 */
static std::string
GetPackageVersion(const char *package) noexcept
{
  /* where opkg keeps its status on the OpenVario, and on images that
     put it below /usr */
  static constexpr const char *status_files[] = {
    "/var/lib/opkg/status",
    "/usr/lib/opkg/status",
  };

  for (const char *status_file : status_files) {
    try {
      FileLineReaderA reader{Path{status_file}};
      bool in_package = false;
      const char *line;
      while ((line = reader.ReadLine()) != nullptr) {
        if (const char *name = StringAfterPrefix(line, "Package: "))
          in_package = StringIsEqual(name, package);
        else if (in_package)
          if (const char *version = StringAfterPrefix(line, "Version: ")) {
            std::string result = version;
            if (const auto dash = result.rfind('-');
                dash != std::string::npos && dash + 1 < result.size() &&
                result[dash + 1] == 'r')
              result.erase(dash);
            return result;
          }
      }
    } catch (...) {
      /* no such status file; try the next */
    }
  }

  return {};
}

/**
 * "OpenSoar 7.45.25.t04": the name of a program the image can start,
 * with the version installed.  For the running program its own
 * version stands in if opkg does not know it (on a PC, say).
 */
static std::string
MainAppLabel(unsigned i) noexcept
{
  std::string version;
  for (const char *package : main_app_packages[i])
    if (version = GetPackageVersion(package); !version.empty())
      break;

  if (version.empty() && i == RunningApp())
    version = XCSoar_Version;

  std::string label = main_app_names[i];
  if (!version.empty()) {
    label += ' ';
    label += version;
  }
  return label;
}

/**
 * The label of a service row: its name followed by the name of the
 * daemon, "Sensors (sensord)", so that the switch can be told by the
 * name pilots know from the shell and from the earlier OpenVario menu.
 */
static std::string
ServiceLabel(const char *display_name, const char *id) noexcept
{
  std::string label = display_name;
  label += " (";
  label += id;
  label += ')';
  return label;
}

void
OpenVarioConfigPanel::AddService(int &row, const char *id,
                                 const char *display_name) noexcept
{
  bool active = false;
#ifdef HAVE_OPENVARIO_SYSTEM
  auto &service = StringIsEqual(id, "sensord") ? sensord : variod;
  service = FindSystemdService(id);
  if (service) {
    display_name = service->display_name;
    active = IsSystemdServiceActive(*service);
  }
#endif

  /* a check box at the end of the row, so that the label can carry
     the daemon's name; without the service installed the box is still
     there, so the page looks the same everywhere, and says so when it
     is used */
  row = GetRowCount();
  const int this_row = row;
  AddCheckBox(ServiceLabel(display_name, id).c_str(), active,
              [this, this_row, id, display_name](bool on){
                OnServiceSwitched(this_row, id, display_name, on);
              });
}

void
OpenVarioConfigPanel::Prepare(ContainerWindow &parent,
                              const PixelRect &rc) noexcept
{
  RowFormWidget::Prepare(parent, rc);

  /* the program the image starts, each with the version installed */
  main_app = LoadMainApp();
  main_app_row = GetRowCount();
  WndProperty *wp =
    AddEnum(_("Start after boot"),
            _("The program the OpenVario starts when it is switched on.  "
              "The change takes effect with the next start of the "
              "device."));
  auto &df = *(DataFieldEnum *)wp->GetDataField();
  for (unsigned i = 0; i < std::size(main_app_values); ++i)
    df.AddChoice(i, MainAppLabel(i).c_str());
  df.SetValue(main_app);
  wp->RefreshDisplay();

  /* a click on the image name starts the upgrade */
#ifdef HAVE_OPENVARIO_SYSTEM
  const std::string image = OpenvarioGetImageName();
#else
  const std::string image;
#endif
  AddText(_("Firmware"),
          _("The OpenVario image this device is running.  Click to "
            "choose or download another image and upgrade to it: the "
            "program quits and the upgrade starts."),
          image.empty() ? _("Unknown") : image.c_str())
    ->SetEditCallback(EditFirmware);

  /* the same upgrade as a click on the image name, as a button of its
     own, because that is where pilots of the earlier OpenVario menu
     look for it */
  AddButton(_("Upgrade firmware"), OpenVarioUpgradeFirmware);

  /* switching a service on starts it (again) and keeps it on after
     the next boot; switching it off stops it for good */
  AddService(sensord_row, "sensord", _("Sensors"));
  AddService(variod_row, "variod", _("Vario data and sound"));

  AddButton(_("Calibrate sensors"), []{
    if (HasOpenVarioImage())
      CalibrateSensors();
    else
      ShowNotAvailable(_("Calibrate sensors"));
  });

}

void
OpenVarioConfigPanel::OnServiceSwitched(int row, const char *id,
                                        const char *display_name,
                                        bool on) noexcept
{
  /* variod is the one that passes the sensor data on to the program;
     a pilot who switches it off for the sound alone would lose the
     vario, the altitude from the pressure sensor and the airspeed */
  if (!on && StringIsEqual(id, "variod") &&
      ShowMessageBox(_("Without variod the program receives no data from "
                       "the sensors of the OpenVario (vario, pressure "
                       "altitude, airspeed).  Switch it off anyway?"),
                     display_name, MB_YESNO | MB_ICONQUESTION) != IDYES) {
    LoadValue(row, true);
    return;
  }

#ifdef HAVE_OPENVARIO_SYSTEM
  auto &service = StringIsEqual(id, "sensord") ? sensord : variod;
  if (service) {
    /* the box shows what actually runs afterwards, also if the switch
       failed */
    if (const bool running = SwitchSystemdService(*service, on);
        running != on)
      LoadValue(row, running);
    return;
  }
#endif

  /* a service that is not installed here stays off */
  if (on) {
    ShowNotAvailable(display_name);
    LoadValue(row, false);
  }
}

bool
OpenVarioConfigPanel::Save([[maybe_unused]] bool &_changed) noexcept
{
  if (main_app_row >= 0 && SaveValueEnum(main_app_row, main_app)) {
    /* without the image there is no file to keep the choice in; the
       row has done its part by showing the programs */
    if (!HasOpenVarioImage())
      return true;

#ifdef HAVE_OPENVARIO_SYSTEM
    try {
      OpenvarioSetMainApp(main_app_values[main_app]);
    } catch (...) {
      ShowError(std::current_exception(), _("Start after boot"));
      return false;
    }

    _changed = true;
#endif
  }

  return true;
}

std::unique_ptr<Widget>
CreateOpenVarioConfigPanel() noexcept
{
  return std::make_unique<OpenVarioConfigPanel>();
}

/**
 * OpenVario > File Transfers: everything that copies files to and
 * from the device in one place, the system backup to the USB stick and
 * back as well as the transfers of the Data Management dialog.  The
 * system backup lives here alone, the transfers call the same functions
 * as the buttons of Data Management.
 */
class OpenVarioFileTransferPanel final : public RowFormWidget {
public:
  OpenVarioFileTransferPanel() noexcept
    :RowFormWidget(UIGlobals::GetDialogLook()) {}

  void Prepare(ContainerWindow &parent, const PixelRect &rc) noexcept override {
    RowFormWidget::Prepare(parent, rc);

    AddButton(_("Back up the system to USB"), BackupSystem);
    AddButton(_("Restore the system from USB"), RestoreSystem);
    AddButton(C_("Button", "Export flights"), [](){ ShowExportFlightsDialog(); });
    AddButton(C_("Button", "Import data"), [](){ ShowImportDataDialog(); });
    AddButton(C_("Button", "Backup manager"), [](){ ShowBackupManagerDialog(); });
  }
};

std::unique_ptr<Widget>
CreateOpenVarioFileTransferPanel() noexcept
{
  return std::make_unique<OpenVarioFileTransferPanel>();
}

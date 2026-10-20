// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#include "InterfaceConfigPanel.hpp"
#include "Form/DataField/Listener.hpp"
#include "ConfigPanel.hpp"
#include "Profile/Profile.hpp"
#include "Widget/RowFormWidget.hpp"
#include "Form/DataField/Enum.hpp"
#include "Dialogs/Dialogs.h"
#include "util/StringCompare.hxx"
#include "util/StaticString.hxx"
#include "Interface.hpp"
#include "Language/Table.hpp"
#include "Asset.hpp"
#include "LocalPath.hpp"
#include "system/FileUtil.hpp"
#include "system/Path.hpp"
#include "UtilsSettings.hpp"
#include "Language/Language.hpp"
#include "UIGlobals.hpp"
#include "Hardware/Vibrator.hpp"
#include "Repository/FileType.hpp"
#include "Simulator.hpp"
#include "DeviceFile.hpp"
#include "Version.hpp"
#include "Input/InputEvents.hpp"
#include "util/IterableSplitString.hxx"

#include <algorithm>
#include <string>
#include <vector>

using namespace std::chrono;

enum ControlIndex {
  InputFile,
#ifdef HAVE_NLS
  LanguageFile,
#endif
  MenuTimeout,
  StartupTimeout,
  TextInput,
  QuickMenuStyle,
#ifdef HAVE_VIBRATOR
  HapticFeedback,
#endif
#ifdef SIMULATOR_AVAILABLE
  StartupMode,
#endif
  ShowQuickGuideOnStartup,
  ShowReleaseNotesOnStartup,
  WarnRadarExpired,
  DisclaimerAccepted,
};

class InterfaceConfigPanel final
  : public RowFormWidget, DataFieldListener {
public:
  InterfaceConfigPanel()
    :RowFormWidget(UIGlobals::GetDialogLook()) {}

public:
  void Prepare(ContainerWindow &parent, const PixelRect &rc) noexcept override;
  bool Save(bool &changed) noexcept override;

private:
  /* virtual methods from class DataFieldListener */
  void OnModified(DataField &df) noexcept override;
};

void
InterfaceConfigPanel::OnModified([[maybe_unused]] DataField &df) noexcept
{
#ifdef HAVE_NLS
  /* the configuration shows the new language at once: it closes, which
     saves the choice like every other value, loads the language and
     comes back to this page */
  if (IsDataField(LanguageFile, df))
    ConfigPanel::RequestReopen();
#endif
}

#ifdef HAVE_BUILTIN_LANGUAGES

class LanguageFileVisitor: public File::Visitor
{
private:
  DataFieldEnum &df;

public:
  LanguageFileVisitor(DataFieldEnum &_df): df(_df) {}

  void Visit([[maybe_unused]] Path path, Path filename) override {
    if (!df.Exists(filename.c_str()))
      df.addEnumText(filename.c_str());
  }
};

#endif // HAVE_BUILTIN_LANGUAGES

void
InterfaceConfigPanel::Prepare(ContainerWindow &parent,
                              const PixelRect &rc) noexcept
{
  const UISettings &settings = CommonInterface::GetUISettings();

  RowFormWidget::Prepare(parent, rc);

  AddMultipleFiles(_("Events"),
                   _("The Input Events files define the menu system and how "
                     "OpenSoar responds to button presses and events from "
                     "external devices.  They are read on top of the "
                     "built-in configuration in the order of their names, "
                     "so a file can override an entry of a file before it."),
                   ProfileKeys::InputFileList,
                   GetFileTypePatterns(FileType::XCI),
                   FileType::XCI);
  SetExpertRow(InputFile);

#ifdef HAVE_NLS
  WndProperty *wp;
  wp = AddEnum(_("Language"),
               _("The language options selects translations for English texts to other "
                   "languages. Select English for a native interface or Automatic to localise "
                   "XCSoar according to the system settings."),
               this);
  if (wp != nullptr) {
    DataFieldEnum &df = *(DataFieldEnum *)wp->GetDataField();
    df.addEnumText(_("Automatic"));
    df.addEnumText("English");

    for (const BuiltinLanguage *l = language_table;
         l->resource != nullptr; ++l) {
      StaticString<100> display_string;
      display_string.Format("%s (%s)", l->name, l->resource);
      df.addEnumText(l->resource, display_string);
    }

#ifdef HAVE_BUILTIN_LANGUAGES
    LanguageFileVisitor lfv(df);
    VisitDataFiles("*.mo", lfv);
#endif

    df.Sort(2);

    auto value_buffer = Profile::GetPath(ProfileKeys::LanguageFile);
    Path value = value_buffer;
    if (value == nullptr)
      value = Path("");

    if (value == Path("none"))
      df.SetValue(1);
    else if (!value.empty() && value != Path("auto")) {
      const Path base = value.GetBase();
      if (base != nullptr)
        df.SetValue(base.c_str());
    }
    wp->RefreshDisplay();
  }
#endif // HAVE_NLS

  AddDuration(_("Menu timeout"),
              _("This determines how long menus will appear on screen if the user does not make any button "
                "presses or interacts with the computer."),
              seconds{1}, minutes{1}, seconds{1},
              settings.menu_timeout / 2);
  SetExpertRow(MenuTimeout);

  AddDuration(_("Startup timeout"),
              _("How long the profile dialog waits at startup before it "
                "continues with the preselected profile.  Any input stops "
                "the countdown; zero waits for the user."),
              seconds{0}, minutes{2}, seconds{1},
              settings.startup_timeout);

  static constexpr StaticEnumChoice text_input_list[] = {
    { DialogSettings::TextInputStyle::Default, N_("Default") },
    { DialogSettings::TextInputStyle::Keyboard, N_("Keyboard") },
    { DialogSettings::TextInputStyle::HighScore,
      N_("HighScore Style") },
    nullptr
  };

  AddEnum(_("Text input style"),
          _("Determines how the user is prompted for text input (filename, teamcode etc.)"),
          text_input_list, (unsigned)settings.dialog.text_input_style);
  SetExpertRow(TextInput);

  /* on-screen keyboard doesn't work without a pointing device
     (mouse or touch screen) */
  SetRowAvailable(TextInput, HasPointer());

  static constexpr StaticEnumChoice quick_menu_style_list[] = {
    { UISettings::QuickMenuStyle::XCSOAR, N_("XCSoar"),
      N_("Three columns, the buttons in the order of their locations, "
         "page by page.") },
    { UISettings::QuickMenuStyle::DYNAMIC, N_("Dynamic"),
      N_("As many columns as fit, every button at its location, and a "
         "list of its own for ground, flight and after landing.") },
    nullptr
  };

  AddEnum(_("Quick menu"),
          _("How the quick menu arranges its buttons."),
          quick_menu_style_list, (unsigned)settings.quick_menu_style);

#ifdef HAVE_VIBRATOR
  static constexpr StaticEnumChoice haptic_feedback_list[] = {
    { UISettings::HapticFeedback::DEFAULT, N_("OS settings") },
    { UISettings::HapticFeedback::OFF, N_("Off") },
    { UISettings::HapticFeedback::ON, N_("On") },
    nullptr
  };

  wp = AddEnum(_("Haptic feedback"),
               _("Determines if haptic feedback like vibration is used."),
               haptic_feedback_list, (unsigned)settings.haptic_feedback);
  SetExpertRow(HapticFeedback);
#endif /* HAVE_VIBRATOR */

#ifdef SIMULATOR_AVAILABLE
  static constexpr StaticEnumChoice startup_mode_list[] = {
    { DeviceFile::StartupMode::ASK, N_("Ask"),
      N_("Show the Fly / Simulator prompt on every start.") },
    { DeviceFile::StartupMode::FLY, N_("Fly"),
      N_("Start in fly mode without asking.") },
    { DeviceFile::StartupMode::SIMULATOR, N_("Simulator"),
      N_("Start in simulator mode without asking.") },
    nullptr
  };

  AddEnum(_("Startup mode"),
          _("Determines whether XCSoar asks for fly or simulator mode on "
            "startup, or always starts in one of them.  This setting is "
            "stored on the device, not in the profile, so it applies to "
            "all profiles."),
          startup_mode_list, (unsigned)DeviceFile::GetStartupMode());
#endif

  bool hide_quick_guide = false;
  Profile::Get(ProfileKeys::HideQuickGuideDialogOnStartup,
               hide_quick_guide);
  AddBoolean(C_("Setting", "Show Quick Guide"),
             _("If enabled, the Quick Guide is shown when XCSoar starts."),
             !hide_quick_guide);

  const char *last_seen_news =
    Profile::Get(ProfileKeys::LastSeenNewsVersion);
  const bool news_seen = last_seen_news != nullptr &&
    StringIsEqual(last_seen_news, XCSoar_Version);
  AddBoolean(C_("Setting", "Show release notes"),
             _("If enabled, the What's New page is shown on the next "
               "startup."),
             !news_seen);

  bool hide_radar_warning = false;
  Profile::Get(ProfileKeys::HideRadarStaleWarning, hide_radar_warning);
  AddBoolean(C_("Setting", "Warn when radar expires"),
             _("If enabled, a warning is shown when the rain radar "
               "overlay could not be refreshed and was removed from "
               "the map."),
             !hide_radar_warning);

  const char *disclaimer_acknowledged_version =
    Profile::Get(ProfileKeys::DisclaimerAcknowledgedVersion);
  const bool disclaimer_acknowledged =
    disclaimer_acknowledged_version != nullptr &&
    StringIsEqual(disclaimer_acknowledged_version, XCSoar_Version);

  static constexpr StaticEnumChoice disclaimer_accepted_list[] = {
    { 0, N_("No") },
    { 1, N_("Yes") },
    nullptr
  };

  AddEnum(_("Safety disclaimer accepted"),
          _("Whether the safety disclaimer has been accepted for this "
            "version."),
          disclaimer_accepted_list,
          disclaimer_acknowledged ? 1u : 0u);
  SetExpertRow(DisclaimerAccepted);
}

/**
 * Store the input events files in the order in which they are read,
 * so that the row shows that order and not the order of ticking.
 */
static void
SortInputFileList() noexcept
{
  std::vector<std::string> files;
  for (const auto i : TIterableSplitString(
         Profile::Get(ProfileKeys::InputFileList, ""), '|'))
    if (!i.empty())
      files.emplace_back(i);

  std::stable_sort(files.begin(), files.end(),
                   [](const std::string &a, const std::string &b){
                     return InputEvents::IsReadBefore(Path(a.c_str()),
                                                      Path(b.c_str()));
                   });

  std::string value;
  for (const auto &i : files) {
    if (!value.empty())
      value += '|';
    value += i;
  }

  Profile::Set(ProfileKeys::InputFileList, value.c_str());
}

bool
InterfaceConfigPanel::Save(bool &_changed) noexcept
{
  UISettings &settings = CommonInterface::SetUISettings();
  bool changed = false;

  if (SaveValueMultiFileReader(InputFile, ProfileKeys::InputFileList)) {
    SortInputFileList();
    InputFileChanged = changed = true;
  }

#ifdef HAVE_NLS
  WndProperty *wp = (WndProperty *)&GetControl(LanguageFile);
  if (wp != nullptr) {
    DataFieldEnum &df = *(DataFieldEnum *)wp->GetDataField();

    /* Use AllocatedPath here: Path::empty() null-dereferences, while
       AllocatedPath::empty() is safe. Missing / empty LanguageFile means
       automatic — same as ReadLanguageFile(); do not persist "auto" just
       because the key was absent (#1793). */
    const auto old_value_buffer = Profile::GetPath(ProfileKeys::LanguageFile);
    const bool old_is_auto =
      old_value_buffer == nullptr || old_value_buffer.empty() ||
      old_value_buffer == Path("auto");
    Path old_value = old_is_auto ? Path("auto") : Path(old_value_buffer);

    auto old_base = old_value.GetBase();
    if (old_base == nullptr)
      old_base = old_value;

    AllocatedPath buffer = nullptr;
    const char *new_value, *new_base;

    switch (df.GetValue()) {
    case 0:
      new_value = new_base = "auto";
      break;

    case 1:
      new_value = new_base = "none";
      break;

    default:
      new_value = df.GetAsString();
      buffer = ContractLocalPath(Path(new_value));
      if (buffer != nullptr)
        new_value = buffer.c_str();
      new_base = Path(new_value).GetBase().c_str();
      if (new_base == nullptr)
        new_base = new_value;
      break;
    }

    if (old_value != Path(new_value) &&
        old_base != Path(new_base)) {
      Profile::Set(ProfileKeys::LanguageFile, new_value);
      LanguageChanged = changed = true;
    }
  }
#endif // HAVE_NLS

  duration<unsigned> menu_timeout = GetValueTime(MenuTimeout) * 2;
  if (settings.menu_timeout != menu_timeout) {
    settings.menu_timeout = menu_timeout;
    Profile::Set(ProfileKeys::MenuTimeout, menu_timeout);
    changed = true;
  }

  duration<unsigned> startup_timeout = GetValueTime(StartupTimeout);
  if (settings.startup_timeout != startup_timeout) {
    settings.startup_timeout = startup_timeout;
    Profile::Set(ProfileKeys::StartupTimeout, startup_timeout);
    changed = true;
  }

  if (HasPointer())
    changed |= SaveValueEnum(TextInput, ProfileKeys::AppTextInputStyle, settings.dialog.text_input_style);

  changed |= SaveValueEnum(QuickMenuStyle, ProfileKeys::QuickMenuStyle,
                           settings.quick_menu_style);

#ifdef HAVE_VIBRATOR
  changed |= SaveValueEnum(HapticFeedback, ProfileKeys::HapticFeedback, settings.haptic_feedback);
#endif

#ifdef SIMULATOR_AVAILABLE
  /* the startup mode is device.xcd, not a
     profile setting, so that it applies to all profiles alike */
  if (auto startup_mode = DeviceFile::GetStartupMode();
      SaveValueEnum(StartupMode, startup_mode)) {
    DeviceFile::SetStartupMode(startup_mode);
    changed = true;
  }
#endif

  bool hide_quick_guide = false;
  Profile::Get(ProfileKeys::HideQuickGuideDialogOnStartup, hide_quick_guide);
  if (SaveValue(ShowQuickGuideOnStartup,
                ProfileKeys::HideQuickGuideDialogOnStartup,
                hide_quick_guide, true))
    changed = true;

  bool hide_radar_warning = false;
  Profile::Get(ProfileKeys::HideRadarStaleWarning, hide_radar_warning);
  if (SaveValue(WarnRadarExpired, ProfileKeys::HideRadarStaleWarning,
                hide_radar_warning, true))
    changed = true;

  const bool show_release_notes = GetValueBoolean(ShowReleaseNotesOnStartup);
  const char *last_seen_news =
    Profile::Get(ProfileKeys::LastSeenNewsVersion);
  const bool news_seen = last_seen_news != nullptr &&
    StringIsEqual(last_seen_news, XCSoar_Version);
  if (show_release_notes != !news_seen) {
    if (show_release_notes)
      Profile::Set(ProfileKeys::LastSeenNewsVersion, "");
    else
      Profile::Set(ProfileKeys::LastSeenNewsVersion, XCSoar_Version);
    changed = true;
  }

  const bool disclaimer_accepted =
    GetValueEnum(DisclaimerAccepted) != 0;
  const char *disclaimer_acknowledged_version =
    Profile::Get(ProfileKeys::DisclaimerAcknowledgedVersion);
  const bool disclaimer_acknowledged =
    disclaimer_acknowledged_version != nullptr &&
    StringIsEqual(disclaimer_acknowledged_version, XCSoar_Version);
  if (disclaimer_accepted != disclaimer_acknowledged) {
    if (disclaimer_accepted)
      Profile::Set(ProfileKeys::DisclaimerAcknowledgedVersion,
                   XCSoar_Version);
    else
      Profile::Set(ProfileKeys::DisclaimerAcknowledgedVersion, "");
    changed = true;
  }

  _changed |= changed;
  return true;
}

std::unique_ptr<Widget>
CreateInterfaceConfigPanel()
{
  return std::make_unique<InterfaceConfigPanel>();
}

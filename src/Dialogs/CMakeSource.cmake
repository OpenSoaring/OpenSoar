set(_SOURCES
        Dialogs/Airspace/AirspaceCRendererSettingsDialog.cpp
        Dialogs/Airspace/AirspaceCRendererSettingsPanel.cpp
        Dialogs/Airspace/AirspaceList.cpp
        Dialogs/Airspace/dlgAirspace.cpp
        Dialogs/Airspace/dlgAirspaceDetails.cpp
        Dialogs/Airspace/dlgAirspaceWarnings.cpp
        Dialogs/ColorListDialog.cpp
        Dialogs/ComboPicker.cpp
        Dialogs/DataField.cpp
        Dialogs/Device/BlueFly/BlueFlyConfigurationDialog.cpp
        Dialogs/Device/CAI302/UnitsEditor.cpp
        Dialogs/Device/CAI302/WaypointUploader.cpp
        Dialogs/Device/DeviceEditWidget.cpp
        Dialogs/Device/DeviceListDialog.cpp
        Dialogs/Device/FLARM/ConfigWidget.cpp
        Dialogs/Device/FLARM/RangeConfigWidget.cpp
        Dialogs/Device/FLARM/RangePlot.cpp
        Dialogs/Device/FLARM/RangeStatisticsDialog.cpp
        Dialogs/Device/LX/ManageLX16xxDialog.cpp
        Dialogs/Device/LX/ManageNanoDialog.cpp
        Dialogs/Device/LX/ManageLXNAVVarioDialog.cpp
        Dialogs/Device/LX/NanoConfigWidget.cpp
        Dialogs/Device/LX/LXNAVVarioConfigWidget.cpp
        Dialogs/Device/ManageCAI302Dialog.cpp
        Dialogs/Device/ManageFlarmDialog.cpp
        Dialogs/Device/SteFly/ManageRemoteDialog.cpp
        # Dialogs/Device/SteFly/ManageRemoteDialog.cpp  # [topic/device-stefly] not in upstream XCSoar yet
        Dialogs/Device/PortMonitor.cpp
        Dialogs/Device/PortPicker.cpp
        Dialogs/Device/PortDataField.cpp
        Dialogs/Device/Vega/SwitchesDialog.cpp
        Dialogs/Device/Vega/VegaConfigurationDialog.cpp
        Dialogs/Device/Vega/VegaDemoDialog.cpp
        Dialogs/Device/Vega/VegaParametersWidget.cpp
        Dialogs/Device/Stratux/ConfigurationDialog.cpp
        Dialogs/MultiFilePicker.cpp
        Dialogs/DialogSettings.cpp
        Dialogs/dlgAnalysis.cpp
        Dialogs/dlgChecklist.cpp
        Dialogs/dlgCredits.cpp
        Dialogs/dlgInfoBoxAccess.cpp
        Dialogs/dlgQuickMenu.cpp
        Dialogs/dlgSimulatorPrompt.cpp
        Dialogs/dlgStatus.cpp

        Dialogs/dlgGestureHelp.cpp
        Dialogs/dlgQuickGuide.cpp

        Dialogs/DownloadFilePicker.cpp
        Dialogs/DownloadFilter.cpp
        Dialogs/Error.cpp
        Dialogs/FileManager.cpp
        Dialogs/FilePicker.cpp
        Dialogs/GeoPointEntry.cpp
        Dialogs/HelpDialog.cpp
        Dialogs/Inflate.cpp
        Dialogs/JobDialog.cpp
        Dialogs/KnobTextEntry.cpp
        Dialogs/ListPicker.cpp
        Dialogs/LockScreen.cpp
        Dialogs/MapItemListDialog.cpp
        Dialogs/MapItemListSettingsDialog.cpp
        Dialogs/MapItemListSettingsPanel.cpp
        Dialogs/Message.cpp
        Dialogs/NumberEntry.cpp
        Dialogs/InternalLink.cpp

        Dialogs/Plane/PlaneDetailsDialog.cpp
        Dialogs/Plane/WeGlideTypePicker.cpp
        Dialogs/Plane/PlaneListDialog.cpp
        Dialogs/Plane/PlanePolarDialog.cpp
        Dialogs/Plane/PolarShapeEditWidget.cpp

        Dialogs/ProfileListDialog.cpp
        Dialogs/ProfilePasswordDialog.cpp

        Dialogs/ProgressDialog.cpp
        Dialogs/ReplayDialog.cpp

        Dialogs/Settings/dlgBasicSettings.cpp
        Dialogs/Settings/dlgConfigInfoboxes.cpp
        Dialogs/Settings/InfoBoxAreaStretchWidget.cpp
        Dialogs/Settings/dlgConfiguration.cpp
        Dialogs/Settings/Panels/AirspaceConfigPanel.cpp
        Dialogs/Settings/Panels/CloudConfigPanel.cpp
        Dialogs/Settings/Panels/LiveTrack24ConfigPanel.cpp
        Dialogs/Settings/Panels/SkyLinesConfigPanel.cpp
        Dialogs/Settings/Panels/TrackingIntervalChoices.cpp
        Dialogs/Settings/Panels/WeGlideConfigPanel.cpp
        Dialogs/Settings/Panels/SoaringScoringConfigPanel.cpp
        Dialogs/Settings/Panels/DisplayConfigPanel.cpp
        Dialogs/Settings/Panels/GaugesConfigPanel.cpp
        Dialogs/Settings/Panels/GlideComputerConfigPanel.cpp
        Dialogs/Settings/Panels/InfoBoxesConfigPanel.cpp
        Dialogs/Settings/Panels/InterfaceConfigPanel.cpp
        Dialogs/Settings/Panels/LayoutConfigPanel.cpp
        Dialogs/Settings/Panels/LoggerConfigPanel.cpp
        Dialogs/Settings/Panels/MapDisplayConfigPanel.cpp
        Dialogs/Settings/Panels/MapOverlaysConfigPanel.cpp
        Dialogs/Settings/Panels/PagesConfigPanel.cpp
        Dialogs/Settings/Panels/RouteConfigPanel.cpp
        Dialogs/Settings/Panels/SafetyFactorsConfigPanel.cpp
        Dialogs/Settings/Panels/ScoringConfigPanel.cpp
        Dialogs/Settings/Panels/SiteConfigPanel.cpp
        Dialogs/Settings/Panels/SymbolsConfigPanel.cpp
        Dialogs/Settings/Panels/TaskDefaultsConfigPanel.cpp
        Dialogs/Settings/Panels/TaskRulesConfigPanel.cpp
        Dialogs/Settings/Panels/TerrainDisplayConfigPanel.cpp
        Dialogs/Settings/Panels/TimeConfigPanel.cpp
        Dialogs/Settings/Panels/TrafficConfigPanel.cpp
        Dialogs/Settings/Panels/UnitsConfigPanel.cpp
        Dialogs/Settings/Panels/VarioConfigPanel.cpp
        Dialogs/Settings/Panels/WaypointDisplayConfigPanel.cpp
        Dialogs/Settings/Panels/WeatherConfigPanel.cpp
        Dialogs/Settings/Panels/WindConfigPanel.cpp
        Dialogs/Settings/WindSettingsDialog.cpp
        Dialogs/Settings/WindSettingsPanel.cpp
        Dialogs/Settings/SoaringScoringDeviceSignIn.cpp

        Dialogs/SimulatorPromptWindow.cpp
        Dialogs/StartupDialog.cpp

        Dialogs/StatusPanels/FlightStatusPanel.cpp
        Dialogs/StatusPanels/RulesStatusPanel.cpp
        Dialogs/StatusPanels/StatusPanel.cpp
        Dialogs/StatusPanels/SystemStatusPanel.cpp
        Dialogs/StatusPanels/TaskStatusPanel.cpp
        Dialogs/StatusPanels/TimesStatusPanel.cpp

        Dialogs/Task/AlternatesListDialog.cpp
        Dialogs/Task/dlgTaskHelpers.cpp
        Dialogs/Task/Manager/TaskActionsPanel.cpp
        Dialogs/Task/Manager/TaskClosePanel.cpp
        Dialogs/Task/Manager/TaskEditPanel.cpp
        Dialogs/Task/Manager/TaskListPanel.cpp
        Dialogs/Task/Manager/TaskManagerDialog.cpp
        Dialogs/Task/Manager/TaskMapButtonRenderer.cpp
        Dialogs/Task/Manager/TaskMiscPanel.cpp
        Dialogs/Task/Manager/TaskPropertiesPanel.cpp
        Dialogs/Task/Manager/WeGlideTasksPanel.cpp  # 7.36
        Dialogs/Task/Manager/SoaringScoringTasksPanel.cpp
        Dialogs/Task/Manager/WeGlidePanel.cpp
        Dialogs/Task/MutateTaskPointDialog.cpp
        Dialogs/Task/OptionalStartsDialog.cpp
        Dialogs/Task/TargetDialog.cpp
        Dialogs/Task/TaskPointDialog.cpp
        Dialogs/Task/Widgets/CylinderZoneEditWidget.cpp
        Dialogs/Task/Widgets/KeyholeZoneEditWidget.cpp
        Dialogs/Task/Widgets/LineSectorZoneEditWidget.cpp
        Dialogs/Task/Widgets/ObservationZoneEditWidget.cpp
        Dialogs/Task/Widgets/SectorZoneEditWidget.cpp

        Dialogs/TextEntry.cpp
        Dialogs/TimeEntry.cpp
        Dialogs/DateEntry.cpp
        Dialogs/TouchTextEntry.cpp

        Dialogs/Traffic/FlarmTrafficDetails.cpp
        Dialogs/Traffic/TeamCodeDialog.cpp
        Dialogs/Traffic/TrafficList.cpp

        Dialogs/Waypoint/dlgWaypointDetails.cpp
        Dialogs/Waypoint/dlgWaypointEdit.cpp
        Dialogs/Waypoint/Manager.cpp
        Dialogs/Waypoint/NearestWaypoint.cpp
        Dialogs/Waypoint/WaypointCommandsWidget.cpp
        Dialogs/Waypoint/WaypointInfoWidget.cpp
        Dialogs/Waypoint/WaypointList.cpp
        Dialogs/Weather/NOAADetails.cpp
        Dialogs/Weather/NOAAList.cpp
        Dialogs/Weather/PCMetDialog.cpp
        Dialogs/Weather/RASPDialog.cpp
        Dialogs/Weather/MosmixTemperature.cpp
        Dialogs/Weather/WeatherDialog.cpp

        Dialogs/WidgetDialog.cpp

        Dialogs/CoDialog.cpp
)

if(HAVE_SKYSIGHT)
  list(APPEND _SOURCES
        # Dialogs/Weather/SkysightDialog.cpp  # [topic/skysight-delta] not in upstream XCSoar yet
  )
endif(HAVE_SKYSIGHT)

if(IS_OPENSOAR)
  list(APPEND _SOURCES
        # Dialogs/Settings/Panels/ConfigurationConfigPanel.cpp  # [topic/misc] not in upstream XCSoar yet
        # Dialogs/FrequencyDialog.cpp  # [topic/device-misc] not in upstream XCSoar yet
  )
endif()

if(IS_OPENVARIO)
  list(APPEND _SOURCES
        # ../OpenVario/FileMenuWidget.cpp  # [topic/openvario] not in upstream XCSoar yet
        # ../OpenVario/DisplaySettingsWidget.cpp  # [topic/openvario] not in upstream XCSoar yet
        # ../OpenVario/SystemSettingsWidget.cpp  # [topic/openvario] not in upstream XCSoar yet
        # ../OpenVario/ExtraWidget.cpp  # [topic/openvario] not in upstream XCSoar yet

        # ../OpenVario/System/OpenVarioDevice.cpp  # [topic/openvario] not in upstream XCSoar yet
        # ../OpenVario/System/OpenVarioTools.cpp  # [topic/openvario] not in upstream XCSoar yet

        # ../OpenVario/System/SystemMenuWidget.cpp  # [topic/openvario] not in upstream XCSoar yet

        # ../OpenVario/System/Setting/RotationWidget.cpp  # [topic/openvario] not in upstream XCSoar yet
        # ../OpenVario/System/WifiDialogOV.cpp  # [topic/openvario] not in upstream XCSoar yet
        # ../OpenVario/System/WifiSupplicantOV.cpp  # [topic/openvario] not in upstream XCSoar yet
        
        Dialogs/ProcessDialog.cpp
  )
endif(IS_OPENVARIO) 

if(ENABLE_SDL OR ENABLE_ALSA OR ANDROID)   # upstream: HAVE_PCM_PLAYER
  list(APPEND _SOURCES
        Dialogs/Settings/Panels/AudioConfigPanel.cpp
  )
endif()
if(ENABLE_OPENGL)   # upstream main.mk: OPENGL && HAVE_HTTP
  list(APPEND _SOURCES
        Dialogs/Weather/MapOverlayWidget.cpp
        # (EdlSettingsWidget.cpp is in the synced list below - it builds
        #  without OpenGL as well)
  )
endif()

set(SCRIPT_FILES
    CMakeSource.cmake

    ../../build/main.mk
)


# --- synced from upstream XCSoar (v7.44 -> master, 2026-08-13) ---
list(APPEND _SOURCES
        Dialogs/Airspace/NOTAMList.cpp
        Dialogs/DataManagement/AdvancedFileExplorer.cpp
        Dialogs/DataManagement/BackupRestorePanel.cpp
        Dialogs/DataManagement/DataManagement.cpp
        Dialogs/DataManagement/ExportFlightsPanel.cpp
        Dialogs/DataManagement/ImportDataPanel.cpp
        Dialogs/DataManagement/StorageLocationPickerDialog.cpp
        Dialogs/Device/GDL90/ConfigurationDialog.cpp
        Dialogs/DownloadFileModal.cpp
        Dialogs/EmptyDownloadList.cpp
        Dialogs/NOTAM/NOTAMMessageListener.cpp
        Dialogs/Settings/Panels/NOTAMConfigPanel.cpp
        Dialogs/Settings/Panels/NetworkConfigPanel.cpp
        Dialogs/Settings/Panels/PCMetConfigPanel.cpp
        Dialogs/Settings/Panels/RaspConfigPanel.cpp
        Dialogs/Settings/Panels/SkySightConfigPanel.cpp
        Dialogs/Settings/Panels/XCThermConfigPanel.cpp
        Dialogs/VhfLink.cpp
        Dialogs/Waypoint/GetWaypointReachability.cpp
        Dialogs/Weather/EdlSettingsWidget.cpp
        Dialogs/Weather/SkySightDialog.cpp
        Dialogs/Weather/WeatherCredentialGateWidget.cpp
        Dialogs/Weather/WeatherOverlayDraft.cpp
        Dialogs/Weather/XCThermDialog.cpp
        Dialogs/WifiDialog.cpp
)

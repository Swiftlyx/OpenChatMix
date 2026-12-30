#include "i18n_tables.h"

// English.
constexpr TextTable kEnglish = {
    L"No headset",                                                         // NoHeadset
    L"No headset · hotkeys only",                                          // NoHeadsetStatus
    L"Dial: ChatMix",                                                      // DialChatMix
    L"Dial: volume",                                                       // DialVolume
    L"SteelSeries GG is running — close it",                              // GgRunning
    L"Game",                                                               // Game
    L"Chat",                                                               // Chat
    L"Media",                                                              // Media
    L"Add",                                                                // Add
    L"Apps show up here as soon as they play sound. Others can be added manually.",  // AppsEmpty
    L"not running",                                                        // NotRunning
    L"Add app",                                                            // AddApp
    L"Search apps",                                                        // SearchApps
    L"Add to",                                                             // AddTo
    L"Browse .exe",                                                        // BrowseExe
    L"Choose an app",                                                      // BrowseTitle
    L"Applications",                                                       // BrowseFilter
    L"No running apps",                                                    // NoRunningApps
    L"Nothing found",                                                      // NothingFound
    L"Settings",                                                           // Settings
    L"Hotkeys",                                                            // Hotkeys
    L"More game",                                                          // MoreGame
    L"More chat",                                                          // MoreChat
    L"Balanced",                                                           // Balanced
    L"balanced",                                                           // BalancedSuffix
    L"Not set",                                                            // NotAssigned
    L"Press keys",                                                         // PressKeys
    L"Click a shortcut to change it. A single key works too, such as a keyboard's volume knob; it then no longer reaches other apps.",  // HotkeyHintIdle
    L"Esc to cancel · Backspace to clear",                                 // HotkeyHintRecording
    L"Red shortcuts are taken by another app",                             // HotkeyTaken
    L"Set hotkeys in Settings",                                            // HotkeysInSettings
    L"General",                                                            // General
    L"Language",                                                           // LanguageLabel
    L"Start with Windows",                                                 // StartWithWindows
    L"For hotkeys",                                                        // ShowPopup
    L"Quit OpenChatMix",                                                   // Quit
    L"Works with any headset or speakers: the balance applies to the default output and is controlled with hotkeys "
    L"or the mouse wheel. The ChatMix dial and native settings work on Arctis Nova Pro Wired and Wireless, Nova 7, "
    L"7X, 7 Gen 2, Nova Elite, Arctis 7+, Nova 5X and Arctis 7.",  // SupportFooter
    L"Open",                                                               // TrayOpen
    L"Settings",                                                           // TraySettings
    L"Reconnect headset",                                                  // TrayReconnect
    L"Quit",                                                               // TrayExit
    L"Headset",  // HeadsetPage
    L"Equalizer",  // Equalizer
    L"Custom",  // EqCustom
    L"Reset",  // EqReset
    L"This preset is stored on the headset. Choose Custom to edit the curve.",  // EqPresetActive
    L"Microphone",  // Microphone
    L"Mic volume",  // MicVolume
    L"Sidetone",  // Sidetone
    L"Mute LED brightness",  // MicLed
    L"Sound",  // Sound
    L"Gain",  // Gain
    L"Volume limiter",  // VolumeLimiter
    L"Display",  // Display
    L"Brightness",  // Brightness
    L"Dim screen after",  // ScreenDim
    L"Power",  // Power
    L"Auto power-off",  // AutoOff
    L"Wireless",  // Wireless
    L"2.4 GHz mode",  // WirelessMode
    L"Bluetooth",  // Bluetooth
    L"Turn on with the headset",  // BluetoothPowerOn
    L"Lower game audio during calls",  // BluetoothAutoMute
    L"Off",  // OptOff
    L"Low",  // OptLow
    L"Medium",  // OptMedium
    L"High",  // OptHigh
    L"Never",  // OptNever
    L"Mute",  // OptMute
    L"Speed",  // OptSpeed
    L"Range",  // OptRange
    L"min",  // MinutesShort
    L"ms",  // MillisecondsShort
    L"Battery",  // Battery
    L"charging",  // Charging
    L"Headset is off",  // HeadsetOff
    L"Warn when SteelSeries GG is running",  // WarnGg
    L"SteelSeries GG is running",  // GgBalloonTitle
    L"GG takes over your headset while it runs. Quit GG to use OpenChatMix.",  // GgBalloonText
    L"Audio routing",  // Routing
    L"Virtual device mode",  // RoutingMode
    L"Mix Game and Chat from two virtual audio devices instead of changing app volumes.",  // RoutingModeHint
    L"Game device",  // RoutingGame
    L"Chat device",  // RoutingChat
    L"Output",  // RoutingOutput
    L"Not selected",  // NotSelected
    L"Headset (automatic)",  // AutomaticHeadset
    L"Running",  // RoutingRunning
    L"Choose a device for Game and Chat and an output",  // RoutingNeedsDevices
    L"Each channel needs a device of its own, and no channel may play into another's device",  // RoutingSameDevice
    L"A selected device is not available",  // RoutingDeviceMissing
    L"Hide",  // Dismiss
    L"No playback devices found",  // NoPlaybackDevices
    L"Save",  // EqSave
    L"Import",  // EqImport
    L"Folder",  // EqFolder
    L"My presets",  // MyPresets
    L"Equalizer presets",  // PresetFilter
    L"Save equalizer preset",  // SavePresetTitle
    L"Import equalizer preset",  // ImportPresetTitle
    L"My preset",  // DefaultPresetName
    L"Screensaver",  // IdleScreen
    L"Animation",  // IdleAnimation
    L"Stars",  // IdleStars
    L"Clock",  // IdleClock
    L"Game of Life",  // IdleLife
    L"Screen off",  // IdleBlank
    L"Image or GIF",  // IdleImage
    L"Start after",  // IdleDelay
    L"s",  // SecondsShort
    L"File",  // IdleFile
    L"Choose",  // IdleChoose
    L"Choose an image or GIF",  // IdleImageTitle
    L"Images",  // ImageFilter
    L"Plays on the headset's display while no sound is playing, so the OLED does not burn in. Sound or the knob beside the display bring the usual screen back.",  // IdleHint
    L"On screen now",  // IdleShowing
    L"Switch devices with the mode",  // RoutingManage
    L"Turns the Game and Chat devices on and makes them the Windows defaults while the mode runs, and off again when it stops or OpenChatMix exits.",  // RoutingManageHint
    L"Choose any two virtual audio cables below; common ones are picked automatically.",  // RoutingNoCables
    L"Windows did not switch the devices",  // RoutingManageFailed
    L"Mixer",  // Mixer
    L"Groups",  // Groups
    L"No apps yet",  // GroupEmpty
    L"Apps here follow the Game side. Apps that are in no group land here too; removed ones are left out of ChatMix until you add them again.",  // GroupGameHint
    L"Apps here follow the Chat side of the balance.",  // GroupChatHint
    L"Apps here ignore ChatMix; the Media slider on the mixer sets their volume.",  // GroupMediaHint
    L"Plays on",  // PlaysOn
    L"The equalizer works in virtual device mode, where Game and Chat pass through OpenChatMix, and on the processed microphone.",  // EqNeedsRouting
    L"Audio settings",  // OpenAudioSettings
    L"Presets",  // Presets
    L"Band",  // Band
    L"Peak",  // FilterPeak
    L"Low shelf",  // FilterLowShelf
    L"High shelf",  // FilterHighShelf
    L"Low pass",  // FilterLowPass
    L"High pass",  // FilterHighPass
    L"Notch",  // FilterNotch
    L"Frequency",  // Frequency
    L"Gain",  // Level
    L"Preamp",  // Preamp
    L"Type",  // FilterType
    L"OpenChatMix",  // PresetsBuiltin
    L"From SteelSeries GG",  // PresetsSonar
    L"Appearance",  // Appearance
    L"Theme, color, background",  // AppearanceSummary
    L"Audio",  // AudioSection
    L"Groups, virtual devices, ducking",  // AudioSummary
    L"Notifications",  // Notifications
    L"Popups, battery, SteelSeries GG",  // NotificationsSummary
    L"App profiles",  // Profiles
    L"Balance and equalizers that apply while an app runs",  // ProfilesSummary
    L"Theme",  // Theme
    L"Auto",  // ThemeAuto
    L"Light",  // ThemeLight
    L"Dark",  // ThemeDark
    L"Contrast",  // Contrast
    L"Standard",  // ContrastStandard
    L"Medium",  // ContrastMedium
    L"High",  // ContrastHigh
    L"Color",  // Color
    L"Windows accent color",  // WindowsColor
    L"Custom color",  // CustomColor
    L"Hue",  // Hue
    L"Saturation",  // Saturation
    L"Type a HEX code, e.g. #3B82F6",  // HexHint
    L"Game color",  // GameColor
    L"Chat color",  // ChatColor
    L"Paired with the Game color",  // ChatColorAuto
    L"Colors stay soft, and Chat always keeps a hue of its own next to Game, so both sides are easy to tell apart.",  // ColorsHint
    L"Background",  // Background
    L"Acrylic",  // Acrylic
    L"Mica",  // Mica
    L"Solid",  // Solid
    L"Reduce animations",  // ReduceMotion
    L"Tray icon",  // TrayIcon
    L"Color",  // TrayColor
    L"Monochrome",  // TrayMono
    L"Media group",  // MediaGroupToggle
    L"Apps in Media ignore ChatMix and have a volume of their own. In virtual device mode Media needs a virtual device of its own.",  // MediaGroupHint
    L"Send apps to their device",  // AutoRoute
    L"Chat apps play on the Chat device, all others on the Game device. Some apps switch only after a restart.",  // AutoRouteHint
    L"Lower game during chat",  // Ducking
    L"While there is sound in chat, the Game side gets quieter.",  // DuckingHint
    L"Lower by",  // DuckingAmount
    L"For the headset wheel",  // DialPopup
    L"Shows the balance when the ChatMix wheel on the headset turns.",  // DialPopupHint
    L"Low battery warning",  // BatteryAlert
    L"Warn at",  // BatteryThreshold
    L"Low battery",  // BatteryLowTitle
    L"charge it soon",  // BatteryLowText
    L"Mute chat",  // MuteChat
    L"Chat muted",  // ChatMuted
    L"Chat unmuted",  // ChatUnmuted
    L"Add game",  // AddGame
    L"Add an app or a game: its balance and equalizers apply while it runs and are undone when it closes.",  // NoProfiles
    L"Balance",  // ProfileBalance
    L"Game equalizer",  // ProfileGameEq
    L"Headset equalizer",  // ProfileHeadsetEq
    L"Unchanged",  // Unchanged
    L"Remove profile",  // RemoveProfile
    L"Equalizer",  // Equalizers
    L"Effects",  // EqEffects
    L"Bass boost",  // BassBoost
    L"Treble boost",  // TrebleBoost
    L"Voice clarity",  // VoiceClarity
    L"Smart volume",  // SmartVolume
    L"Evens out loud and quiet moments.",  // SmartVolumeHint
    L"Off",  // EffectOff
    L"Quiet",  // SmartQuiet
    L"Balanced",  // SmartBalanced
    L"Loud",  // SmartLoud
    L"Adds the Equalizer tab: Game, Chat and Media can be equalized in virtual device mode, the microphone always.",  // EqFeatureHint
    L"Manage presets…",  // ManagePresets
    L"Game presets",  // GamePresets
    L"Applied as the custom curve. An unsaved custom curve is kept in My presets first.",  // GamePresetsHint
    L"Custom curve backup",  // CurveBackup
    L"Updates",  // Updates
    L"Check for updates",  // CheckUpdates
    L"Once a day, from the project's GitHub releases. Nothing else is sent.",  // CheckUpdatesHint
    L"Check now",  // UpdateCheckNow
    L"Checking…",  // UpdateChecking
    L"Up to date",  // UpdateCurrent
    L"New version",  // UpdateAvailable
    L"Install",  // UpdateInstall
    L"Downloading…",  // UpdateDownloading
    L"Could not update",  // UpdateFailed
    L"Could not check",  // UpdateCheckFailed
    L"Open page",  // UpdateOpenPage
    L"A new version is ready to install in Settings.",  // UpdateBalloonText
    L"Version",  // VersionLabel
    L"Icon when balanced",  // TrayBalancedIcon
    L"hotkeys",  // HotkeysOnly
    L"Next output device",  // NextOutput
    L"Output device",  // OutputDevice
    L"No other output device",  // NoOtherOutput
    L"Mouse wheel",  // WheelControl
    L"Hold the keys and turn the wheel: up for more chat, down for more game. Click the wheel for an even balance. Only this exact combination is taken, so zooming with Ctrl or Ctrl + Alt and the wheel keeps working.",  // WheelControlHint
    L"Mic",  // MicShort
    L"Noise suppression, compressor, equalizer, plugins",  // MicSummary
    L"Process the microphone",  // MicProcessing
    L"The processed microphone plays into a virtual cable. Choose its other end, such as CABLE Output, as the microphone in Discord, OBS or the game.",  // MicProcessingHint
    L"Microphone",  // MicInput
    L"Virtual cable",  // MicOutput
    L"Windows default",  // MicDefaultInput
    L"Automatic (CABLE Input)",  // MicAutomaticCable
    L"No virtual cable for the microphone. Install VB-Audio Virtual Cable or choose a cable.",  // MicNoCable
    L"Keep levels",  // MicKeepLevels
    L"Windows and call apps lower microphone levels on their own. This keeps both ends of the cable at 100% and the microphone at 100%, or at the level its volume hotkeys set.",  // MicKeepLevelsHint
    L"Noise suppression",  // NoiseSuppressionLabel
    L"Standard",  // NoiseStandard
    L"Strong",  // NoiseStrong
    L"Standard removes fans, keyboards and room noise; Strong also silences the microphone while you do not speak.",  // NoiseHint
    L"Compressor",  // CompressorLabel
    L"Light",  // CompressorLight
    L"Medium",  // CompressorMedium
    L"Strong",  // CompressorStrong
    L"Makes quiet speech louder and loud speech quieter.",  // CompressorHint
    L"Equalizer",  // MicEqualizer
    L"Plugins",  // Plugins
    L"VST 2 and VST 3 effects run after the built-in steps, top to bottom; click a plugin to open its window. For AI noise suppression, add DeepFilterNet-OpenChatMix.dll from the OpenChatMix releases on GitHub, or, with an NVIDIA RTX card, NVAudioEffects.dll from NVIDIA's Audio Effects redistributable.",  // PluginsHint
    L"Add plugin",  // AddPlugin
    L"Choose a plugin",  // PluginTitle
    L"Plugins",  // PluginFilter
    L"could not be loaded",  // PluginNotLoaded
    L"Output devices",  // OutputDevices
    L"Outputs and microphones: priority, switching",  // DevicesSummary
    L"Switch when a device disconnects",  // SwitchOnLoss
    L"The sound goes to the highest device below that is still connected.",  // SwitchOnLossHint
    L"Return to a device that reconnects",  // ReturnToPreferred
    L"When the top device of the list connects again, the sound goes back to it.",  // ReturnToPreferredHint
    L"Priority",  // Priority
    L"Disconnected and disabled devices are not shown here. To manage one, first turn it on in the Windows sound settings (System → Sound → All sound devices). Virtual cables are left out. Click a device to use it now; the Next output device hotkey follows this order.",  // PriorityHint
    L"adds",  // AddsLatency
    L"Language, start with Windows, backup, log, quit",  // GeneralSummary
    L"Processing order",  // ProcessingOrder
    L"Drag the steps to change the order the microphone passes through them.",  // ProcessingOrderHint
    L"Listen to the microphone",  // MicMonitor
    L"Plays the processed microphone on your headphones, to try settings and plugins. Others still hear it only through the cable.",  // MicMonitorHint
    L"Only connected devices are shown; virtual cables are hidden. To use a disabled device, turn it on in the Windows sound settings.",  // HiddenDevicesHint
    L"Only connected devices are shown. To use a disabled device, turn it on in the Windows sound settings.",  // DisabledDevicesHint
    L"Colors",  // TrayIconColors
    L"Changes happen at once instead of moving; scrolling keeps a short glide.",  // ReduceMotionHint
    L"Level",  // MicLevel
    L"Speech peaking around −12 dB sounds right; keep the peaks below 0 dB or it distorts.",  // MicLevelHint
    L"copy",  // CopySuffix
    L"Never switch to",  // NeverSwitchTo
    L"Switching after a disconnect and the Next output device hotkey skip these devices. You can still use one by clicking it.",  // NeverSwitchToHint
    L"Every connected device is in Never switch to.",  // AllOutputsExcluded
    L"At the even balance the icon shows the headset's charge, with a bolt while it charges. Headsets that report no battery keep the bars.",  // TrayBatteryHint
    L"Welcome to OpenChatMix",  // TourWelcomeTitle
    L"Balance game and chat with one control, on any headset or speakers.",  // TourWelcomeText
    L"Ctrl + Alt + ← / → move the balance, Ctrl + Alt + ↓ evens it out. Change them in Settings → Hotkeys.",  // TourHotkeys
    L"On a SteelSeries headset with a ChatMix dial, the dial works too.",  // TourDial
    L"Click the icon in the tray to open this panel; the icon shows the balance.",  // TourTray
    L"Apps in groups",  // TourGroupsTitle
    L"ChatMix turns down one side: Game or Chat.",  // TourGroupsText
    L"Apps follow Game unless you put them in another group.",  // TourGroupsGame
    L"Discord and the Xbox party chat start in Chat.",  // TourGroupsChat
    L"Open a group on the Mixer page to add an app; the trash icon takes it out again.",  // TourGroupsAdd
    L"Extras when you need them",  // TourExtrasTitle
    L"OpenChatMix stays light: extras are off until you turn them on, and only then use memory.",  // TourExtrasText
    L"The Media group and the equalizer are off. Turn them on in Settings → Audio.",  // TourExtrasEq
    L"Virtual device mode gives Game and Chat devices of their own, for streams and recordings.",  // TourExtrasRouting
    L"The microphone chain adds noise suppression, an equalizer and VST plugins.",  // TourExtrasMic
    L"Make it yours",  // TourYoursTitle
    L"A few places worth a look.",  // TourYoursText
    L"Settings → Appearance: theme, colors and what the tray icon shows at the even balance, such as the battery.",  // TourYoursLook
    L"A SteelSeries headset gets a Headset tab with its own settings, from the equalizer to the microphone.",  // TourYoursHeadset
    L"OpenChatMix starts with Windows. Change that, or open this tour again, in Settings → General.",  // TourYoursStart
    L"Skip",  // TourSkip
    L"Back",  // TourBack
    L"Next",  // TourNext
    L"Get started",  // TourDone
    L"Show the tour",  // TourShow
    L"A short look at what OpenChatMix can do",  // TourShowHint
    L"Back",  // TipBack
    L"Keep the panel open",  // TipPin
    L"Let the panel hide again",  // TipUnpin
    L"Previous band",  // TipPreviousBand
    L"Next band",  // TipNextBand
    L"Remove the plugin",  // TipRemovePlugin
    L"Remove from the group; the app follows Game again",  // TipRemoveFromGroup
    L"Never switch to this device on its own",  // TipNeverSwitch
    L"Switch to this device again",  // TipSwitchAgain
    L"Rename",  // TipRename
    L"Make a copy",  // TipCopy
    L"Delete (to the Recycle Bin)",  // TipDelete
    L"Bars",  // TipMarkBars
    L"Square",  // TipMarkSquare
    L"Ring",  // TipMarkRing
    L"Equals sign",  // TipMarkEquals
    L"Headset battery",  // TipMarkBattery
    L"Same as the output",  // SameAsOutput
    L"None · Media plays with Game",  // RoutingMediaNone
    L"Virtual device",  // RoutingDevice
    L"Plays on",  // RoutingPlaysOn
    L"Media device",  // RoutingMediaDevice
    L"Apps that are not in Chat, Media or Aux play into this device. While the mode runs it is the default output, so the taskbar slider and the volume keys control it and the channels that play with it.",  // RoutingGameHint
    L"Apps in the Chat group play into this device. While the mode runs it is the default communications device, so calls land here too. ChatMix balances it against Game.",  // RoutingChatHint
    L"Media gets a virtual cable of its own, for example a third VB-Audio or Virtual Audio Cable; choosing one is up to you. ChatMix never changes it, its own Windows volume does. Don't pick the cable your microphone plays into. Without one, Media plays with Game.",  // RoutingMediaHint
    L"Line out",  // LineOut
    L"Line out plays",  // LineOutMode
    L"Speakers",  // OptSpeakers
    L"Streaming",  // OptStreaming
    L"Stream: main sound",  // StreamMain
    L"Stream: aux input",  // StreamAux
    L"Stream: microphone",  // StreamMic
    L"Screensaver on/off",  // StartScreensaver
    L"No screensaver",  // ScreensaverOffTitle
    L"Choose one on the Headset tab",  // ScreensaverOffText
    L"Mute game",  // MuteGame
    L"Game muted",  // GameMuted
    L"Game unmuted",  // GameUnmuted
    L"Only virtual audio cables are listed: a channel plays from a cable, never from a headset or speakers. To use a disabled cable, turn it on in the Windows sound settings.",  // ChannelDevicesHint
    L"Chat equalizer",  // ProfileChatEq
    L"Media equalizer",  // ProfileMediaEq
    L"Try it on the headset",  // IdleTest
    L"Shows it for a few seconds",  // IdleTestHint
    L"Test",  // IdleTestButton
    L"Mute media",  // MuteMedia
    L"Media muted",  // MediaMuted
    L"Media unmuted",  // MediaUnmuted
    L"Gives way while these SteelSeries GG apps show something on the screen: ",  // IdleGgApps
    L"Bluetooth icon",  // IdleBluetoothIcon
    L"Shows on the screensaver while the base station's Bluetooth is on: steady with a device connected, blinking slowly while it waits for one and fast while it pairs.",  // IdleBluetoothIconHint
    L"Top left",  // CornerTopLeft
    L"Top right",  // CornerTopRight
    L"Bottom left",  // CornerBottomLeft
    L"Bottom right",  // CornerBottomRight
    L"3rd party add-ons",  // AddOns
    L"GameSense programs on the headset's display without GG",  // AddOnsSummary
    L"Programs made for SteelSeries GameSense can show messages and more on the headset's display through OpenChatMix while SteelSeries GG is closed. OpenChatMix includes no such programs: you add one you already have by choosing its file, and OpenChatMix starts it and shows what it sends.",  // AddOnsHint
    L"SteelSeries GG is running, so it shows these programs itself. The add-ons start once GG is closed through its tray icon.",  // AddOnsGgHint
    L"Add-ons need a headset with a screen, such as the Arctis Nova Pro.",  // AddOnsNoDisplayHint
    L"File not found",  // AddOnMissing
    L"Running",  // AddOnRunning
    L"Waits until GG is closed",  // AddOnsWaitGg
    L"Needs a headset with a screen",  // AddOnsNoDisplay
    L"Not running",  // AddOnNotRunning
    L"Start with OpenChatMix",  // AddOnEnabled
    L"Runs while SteelSeries GG is closed and stops when GG starts.",  // AddOnEnabledHint
    L"Shows the screens the program describes for SteelSeries displays.",  // AddOnGenericHint
    L"Remove add-on",  // AddOnRemove
    L"Choose a GameSense program",  // AddOnBrowseTitle
    L"Mic muted",  // CardMuted
    L"You joined",  // CardSelfJoined
    L"You left",  // CardSelfLeft
    L"Joins the channel",  // CardJoins
    L"Leaves the channel",  // CardLeaves
    L"Events",  // AddOnEvents
    L"What each Discord event puts on the headset's display, as in SteelSeries GG.",  // AddOnEventsHint
    L"Message",  // EventMessage
    L"Someone talking",  // EventVoiceActivity
    L"You talking",  // EventYourVoice
    L"Your mic muted",  // EventMuted
    L"Someone joins your channel",  // EventUserJoined
    L"Someone leaves your channel",  // EventUserLeft
    L"You join a channel",  // EventYouJoined
    L"You leave the channel",  // EventYouLeft
    L"Show on the screen",  // AddOnShowEvent
    L"Repeat",  // AddOnRepeat
    L"Once",  // RepeatOnce
    L"Several times",  // RepeatTimes
    L"While it lasts",  // RepeatWhileOn
    L"The displays below play in turn, then the usual screen comes back.",  // RepeatHint
    L"The displays below play in turn for as long as the event lasts.",  // RepeatWhileOnHint
    L"Times",  // AddOnTimes
    L"Displays",  // AddOnDisplays
    L"Shown one after another, each for its time. Drag one to move it.",  // AddOnDisplaysHint
    L"Display",  // AddOnDisplay
    L"Add a display",  // AddOnAddDisplay
    L"Show on the headset",  // AddOnPreview
    L"Shows while the add-ons run, with sample names and text.",  // AddOnPreviewHint
    L"Reset to default",  // AddOnReset
    L"Shows",  // AddOnDisplayKind
    L"Text",  // AddOnKindText
    L"Image",  // AddOnKindImage
    L"Time",  // AddOnLength
    L"Icon",  // AddOnIcon
    L"Words",  // AddOnWords
    L"The heading is bold beside the icon, the text below it. Add a field and the event fills it in.",  // AddOnFieldsHint
    L"Heading",  // AddOnHeading
    L"Text",  // AddOnText
    L"Title",  // FieldTitle
    L"Message",  // FieldMessage
    L"User",  // FieldUser
    L"Channel",  // FieldChannel
    L"Image file",  // AddOnImageFile
    L"A picture or GIF, in black and white across the whole screen.",  // AddOnImageHint
    L"Remove display",  // AddOnRemoveDisplay
    L"Alex (#general)",  // PreviewTitle
    L"This is how a message looks on the display.",  // PreviewMessage
    L"Alex",  // PreviewUser
    L"General",  // PreviewChannel
    L"Visualizer",  // Visualizer
    L"Show while something plays",  // VisualizerShow
    L"Bars that follow the sound fill the whole display of the headset, like an equalizer. Turning the knob shows the usual screen for a moment; add-on screens such as Discord messages show on top.",  // VisualizerHint
    L"Shows for",  // VisualizerFor
    L"Music and video",  // VisualizerMedia
    L"Any sound",  // VisualizerSound
    L"While an app tells Windows it plays, as the media controls in Windows show it: players, YouTube in the browser and the like. The bars follow only that app, without Discord or the game.",  // VisualizerMediaHint
    L"Whenever the headset plays sound, games and calls too.",  // VisualizerSoundHint
    L"2.4 GHz",  // Link24Ghz
    L"3.5 mm",  // LinkJack
    L"Battery color",  // BatteryColor
    L"Theme",  // BatteryByTheme
    L"Charge",  // BatteryByCharge
    L"The battery takes the theme's accent color.",  // BatteryThemeHint
    L"From green when full to red when empty.",  // BatteryChargeHint
    L"Backup",  // SettingsBackup
    L"Export",  // SettingsExport
    L"Import",  // SettingsImport
    L"Settings, presets and plugins in one ZIP file. Import restarts OpenChatMix and keeps the current ones in Backups.",  // SettingsTransferHint
    L"Export settings",  // SettingsExportTitle
    L"Import settings",  // SettingsImportTitle
    L"OpenChatMix settings",  // SettingsFilter
    L"Saved:",  // SettingsExported
    L"The file could not be saved.",  // SettingsExportFailed
    L"This file holds no OpenChatMix settings.",  // SettingsImportFailed
    L"Next microphone",  // NextMicrophone
    L"No other microphone",  // NoOtherMicrophone
    L"Microphone processing is off",  // MicProcessingOff
    L"Experimental on this headset: if the sound does not change, please report it on GitHub.",  // EqExperimental
    L"Max noise reduction",  // DeepFilterReduction
    L"Lower values leave a little of the room in, which sounds more natural; Unlimited removes all the noise it can. DeepFilterNet adds about 30 ms.",  // DeepFilterReductionHint
    L"Unlimited",  // DeepFilterUnlimited
    L"Post-filter",  // DeepFilterPostFilter
    L"Removes a little more of the noise left between words; the voice may sound slightly thinner.",  // DeepFilterPostFilterHint
    L"Windows default",  // WindowsDefaultOutput
    L"Each group can play on a device of its own without virtual cables, for example Game and Chat on the headset and Media on the speakers. Windows sends the group's apps there, and ChatMix still balances Game and Chat.",  // GroupOutputsHint
    L"VST 2 and VST 3 effects run on this channel before its volume, top to bottom; click a plugin to open its window.",  // ChannelPluginsHint
    L"To remove noise from the voices of others, add DeepFilterNet-OpenChatMix.dll from the OpenChatMix releases on GitHub.",  // ChatPluginsHint
    L"Latency of the plugins",  // PluginsLatency
    L"Lower values leave a little of the room in, which sounds more natural; Unlimited removes all the noise it can. On a channel DeepFilterNet filters the mix of both sides and adds about 40 ms.",  // DeepFilterChannelHint
    L"Sidetone, boom mic",  // SidetoneBoomMic
    L"Sidetone, built-in mic",  // SidetoneOnEarMic
    L"Noise control",  // NoiseControl
    L"Noise cancelling level",  // NoiseCancellingLevel
    L"Transparency level",  // TransparencyLevel
    L"Home screen",  // HomeScreen
    L"Transparency",  // OptTransparency
    L"ANC",  // OptNoiseCancelling
    L"Detailed",  // OptDetailed
    L"Simple",  // OptSimple
    L"The settings of this headset are experimental: they follow a description of its protocol and are not yet confirmed on it. If one does not apply, please report it on GitHub.",  // HeadsetExperimental
    L"Mode",  // NoiseMode
    L"Diagnostics",  // LogSection
    L"Write a log",  // LogEnabled
    L"OpenChatMix.log records what the headset reports and any errors, for bug reports on GitHub. It may contain device and app names; turn it off when you are done.",  // LogHint
    L"Open the log folder",  // LogFolder
    L"For the knob in volume mode",  // VolumePopup
    L"Shows the headset volume when the knob on the GameDAC or base station turns.",  // VolumePopupHint
    L"Headset volume",  // HeadsetVolume
    L"spare",  // SpareBattery
    L"Effect",  // NvidiaAfxEffect
    L"Noise",  // NvidiaAfxNoise
    L"Room echo",  // NvidiaAfxEcho
    L"Both",  // NvidiaAfxBoth
    L"Strength",  // NvidiaAfxIntensity
    L"Lower values leave more of the original sound.",  // NvidiaAfxIntensityHint
    L"Loading the model on the graphics card…",  // NvidiaAfxLoading
    L"Runs on the NVIDIA graphics card.",  // NvidiaAfxReady
    L"The model did not load, so the sound passes unchanged. Install NVIDIA's Audio Effects redistributable for this graphics card; with the log on, it names the reason.",  // NvidiaAfxFailed
    L"Show popups",  // ShowPopups
    L"The balance, the volume and short notices in a corner of the screen.",  // ShowPopupsHint
    L"Corner of the screen",  // PopupCorner
    L"For the knob in ChatMix mode",  // KnobPopup
    L"Shows the balance when the knob on the GameDAC or base station turns.",  // KnobPopupHint
    L"Shows even while popups are off.",  // BatteryAlertHint
    L"For this game",  // PresetsForGame
    L"Type to search…",  // MenuSearchHint
    L"Nothing found",  // MenuNoMatches
    L"Saving in",  // EqSavingIn
    L"Done",  // EqSaved
    L"Noise cancelling on",  // NoiseCancellingOn
    L"Transparency on",  // TransparencyOn
    L"Noise control off",  // NoiseControlOff
    L"For noise control",  // NoisePopup
    L"Shows the mode when it changes with the headset's button.",  // NoisePopupHint
    L"Noise control on the base station screen",  // NoiseScreen
    L"Shows the new mode there for a moment when it changes with the headset's button, while SteelSeries GG is closed.",  // NoiseScreenHint
    L"For sound over Bluetooth, such as from a phone.",  // BluetoothEqHint
    L"Your voice on the headset's microphone, set in the headset itself: no virtual cable and no added latency.",  // MicEqHint
    L"Leave out of ChatMix: the app keeps its own volume",  // TipLeaveOutOfChatMix
    L"out of ChatMix",  // OutOfChatMix
    L"Aux",  // Aux
    L"Apps here ignore ChatMix; the Aux slider on the mixer sets their volume.",  // GroupAuxHint
    L"Aux group",  // AuxGroupToggle
    L"A second group like Media, as Aux in SteelSeries Sonar: its apps ignore ChatMix and have a volume of their own. In virtual device mode Aux needs a virtual device of its own.",  // AuxGroupHint
    L"None · Aux plays with Game",  // RoutingAuxNone
    L"Aux device",  // RoutingAuxDevice
    L"Aux gets a virtual cable of its own, apart from Media's; choosing one is up to you. ChatMix never changes it, its own Windows volume does. Don't pick the cable your microphone plays into. Without one, Aux plays with Game.",  // RoutingAuxHint
    L"Aux equalizer",  // ProfileAuxEq
    L"Mute aux",  // MuteAux
    L"Aux muted",  // AuxMuted
    L"Aux unmuted",  // AuxUnmuted
    L"Keep settings next to the app",  // PortableMode
    L"Portable mode: settings, presets and plugin states live in the folder of OpenChatMix.exe instead of %APPDATA%, so they travel with it. Switching moves them and restarts OpenChatMix.",  // PortableModeHint
    L"The settings could not be moved. The app's folder may be read-only, such as Program Files; move OpenChatMix.exe to a folder you can write to.",  // PortableFailed
    L"Headset's own device",  // RoutingOwnDevice
    L"This headset has Game and Chat devices of its own, so a virtual device is optional here. Without one, the channel plays straight on the headset, with no equalizer or plugins.",  // RoutingOwnDeviceHint
    L"The equalizer works on channels that have a virtual device, and on the processed microphone.",  // EqNeedsDevice
    L"Lighting",  // Lighting
    L"Earcup lights",  // EarcupLights
    L"Left earcup",  // LeftEarcup
    L"Right earcup",  // RightEarcup
    L"Mic unmuted",  // MicUnmutedLed
    L"Mic muted",  // MicMutedLed
    L"Saved for",  // SoundDeviceLabel
    L"Each headset and pair of speakers keeps its own equalizers and plugins; one used for the first time starts without them.",  // OutputSoundHint
    L"Each microphone keeps its own processing: noise suppression, equalizer, compressor and plugins.",  // MicSoundHint
    L"Devices",  // DevicesTitle
    L"Microphones",  // MicrophonesTab
    L"Switch when a microphone disconnects",  // MicSwitchOnLoss
    L"The highest microphone below that is still connected takes over.",  // MicSwitchOnLossHint
    L"Return to a microphone that reconnects",  // MicReturnToPreferred
    L"When the top microphone of the list connects again, it takes over again.",  // MicReturnToPreferredHint
    L"Disconnected and disabled microphones are not shown here; virtual cables are left out. The microphone you switch to becomes the Windows default, unless a virtual cable is the default, and the input of the microphone processing when one is chosen there. Click a microphone to use it now; the Next microphone hotkey follows this order.",  // MicPriorityHint
    L"Switching after a disconnect and the Next microphone hotkey skip these microphones. You can still use one by clicking it.",  // MicNeverSwitchToHint
    L"Every connected microphone is in Never switch to.",  // AllMicsExcluded
    L"No microphones found",  // NoMicrophones
    L"Let the computer sleep",  // AllowSleep
    L"Windows does not sleep while an audio stream is open, and virtual device mode and the microphone processing keep theirs open. With this on, they close them a minute after no app plays into the virtual devices or records the cable, and open them again when one does; the very start of a sound may then be cut.",  // AllowSleepHint
    L"Paused: no app plays into the virtual devices",  // RoutingPaused
    L"Paused: no app records the cable",  // MicPaused
    L"Device",  // ProfileDevice
    L"All devices",  // AllDevices
    L"For every headset and pair of speakers that has no settings of its own in this profile.",  // ProfileAllDevicesHint
    L"Uses the settings for all devices until you change something below.",  // ProfileInheritsHint
    L"Apply while you use this device: switch to another one during the game and its presets apply instead.",  // ProfileOwnHint
    L"Use the settings for all devices",  // ProfileUseAllDevices
    L"Mute light",  // MuteLightStyle
    L"Steady",  // OptSteady
    L"Breathing",  // OptBreathing
    L"Experimental, from SteelSeries' own description and not yet tried on a headset: start at a low volume. It plays only while OpenChatMix runs, which sets it again whenever the headset connects or turns on.",  // EqChipHint
    L"In-ear detection",  // InEarDetection
    L"Surround sound",  // SurroundSound
    L"case",  // CaseBattery
    L"Equalizer preset",  // EqualizerPreset
    L"Same as the Windows default",  // SameAsWindowsDefault
    L"Plays wherever the output goes. Turn this off to give the channel devices of its own, in the order you choose.",  // ChannelFollowHint
    L"Plays on the Windows default device. Turn this off to give the group devices of its own, in the order you choose.",  // GroupFollowHint
    L"Plays on the first device here that is connected and switched on, and moves to the next one when that device disconnects or its headset turns off. Click a device to put it first, or drag it to another place. Devices that are not connected are not shown.",  // ChannelPriorityHint
    L"Every connected device is in Never plays on.",  // AllChannelDevicesExcluded
    L"Never plays on",  // NeverPlaysOn
    L"These devices are skipped. When no other device of the list is left, the channel plays on the output.",  // ChannelExcludedHint
    L"These devices are skipped. When no other device of the list is left, the group plays on the Windows default device.",  // GroupExcludedHint
    L"Never play here",  // TipNeverPlayHere
    L"Play here again",  // TipPlayHereAgain
    L"Blink the dongle's light while the headset is off",  // DongleLightBlink
    L"While an add-on with a screen of its own runs, that screen shows instead of the animation.",  // IdleAddOnHint
    L"Loading…",  // AddOnLoading
    L"Searching…",  // AddOnSearching
    L"The add-on did not answer.",  // AddOnNoAnswer
    L"Keep on while sound plays",  // IdleWhileSound
    L"Sound does not hold the screensaver back. The visualizer, when it is on, still shows first while something plays.",  // IdleWhileSoundHint
    L"Plays on the headset's display even while sound plays, so the OLED does not burn in. The knob beside the display or a change in OpenChatMix brings the usual screen back until the delay passes again.",  // IdleHintWhileSound
    L"Button, single press",  // NoiseButton
    L"ANC on/off",  // NoiseButtonHeadset
    L"Transparency on/off",  // NoiseButtonTransparency
    L"Nothing",  // NoiseButtonNothing
    L"Experimental, and only while OpenChatMix runs: when a press turns ANC on, it switches the mode right after, so ANC still turns on for a moment. A press while ANC is on still turns it off, as the headset reports that just like the base station's menu. A double press and the menu work as before.",  // NoiseButtonHint
    L"Game louder",  // GameLouder
    L"Game quieter",  // GameQuieter
    L"Chat louder",  // ChatLouder
    L"Chat quieter",  // ChatQuieter
    L"Media louder",  // MediaLouder
    L"Media quieter",  // MediaQuieter
    L"Aux louder",  // AuxLouder
    L"Aux quieter",  // AuxQuieter
    L"Volume",  // VolumeHotkeys
    L"Each press moves the volume by 5%. Media and Aux show up while their group is on.",  // VolumeHotkeysHint
    L"Microphone louder",  // MicLouder
    L"Microphone quieter",  // MicQuieter
    L"Panel icon",  // PanelIcon
    L"Same as the tray icon",  // PanelIconLikeTray
    L"At the even balance the icon at the top of the panel takes the tray icon's mark. Turn this off to pick another.",  // PanelIconLikeTrayHint
    L"Android",  // BatteryAndroid
    L"As in Android: green while charging, red at 20% or less.",  // PanelBatteryAndroidHint
    L"In the battery color chosen above, with the theme's softer green while charging and red at 20% or less.",  // PanelBatteryThemeHint
    L"The ChatMix dial sets the balance on this headset. Chat apps play on its Chat device, the others on Game. To balance in OpenChatMix instead, turn it on in Settings → Audio.",  // BalanceOnHeadset
    L"Open in a window",  // TipOpenWindow
    L"Back to the panel",  // TipDockPanel
    L"Minimize",  // TipMinimize
    L"Maximize",  // TipMaximize
    L"Restore",  // TipRestore
    L"Close",  // TipClose
    L"Open the panel",  // TrayOpenPanel
    L"Open from the tray",  // OpenFromTray
    L"Last used",  // OpenLast
    L"Panel",  // OpenPanel
    L"Window",  // OpenWindow
    L"A click on the tray icon opens this. The other one is in the tray menu and in a button at the top.",  // OpenFromTrayHint
    L"Balance in OpenChatMix",  // BalanceInApp
    L"OpenChatMix can't read this headset's ChatMix dial. With this on, its slider and hotkeys balance Game and Chat as on other headphones; leave the dial in the middle.",  // BalanceInAppHint
    L"Support on Ko-fi",  // SupportKofi
    L"Bands",  // EqBands
    L"Basics",  // SectionBasics
    L"Help",  // SectionHelp
    L"Style",  // SectionStyle
    L"Actions",  // SectionActions
    L"Popups",  // SectionPopups
    L"Listening",  // SectionListening
    L"Processing",  // SectionProcessing
    L"Add-on",  // AddOnSection
    L"Choose what shows here",  // MixerCardsTip
    L"Nothing is chosen for this column.",  // MixerCardsEmpty
    L"Show in the tray",  // TrayIconShown
    L"Without the icon OpenChatMix keeps working, hotkeys and popups included: start it again to open it.",  // TrayIconShownHint
    L"Quick actions",  // QuickActions
    L"Cards",  // MixerCardsSection
    L"On",  // OptOn
    L"Quick actions on the Mixer",  // MixerColumn
    L"In a wide window: switches from the settings, the microphone and the devices beside ChatMix and the groups.",  // MixerColumnHint
    L"Screen timeout",  // ScreenTimeout
    L"After the timeout",  // ScreenTimeoutMode
    L"Dim",  // OptDim
    L"App sound",  // SectionAppSound
    L"Add an app's sound",  // MicAppSound
    L"Others hear the app together with your voice; the microphone's effects leave it alone. Turn off noise suppression in Discord, or it takes music for noise.",  // MicAppSoundHint
    L"App",  // MicAppSource
    L"Volume for others",  // MicAppLevel
    L"Quieter while I speak",  // MicAppDuck
    L"App sound in the microphone",  // MicAppToggle
    L"Windows cannot record a single app here: that needs Windows 10 version 2004 or later.",  // MicAppUnavailable
    L"Plays on the headset's display while no sound is playing, so the OLED does not burn in. Sound or a change in OpenChatMix brings the usual screen back, the knob does not.",  // IdleHintSilentKnob
    L"Plays on the headset's display even while sound plays, so the OLED does not burn in. A change in OpenChatMix or the screensaver's hotkey brings the usual screen back until the delay passes again, the knob does not.",  // IdleHintWhileSoundSilentKnob
    L"The base station ignores its own knob and buttons while the picture changes quickly, as with Stars or a fast GIF. Those on the headset still work.",  // IdleFastHint
    L"Bars that follow the sound fill the whole display of the headset, like an equalizer. Meanwhile the base station ignores its own knob and buttons; those on the headset still work. Add-on screens such as Discord messages show on top.",  // VisualizerHintSilentKnob
    L"This is the base station's own timeout, and sound does not hold it back. While OpenChatMix's screensaver plays, the base station does not start its own. If Start after is longer than Screen timeout, the base station acts first.",  // ScreenTimeoutHint
    L"Turns the DTS effect that SteelSeries GG installs in Windows on and off, and the icon on the base station with it. GG can stay closed. Without that effect only the icon changes.",  // SurroundHint
    L"Surround profile",  // SurroundProfile
    L"Stereo profile",  // StereoProfile
    L"Bass enhancement",  // BassEnhancement
    L"Dialogue enhancement",  // DialogueEnhancement
    L"Studio",  // OptStudio
    L"Cinema",  // OptCinema
    L"Default",  // OptDefault
    L"Small room",  // OptSmallRoom
    L"Large room",  // OptLargeRoom
    L"Experimental, not tried on a headset yet. The surround profile is for 5.1 and 7.1 sound, the stereo profile for two channels. Where nothing is selected, the choice made in GG stays: OpenChatMix cannot read it.",  // DtsHint
};
static_assert(IsComplete(kEnglish), "every Text needs a translation");

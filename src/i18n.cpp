#include "i18n.h"

#include <array>

namespace {

constexpr size_t kCount = static_cast<size_t>(Text::Count);

constexpr std::array<const wchar_t*, kCount> kEnglish = {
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
    L"Plays on the GameDAC screen while no sound is playing, so the OLED does not burn in. Sound or the GameDAC knob bring the usual screen back.",  // IdleHint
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
    L"GameSense programs on the GameDAC screen without GG",  // AddOnsSummary
    L"Programs made for SteelSeries GameSense can show messages and more on the GameDAC screen through OpenChatMix while SteelSeries GG is closed. OpenChatMix includes no such programs: you add one you already have by choosing its file, and OpenChatMix starts it and shows what it sends.",  // AddOnsHint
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
    L"What each Discord event puts on the GameDAC screen, as in SteelSeries GG.",  // AddOnEventsHint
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
    L"This is how a message looks on the GameDAC.",  // PreviewMessage
    L"Alex",  // PreviewUser
    L"General",  // PreviewChannel
    L"Visualizer",  // Visualizer
    L"Show while something plays",  // VisualizerShow
    L"Bars that follow the sound fill the whole GameDAC screen, like an equalizer. Turning the knob shows the usual screen for a moment; add-on screens such as Discord messages show on top.",  // VisualizerHint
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
    L"Lower values leave a little of the room in, which sounds more natural; Unlimited removes all the noise it can. DeepFilterNet adds about 20 ms.",  // DeepFilterReductionHint
    L"Unlimited",  // DeepFilterUnlimited
    L"Post-filter",  // DeepFilterPostFilter
    L"Removes a little more of the noise left between words; the voice may sound slightly thinner.",  // DeepFilterPostFilterHint
    L"Windows default",  // WindowsDefaultOutput
    L"Each group can play on a device of its own without virtual cables, for example Game and Chat on the headset and Media on the speakers. Windows sends the group's apps there, and ChatMix still balances Game and Chat.",  // GroupOutputsHint
    L"VST 2 and VST 3 effects run on this channel before its volume, top to bottom; click a plugin to open its window.",  // ChannelPluginsHint
    L"To remove noise from the voices of others, add DeepFilterNet-OpenChatMix.dll from the OpenChatMix releases on GitHub.",  // ChatPluginsHint
    L"Latency of the plugins",  // PluginsLatency
    L"Lower values leave a little of the room in, which sounds more natural; Unlimited removes all the noise it can. On a channel DeepFilterNet filters the mix of both sides and adds about 30 ms.",  // DeepFilterChannelHint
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
    L"Plays on the GameDAC screen even while sound plays, so the OLED does not burn in. The GameDAC knob or a change in OpenChatMix brings the usual screen back until the delay passes again.",  // IdleHintWhileSound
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
};

constexpr std::array<const wchar_t*, kCount> kUkrainian = {
    L"Без гарнітури",
    L"Без гарнітури · гарячі клавіші",
    L"Коліщатко: ChatMix",
    L"Коліщатко: гучність",
    L"Запущено SteelSeries GG — закрийте його",
    L"Гра",
    L"Чат",
    L"Медіа",
    L"Додати",
    L"Програми з'являться тут, щойно відтворять звук. Інші можна додати вручну.",
    L"не запущена",
    L"Додати програму",
    L"Пошук програми",
    L"Додати до",
    L"Обрати .exe",
    L"Оберіть програму",
    L"Програми",
    L"Немає запущених програм",
    L"Нічого не знайдено",
    L"Налаштування",
    L"Гарячі клавіші",
    L"Більше гри",
    L"Більше чату",
    L"Порівну",
    L"порівну",
    L"Не призначено",
    L"Натисніть клавіші",
    L"Натисніть на комбінацію, щоб змінити її. Підійде й одна клавіша, наприклад регулятор гучності на клавіатурі; тоді інші програми її не отримуватимуть.",
    L"Esc — скасувати · Backspace — прибрати",
    L"Червоні комбінації вже зайняті іншою програмою",
    L"Гарячі клавіші — у налаштуваннях",
    L"Загальне",
    L"Мова",
    L"Запускати разом з Windows",
    L"Для гарячих клавіш",
    L"Вийти з OpenChatMix",
    L"Працює з будь-якими навушниками чи колонками: баланс застосовується до типового пристрою виводу й керується гарячими клавішами або колесом миші. Коліщатко ChatMix і налаштування гарнітури доступні для Arctis Nova Pro Wired і Wireless, Nova 7, 7X, 7 Gen 2, Nova Elite, Arctis 7+, Nova 5X і Arctis 7.",
    L"Відкрити",
    L"Налаштування",
    L"Перепідключити гарнітуру",
    L"Вихід",
    L"Гарнітура",
    L"Еквалайзер",
    L"Власний",
    L"Скинути",
    L"Цей пресет зберігається в гарнітурі. Щоб змінити криву, оберіть «Власний».",
    L"Мікрофон",
    L"Гучність мікрофона",
    L"Самопрослуховування",
    L"Яскравість індикатора мікрофона",
    L"Звук",
    L"Підсилення",
    L"Обмежувач гучності",
    L"Дисплей",
    L"Яскравість",
    L"Затемнення екрана через",
    L"Живлення",
    L"Автовимкнення",
    L"Бездротовий зв'язок",
    L"Режим 2,4 ГГц",
    L"Bluetooth",
    L"Вмикати разом з гарнітурою",
    L"Приглушувати гру під час дзвінків",
    L"Вимк.",
    L"Низький",
    L"Середній",
    L"Високий",
    L"Ніколи",
    L"Без звуку",
    L"Швидкість",
    L"Дальність",
    L"хв",
    L"мс",
    L"Батарея",
    L"заряджається",
    L"Гарнітура вимкнена",
    L"Попереджати про SteelSeries GG",
    L"Запущено SteelSeries GG",
    L"Поки GG працює, він керує гарнітурою. Закрийте GG, щоб користуватися OpenChatMix.",
    L"Маршрутизація звуку",
    L"Режим віртуальних пристроїв",
    L"Змішувати гру й чат із двох віртуальних аудіопристроїв замість зміни гучності програм.",
    L"Пристрій для гри",
    L"Пристрій для чату",
    L"Вихід",
    L"Не вибрано",
    L"Гарнітура (автоматично)",
    L"Працює",
    L"Оберіть пристрої для гри й чату та вихід",
    L"Кожному каналу потрібен окремий пристрій, і жоден канал не може виводити звук на пристрій іншого",
    L"Вибраний пристрій недоступний",
    L"Сховати",
    L"Пристроїв відтворення не знайдено",
    L"Зберегти",
    L"Імпорт",
    L"Папка",
    L"Мої пресети",
    L"Пресети еквалайзера",
    L"Зберегти пресет еквалайзера",
    L"Імпортувати пресет еквалайзера",
    L"Мій пресет",
    L"Заставка",
    L"Анімація",
    L"Зорі",
    L"Годинник",
    L"Гра «Життя»",
    L"Чорний екран",
    L"Зображення або GIF",
    L"Запускати через",
    L"с",
    L"Файл",
    L"Обрати",
    L"Оберіть зображення або GIF",
    L"Зображення",
    L"Відтворюється на дисплеї GameDAC, поки немає звуку, щоб OLED не вигорав. Звук або коліщатко GameDAC повертають звичайний екран.",
    L"Зараз на екрані",
    L"Вмикати пристрої разом з режимом",
    L"Вмикає пристрої для гри й чату та робить їх типовими у Windows, поки режим працює, і вимикає, коли режим зупинено або OpenChatMix закрито.",
    L"Оберіть нижче будь-які два віртуальні аудіокабелі; поширені обираються автоматично.",
    L"Windows не перемкнув пристрої",
    L"Мікшер",
    L"Групи",
    L"Поки немає програм",
    L"Гучністю цих програм керує сторона гри. Сюди ж потрапляють програми без групи; прибрані з неї залишаються поза ChatMix, доки ви не додасте їх знову.",
    L"Гучністю цих програм керує сторона чату.",
    L"Ці програми не залежать від ChatMix; їхню гучність задає повзунок «Медіа» в мікшері.",
    L"Відтворення на",
    L"Еквалайзер працює в режимі віртуальних пристроїв, де гра й чат проходять через OpenChatMix, а також на обробленому мікрофоні.",
    L"Налаштування звуку",
    L"Пресети",
    L"Смуга",
    L"Пік",
    L"Полиця НЧ",
    L"Полиця ВЧ",
    L"Зріз ВЧ",
    L"Зріз НЧ",
    L"Режекція",
    L"Частота",
    L"Рівень",
    L"Передпідсилення",
    L"Тип",
    L"OpenChatMix",
    L"Із SteelSeries GG",
    L"Вигляд",
    L"Тема, колір, фон",
    L"Звук",
    L"Групи, віртуальні пристрої, приглушення",
    L"Сповіщення",
    L"Спливаючі вікна, батарея, SteelSeries GG",
    L"Профілі програм",
    L"Баланс і еквалайзери, що діють, поки програма запущена",
    L"Тема",
    L"Авто",
    L"Світла",
    L"Темна",
    L"Контраст",
    L"Звичайний",
    L"Середній",
    L"Високий",
    L"Колір",
    L"Колір акценту Windows",
    L"Власний колір",
    L"Відтінок",
    L"Насиченість",
    L"Введіть HEX-код, наприклад #3B82F6",
    L"Колір гри",
    L"Колір чату",
    L"Підібраний до кольору гри",
    L"Кольори лишаються м'якими, а чат завжди має власний відтінок поруч із грою, тож обидві сторони легко розрізнити.",
    L"Фон",
    L"Акрил",
    L"Mica",
    L"Суцільний",
    L"Менше анімацій",
    L"Значок у треї",
    L"Кольоровий",
    L"Монохромний",
    L"Група «Медіа»",
    L"Програми з «Медіа» не залежать від ChatMix і мають власну гучність. У режимі віртуальних пристроїв «Медіа» потребує окремого віртуального пристрою.",
    L"Спрямовувати програми на їхні пристрої",
    L"Програми чату відтворюються на пристрої чату, решта — на пристрої гри. Деякі програми перемкнуться лише після перезапуску.",
    L"Приглушувати гру під час чату",
    L"Поки в чаті є звук, сторона гри стає тихішою.",
    L"Приглушувати на",
    L"Для коліщатка на гарнітурі",
    L"Показує баланс під час обертання коліщатка ChatMix на гарнітурі.",
    L"Попередження про низький заряд",
    L"Попереджати при",
    L"Низький заряд",
    L"скоро зарядіть",
    L"Вимкнути звук чату",
    L"Звук чату вимкнено",
    L"Звук чату увімкнено",
    L"Додати гру",
    L"Додайте програму чи гру: її баланс і еквалайзери діятимуть, поки вона запущена, і скасуються, коли вона закриється.",
    L"Баланс",
    L"Еквалайзер гри",
    L"Еквалайзер гарнітури",
    L"Без змін",
    L"Видалити профіль",
    L"Еквалайзер",
    L"Ефекти",
    L"Підсилення басів",
    L"Підсилення верхів",
    L"Чіткість голосу",
    L"Розумна гучність",
    L"Вирівнює гучні й тихі моменти.",
    L"Вимк.",
    L"Тихо",
    L"Помірно",
    L"Гучно",
    L"Додає вкладку «Еквалайзер»: у режимі віртуальних пристроїв — для гри, чату й медіа, для мікрофона — завжди.",
    L"Керувати пресетами…",
    L"Ігрові пресети",
    L"Пресет замінює власну криву; незбережену криву спершу буде збережено в «Мої пресети».",
    L"Резервна копія власної кривої",
    L"Оновлення",
    L"Перевіряти оновлення",
    L"Раз на день, із релізів проєкту на GitHub. Більше нічого не надсилається.",
    L"Перевірити",
    L"Перевірка…",
    L"Найновіша версія",
    L"Нова версія",
    L"Встановити",
    L"Завантаження…",
    L"Не вдалося оновити",
    L"Не вдалося перевірити",
    L"Відкрити сторінку",
    L"Нову версію можна встановити в налаштуваннях.",
    L"Версія",
    L"Значок при рівному балансі",
    L"гарячі клавіші",
    L"Наступний пристрій виводу",
    L"Пристрій виводу",
    L"Іншого пристрою виводу немає",
    L"Колесо миші",
    L"Затисніть клавіші й крутіть колесо: вгору — більше чату, вниз — більше гри. Натискання на колесо вирівнює баланс. Перехоплюється лише ця комбінація, тож масштабування через Ctrl чи Ctrl + Alt з колесом працює як раніше.",
    L"Мік",
    L"Шумодав, компресор, еквалайзер, плагіни",
    L"Обробляти мікрофон",
    L"Оброблений сигнал мікрофона подається у віртуальний кабель. Оберіть вихід цього кабелю, наприклад CABLE Output, як мікрофон у Discord, OBS чи грі.",
    L"Мікрофон",
    L"Віртуальний кабель",
    L"Типовий у Windows",
    L"Автоматично (CABLE Input)",
    L"Немає віртуального кабелю для мікрофона. Встановіть VB-Audio Virtual Cable або оберіть кабель.",
    L"Тримати рівні",
    L"Windows і програми для дзвінків самі знижують рівень мікрофона. Цей параметр утримує обидва кінці кабелю на 100%, а мікрофон — на 100% або на рівні, який задали його гарячі клавіші гучності.",
    L"Шумодав",
    L"Звичайний",
    L"Сильний",
    L"«Звичайний» прибирає шум вентиляторів, клавіатури й кімнати; «Сильний» ще й приглушує мікрофон, поки ви мовчите.",
    L"Компресор",
    L"Легкий",
    L"Середній",
    L"Сильний",
    L"Робить тиху мову гучнішою, а гучну — тихішою.",
    L"Еквалайзер",
    L"Плагіни",
    L"Ефекти VST 2 і VST 3 працюють після вбудованих кроків, згори донизу; натисніть на плагін, щоб відкрити його вікно. Для шумодаву на основі ШІ додайте DeepFilterNet-OpenChatMix.dll з релізів OpenChatMix на GitHub або, з відеокартою NVIDIA RTX, NVAudioEffects.dll з пакета NVIDIA Audio Effects.",
    L"Додати плагін",
    L"Оберіть плагін",
    L"Плагіни",
    L"не вдалося завантажити",
    L"Пристрої виводу",
    L"Виводи й мікрофони: пріоритет, перемикання",
    L"Перемикати, коли пристрій відключається",
    L"Звук перейде на перший підключений пристрій зі списку нижче.",
    L"Повертатися на пристрій, коли він підключається",
    L"Коли перший пристрій зі списку знову підключається, звук повертається на нього.",
    L"Пріоритет",
    L"Відключені й вимкнені пристрої тут не показуються. Щоб керувати таким пристроєм, спершу увімкніть його в параметрах звуку Windows (Система → Звук → Усі звукові пристрої). Віртуальні кабелі приховано. Натисніть на пристрій, щоб перемкнутися на нього; гаряча клавіша «Наступний пристрій виводу» перемикає в цьому порядку.",
    L"додає",
    L"Мова, запуск з Windows, резервна копія, лог, вихід",
    L"Порядок обробки",
    L"Перетягуйте кроки, щоб змінити порядок, у якому їх проходить мікрофон.",
    L"Слухати мікрофон",
    L"Відтворює оброблений мікрофон у навушниках, щоб перевіряти налаштування й плагіни. Інші й далі чують його лише через кабель.",
    L"Показано лише підключені пристрої; віртуальні кабелі приховано. Щоб використати вимкнений пристрій, увімкніть його в параметрах звуку Windows.",
    L"Показано лише підключені пристрої. Щоб використати вимкнений пристрій, увімкніть його в параметрах звуку Windows.",
    L"Кольори",
    L"Зміни відбуваються миттєво, без анімації; прокручування лишається плавним.",
    L"Рівень",
    L"Голос із піками близько −12 дБ звучить добре; тримайте піки нижче 0 дБ, інакше звук спотворюється.",
    L"копія",
    L"Не перемикатися на",
    L"Перемикання після відключення й гаряча клавіша «Наступний пристрій виводу» оминають ці пристрої. Перемкнутися на такий пристрій можна, натиснувши на нього.",
    L"Усі підключені пристрої в списку «Не перемикатися на».",
    L"При рівному балансі значок показує заряд гарнітури, а під час заряджання — ще й блискавку. Для гарнітур, що не передають рівень заряду, лишаються смужки.",
    L"Вітаємо в OpenChatMix",
    L"Баланс гри й чату одним рухом — на будь-яких навушниках чи колонках.",
    L"Ctrl + Alt + ← / → змінюють баланс, Ctrl + Alt + ↓ вирівнює його. Змінити їх можна в Налаштування → Гарячі клавіші.",
    L"На гарнітурах SteelSeries баланс регулює й коліщатко ChatMix.",
    L"Натисніть значок у треї, щоб відкрити цю панель; значок показує баланс.",
    L"Програми в групах",
    L"ChatMix приглушує одну зі сторін: гру або чат.",
    L"Програми належать до гри, доки ви не перенесете їх в іншу групу.",
    L"Discord і чат вечірок Xbox одразу потрапляють у «Чат».",
    L"Відкрийте групу на вкладці «Мікшер», щоб додати програму; значок кошика прибирає її з групи.",
    L"Більше — коли потрібно",
    L"OpenChatMix лишається легким: додаткові функції вимкнені, доки ви їх не ввімкнете, і лише тоді займають пам'ять.",
    L"Група «Медіа» й еквалайзер вимкнені. Увімкніть їх у Налаштування → Звук.",
    L"Режим віртуальних пристроїв дає грі й чату окремі пристрої — для стрімів і записів.",
    L"Обробка мікрофона додає шумодав, еквалайзер і VST-плагіни.",
    L"Під себе",
    L"Кілька місць, які варто переглянути.",
    L"Налаштування → Вигляд: тема, кольори й те, що значок у треї показує при рівному балансі, наприклад заряд батареї.",
    L"Для гарнітур SteelSeries з'являється окрема вкладка з їхніми налаштуваннями — від еквалайзера до мікрофона.",
    L"OpenChatMix запускається разом з Windows. Змінити це чи відкрити знайомство знову можна в Налаштування → Загальне.",
    L"Пропустити",
    L"Назад",
    L"Далі",
    L"Почати",
    L"Показати знайомство",
    L"Коротко про те, що вміє OpenChatMix",
    L"Назад",
    L"Не ховати панель",
    L"Знову ховати панель",
    L"Попередня смуга",
    L"Наступна смуга",
    L"Прибрати плагін",
    L"Прибрати з групи; програма знову належатиме до гри",
    L"Не перемикатися на цей пристрій автоматично",
    L"Знову перемикатися на цей пристрій",
    L"Перейменувати",
    L"Створити копію",
    L"Видалити (у Кошик)",
    L"Смужки",
    L"Квадрат",
    L"Кільце",
    L"Знак «=»",
    L"Батарея гарнітури",
    L"Як основний вихід",
    L"Немає · «Медіа» відтворюється разом із грою",
    L"Віртуальний пристрій",
    L"Відтворення на",
    L"Пристрій для медіа",
    L"Програми, що не входять у «Чат», «Медіа» чи «Aux», виводять звук на цей пристрій. Поки режим працює, він є типовим пристроєм виводу, тож повзунок на панелі завдань і клавіші гучності керують ним і каналами, що відтворюються разом із ним.",
    L"Програми з групи «Чат» виводять звук на цей пристрій. Поки режим працює, він є типовим пристроєм зв'язку, тож дзвінки теж ідуть сюди. ChatMix урівноважує його з грою.",
    L"«Медіа» отримує власний віртуальний кабель, наприклад третій VB-Audio чи Virtual Audio Cable; який саме — обираєте ви. ChatMix його не змінює — лише власна гучність у Windows. Не обирайте кабель, на який виводиться мікрофон. Без нього «Медіа» відтворюється разом із грою.",
    L"Лінійний вихід",
    L"Режим лінійного виходу",
    L"Колонки",
    L"Стрімінг",
    L"Стрім: основний звук",
    L"Стрім: aux-вхід",
    L"Стрім: мікрофон",
    L"Заставка: увімк./вимк.",
    L"Заставку не вибрано",
    L"Оберіть її на вкладці «Гарнітура»",
    L"Вимкнути звук гри",
    L"Звук гри вимкнено",
    L"Звук гри увімкнено",
    L"Тут лише віртуальні аудіокабелі: канал отримує звук із кабелю, а не з навушників чи колонок. Щоб використати вимкнений кабель, увімкніть його в параметрах звуку Windows.",
    L"Еквалайзер чату",
    L"Еквалайзер медіа",
    L"Спробувати на гарнітурі",
    L"Показує її кілька секунд",
    L"Тест",
    L"Вимкнути звук медіа",
    L"Звук медіа вимкнено",
    L"Звук медіа увімкнено",
    L"Поступається, поки ці програми SteelSeries GG щось показують на екрані: ",
    L"Значок Bluetooth",
    L"Показується на заставці, поки Bluetooth базової станції увімкнено: горить постійно, коли пристрій підключено, повільно блимає, поки підключення немає, і швидко — під час сполучення.",
    L"Угорі ліворуч",
    L"Угорі праворуч",
    L"Унизу ліворуч",
    L"Унизу праворуч",
    L"Сторонні доповнення",
    L"Програми GameSense на екрані GameDAC без GG",
    L"Програми, зроблені для SteelSeries GameSense, можуть показувати повідомлення та інше на екрані GameDAC через OpenChatMix, поки SteelSeries GG закритий. OpenChatMix не містить таких програм: ви додаєте наявну, вибравши її файл, а OpenChatMix запускає її й показує те, що вона надсилає.",
    L"SteelSeries GG працює, тож показує ці програми сам. Доповнення запустяться, щойно GG закриють через його значок у треї.",
    L"Доповненням потрібна гарнітура з екраном, як-от Arctis Nova Pro.",
    L"Файл не знайдено",
    L"Працює",
    L"Очікує закриття GG",
    L"Потрібна гарнітура з екраном",
    L"Не працює",
    L"Запускати з OpenChatMix",
    L"Працює, поки SteelSeries GG закритий, і зупиняється, коли GG запускається.",
    L"Показує екрани, які програма описує для дисплеїв SteelSeries.",
    L"Прибрати доповнення",
    L"Виберіть програму GameSense",
    L"Мікрофон вимкнено",
    L"Ви приєдналися",
    L"Ви вийшли",
    L"Заходить у канал",
    L"Виходить з каналу",
    L"Події",
    L"Що кожна подія Discord показує на екрані GameDAC, як у SteelSeries GG.",
    L"Повідомлення",
    L"Хтось говорить",
    L"Ви говорите",
    L"Ваш мікрофон вимкнено",
    L"Хтось заходить у ваш канал",
    L"Хтось виходить з вашого каналу",
    L"Ви заходите в канал",
    L"Ви виходите з каналу",
    L"Показувати на екрані",
    L"Повтор",
    L"Один раз",
    L"Кілька разів",
    L"Поки триває",
    L"Кадри нижче показуються по черзі, потім повертається звичайний екран.",
    L"Кадри нижче показуються по черзі, поки триває подія.",
    L"Скільки разів",
    L"Кадри",
    L"Показуються один за одним, кожен свій час. Перетягніть кадр, щоб пересунути.",
    L"Кадр",
    L"Додати кадр",
    L"Показати на гарнітурі",
    L"Показує, поки працюють доповнення, з тестовими іменами й текстом.",
    L"Скинути до типових",
    L"Показує",
    L"Текст",
    L"Зображення",
    L"Час",
    L"Значок",
    L"Слова",
    L"Заголовок виділено жирним поруч зі значком, текст — під ним. Додайте поле, і подія підставить його значення.",
    L"Заголовок",
    L"Текст",
    L"Заголовок",
    L"Повідомлення",
    L"Користувач",
    L"Канал",
    L"Файл зображення",
    L"Зображення чи GIF, чорно-біле, на весь екран.",
    L"Прибрати кадр",
    L"Олекса (#загальний)",
    L"Ось так повідомлення виглядає на GameDAC.",
    L"Олекса",
    L"Загальний",
    L"Візуалізатор",
    L"Показувати під час відтворення",
    L"Стовпчики, що реагують на звук, заповнюють увесь дисплей GameDAC, як в еквалайзері. Поворот коліщатка на мить повертає звичайний екран; екрани доповнень, як-от повідомлення Discord, з'являються поверх.",
    L"Показувати для",
    L"Музики й відео",
    L"Будь-якого звуку",
    L"Поки програма повідомляє Windows про відтворення, як у медіаелементах керування Windows: плеєри, YouTube у браузері тощо. Стовпчики показують лише цю програму, без Discord і гри.",
    L"Щоразу, коли гарнітура відтворює звук, зокрема в іграх і дзвінках.",
    L"2,4 ГГц",
    L"3,5 мм",
    L"Колір батареї",
    L"Тема",
    L"Заряд",
    L"Батарея має акцентний колір теми.",
    L"Від зеленого, коли повна, до червоного, коли порожня.",
    L"Резервна копія",
    L"Експорт",
    L"Імпорт",
    L"Налаштування, пресети й плагіни в одному ZIP-файлі. Імпорт перезапускає OpenChatMix, а поточні налаштування зберігає в Backups.",
    L"Експорт налаштувань",
    L"Імпорт налаштувань",
    L"Налаштування OpenChatMix",
    L"Збережено:",
    L"Не вдалося зберегти файл.",
    L"У цьому файлі немає налаштувань OpenChatMix.",
    L"Наступний мікрофон",
    L"Немає іншого мікрофона",
    L"Обробку мікрофона вимкнено",
    L"Експериментально для цієї гарнітури: якщо звук не змінюється, повідомте про це на GitHub.",
    L"Найбільше приглушення шуму",
    L"Менші значення лишають трохи звуку кімнати, і голос звучить природніше; «Без обмеження» прибирає весь шум, який може. DeepFilterNet додає близько 20 мс.",
    L"Без обмеження",
    L"Постфільтр",
    L"Прибирає ще трохи шуму, що лишився між словами; голос може звучати трохи тонше.",
    L"Типовий у Windows",
    L"Кожна група може відтворюватися на окремому пристрої без віртуальних кабелів, наприклад гра й чат у гарнітурі, а медіа на колонках. Windows спрямовує туди програми групи, а ChatMix і далі врівноважує гру й чат.",
    L"Ефекти VST 2 і VST 3 працюють на цьому каналі до його гучності, згори донизу; натисніть на плагін, щоб відкрити його вікно.",
    L"Щоб прибрати шум із голосів співрозмовників, додайте DeepFilterNet-OpenChatMix.dll з релізів OpenChatMix на GitHub.",
    L"Затримка плагінів",
    L"Менші значення лишають трохи звуку кімнати, і голос звучить природніше; «Без обмеження» прибирає весь шум, який може. На каналі DeepFilterNet обробляє суміш обох боків і додає близько 30 мс.",
    L"Самопрослуховування, знімний мікрофон",
    L"Самопрослуховування, вбудований мікрофон",
    L"Керування шумом",
    L"Рівень шумозаглушення",
    L"Рівень прозорості",
    L"Головний екран",
    L"Прозорість",
    L"ANC",
    L"Детальний",
    L"Простий",
    L"Налаштування цієї гарнітури експериментальні: вони працюють за описом її протоколу й ще не підтверджені на ній. Якщо якесь не застосовується, повідомте про це на GitHub.",
    L"Режим",
    L"Діагностика",
    L"Вести лог",
    L"OpenChatMix.log записує, що повідомляє гарнітура, і помилки, для звітів про баги на GitHub. Він може містити назви пристроїв і програм; вимкніть його, коли закінчите.",
    L"Відкрити папку з логом",
    L"Для коліщатка в режимі гучності",
    L"Показує гучність навушників під час обертання коліщатка на GameDAC або базовій станції.",
    L"Гучність навушників",
    L"запасна",
    L"Ефект",
    L"Шум",
    L"Луна кімнати",
    L"Обидва",
    L"Сила",
    L"Менші значення лишають більше початкового звуку.",
    L"Модель завантажується на відеокарту…",
    L"Працює на відеокарті NVIDIA.",
    L"Модель не завантажилась, тож звук проходить без змін. Установіть пакет NVIDIA Audio Effects для цієї відеокарти; з увімкненим логом у ньому буде причина.",
    L"Показувати спливаючі вікна",
    L"Баланс, гучність і короткі повідомлення в куті екрана.",
    L"Кут екрана",
    L"Для коліщатка в режимі ChatMix",
    L"Показує баланс під час обертання коліщатка на GameDAC або базовій станції.",
    L"З'являється, навіть коли спливаючі вікна вимкнено.",
    L"Для цієї гри",
    L"Друкуйте, щоб шукати…",
    L"Нічого не знайдено",
    L"Збереження за",
    L"Готово",
    L"Шумозаглушення ввімкнено",
    L"Прозорість увімкнено",
    L"Керування шумом вимкнено",
    L"Для керування шумом",
    L"Показує режим, коли його змінюють кнопкою на гарнітурі.",
    L"Керування шумом на екрані базової станції",
    L"Ненадовго показує там новий режим, коли його змінюють кнопкою на гарнітурі, поки SteelSeries GG закрито.",
    L"Для звуку через Bluetooth, наприклад із телефона.",
    L"Ваш голос у мікрофоні гарнітури, налаштовується в самій гарнітурі: без віртуального кабелю й без додаткової затримки.",
    L"Прибрати з ChatMix: програма матиме власну гучність",
    L"поза ChatMix",
    L"Aux",
    L"Ці програми не залежать від ChatMix; їхню гучність задає повзунок «Aux» у мікшері.",
    L"Група «Aux»",
    L"Друга група на кшталт «Медіа», як Aux у SteelSeries Sonar: її програми не залежать від ChatMix і мають власну гучність. У режимі віртуальних пристроїв «Aux» потребує окремого віртуального пристрою.",
    L"Немає · «Aux» відтворюється разом із грою",
    L"Пристрій для Aux",
    L"«Aux» отримує власний віртуальний кабель, окремий від кабелю «Медіа»; який саме — обираєте ви. ChatMix його не змінює — лише власна гучність у Windows. Не обирайте кабель, на який виводиться мікрофон. Без нього «Aux» відтворюється разом із грою.",
    L"Еквалайзер Aux",
    L"Вимкнути звук Aux",
    L"Звук Aux вимкнено",
    L"Звук Aux увімкнено",
    L"Зберігати налаштування біля програми",
    L"Портативний режим: налаштування, пресети й стани плагінів лежать у теці OpenChatMix.exe, а не в %APPDATA%, тож переносяться разом із програмою. Перемикання переносить їх і перезапускає OpenChatMix.",
    L"Не вдалося перенести налаштування. Тека програми може бути лише для читання, як-от Program Files; перенесіть OpenChatMix.exe у теку, куди можна записувати.",
    L"Власний пристрій гарнітури",
    L"Ця гарнітура має власні пристрої для гри й чату, тож віртуальний пристрій тут необов'язковий. Без нього канал грає просто на гарнітуру, без еквалайзера й плагінів.",
    L"Еквалайзер працює на каналах із віртуальним пристроєм, а також на обробленому мікрофоні.",
    L"Підсвітка",
    L"Підсвітка амбушур",
    L"Ліва амбушура",
    L"Права амбушура",
    L"Мікрофон увімкнено",
    L"Мікрофон вимкнено",
    L"Збережено для",
    L"Кожні навушники й колонки мають власні еквалайзери й плагіни; пристрій, підключений уперше, починає без них.",
    L"Кожен мікрофон має власну обробку: шумодав, еквалайзер, компресор і плагіни.",
    L"Пристрої",
    L"Мікрофони",
    L"Перемикати, коли мікрофон відключається",
    L"Мікрофоном стане перший підключений зі списку нижче.",
    L"Повертатися на мікрофон, коли він підключається",
    L"Коли перший мікрофон зі списку знову підключається, програма повертається на нього.",
    L"Відключені й вимкнені мікрофони тут не показуються; віртуальні кабелі приховано. Мікрофон, на який програма перемикається, стає мікрофоном Windows за замовчуванням (якщо за замовчуванням не віртуальний кабель), а також входом обробки мікрофона, якщо його там вибрано. Натисніть на мікрофон, щоб перемкнутися на нього; гаряча клавіша «Наступний мікрофон» перемикає в цьому порядку.",
    L"Перемикання після відключення й гаряча клавіша «Наступний мікрофон» оминають ці мікрофони. Перемкнутися на такий мікрофон можна, натиснувши на нього.",
    L"Усі підключені мікрофони в списку «Не перемикатися на».",
    L"Мікрофонів не знайдено",
    L"Дозволяти комп'ютеру засинати",
    L"Windows не засинає, поки відкритий аудіопотік, а режим віртуальних пристроїв і обробка мікрофона тримають свої потоки відкритими. Коли це ввімкнено, вони закривають їх через хвилину після того, як жодна програма не грає у віртуальні пристрої й не записує кабель, і відкривають знову, щойно якась почне; самий початок звуку тоді може обрізатися.",
    L"Пауза: жодна програма не грає у віртуальні пристрої",
    L"Пауза: жодна програма не записує кабель",
    L"Пристрій",
    L"Усі пристрої",
    L"Для всіх навушників і колонок, які не мають у цьому профілі власних налаштувань.",
    L"Поки ви нічого не зміните нижче, діють налаштування для всіх пристроїв.",
    L"Діють, поки ви користуєтеся цим пристроєм: якщо під час гри перейти на інший, застосуються його пресети.",
    L"Брати налаштування для всіх пристроїв",
    L"Індикатор вимкнення мікрофона",
    L"Постійно",
    L"Пульсує",
    L"Експериментально, за власним описом SteelSeries і ще без перевірки на гарнітурі: почніть із тихої гучності. Він діє лише, поки працює OpenChatMix, а програма задає його знову щоразу, коли гарнітура підключається чи вмикається.",
    L"Визначення, чи навушники у вухах",
    L"Об'ємний звук",
    L"кейс",
    L"Пресет еквалайзера",
    L"Як типовий у Windows",
    L"Відтворюється там само, де основний вихід. Вимкніть, щоб задати каналу власні пристрої в потрібному порядку.",
    L"Відтворюється на типовому пристрої Windows. Вимкніть, щоб задати групі власні пристрої в потрібному порядку.",
    L"Звук іде на перший пристрій у списку, який підключено й увімкнено, а коли той відключається чи його гарнітура вимикається, переходить на наступний. Натисніть на пристрій, щоб поставити його першим, або перетягніть його на інше місце. Відключені пристрої тут не показуються.",
    L"Усі підключені пристрої в списку «Ніколи не відтворювати на».",
    L"Ніколи не відтворювати на",
    L"Ці пристрої пропускаються. Коли інших пристроїв зі списку не лишилося, канал відтворюється на основному виході.",
    L"Ці пристрої пропускаються. Коли інших пристроїв зі списку не лишилося, група відтворюється на типовому пристрої Windows.",
    L"Ніколи не відтворювати тут",
    L"Знову відтворювати тут",
    L"Блимати індикатором донгла, поки гарнітура вимкнена",
    L"Поки працює доповнення з власним екраном, замість анімації показується його екран.",
    L"Завантаження…",
    L"Пошук…",
    L"Доповнення не відповіло.",
    L"Запускати й під час звуку",
    L"Звук не відкладає заставку. Візуалізатор, коли він увімкнений, і далі показується першим, поки щось грає.",
    L"Відтворюється на дисплеї GameDAC і під час звуку, щоб OLED не вигорав. Коліщатко GameDAC або зміна в OpenChatMix повертають звичайний екран, доки знову не мине затримка.",
    L"Одне натискання",
    L"ANC увімк./вимк.",
    L"Прозорість увімк./вимк.",
    L"Нічого",
    L"Експериментально і лише поки OpenChatMix працює: коли натискання кнопки гарнітури вмикає ANC, він одразу перемикає режим, тож ANC на мить таки вмикається. Натискання, коли ANC увімкнено, все одно його вимикає: гарнітура повідомляє про це так само, як меню базової станції. Подвійне натискання й меню працюють як і раніше.",
    L"Гра: гучніше",
    L"Гра: тихіше",
    L"Чат: гучніше",
    L"Чат: тихіше",
    L"Медіа: гучніше",
    L"Медіа: тихіше",
    L"Aux: гучніше",
    L"Aux: тихіше",
    L"Гучність",
    L"Кожне натискання змінює гучність на 5%. Медіа й Aux з'являються, поки їхню групу ввімкнено.",
    L"Мікрофон: гучніше",
    L"Мікрофон: тихіше",
    L"Значок у панелі",
    L"Такий самий, як у треї",
    L"При рівному балансі значок угорі панелі стає тим самим знаком, що й у треї. Вимкніть, щоб обрати інший.",
    L"Android",
    L"Як в Android: зелена під час заряджання, червона при 20% і менше.",
    L"Колір батареї, обраний вище, а під час заряджання й при 20% і менше — м'якші зелений і червоний з теми.",
    L"На цій гарнітурі баланс задає коліщатко ChatMix. Програми з групи «Чат» грають на її пристрої Chat, решта — на Game. Щоб балансувати в OpenChatMix, увімкніть це в Налаштування → Звук.",
    L"Відкрити у вікні",
    L"Згорнути в панель",
    L"Згорнути",
    L"Розгорнути",
    L"Відновити",
    L"Закрити",
    L"Відкрити панель",
    L"Відкривати з трею",
    L"Останнє",
    L"Панель",
    L"Вікно",
    L"Клік по значку в треї відкриває обране. Інше є в меню трею і кнопкою вгорі.",
    L"Баланс в OpenChatMix",
    L"OpenChatMix не може прочитати коліщатко ChatMix цієї гарнітури. Коли це ввімкнено, баланс гри й чату задають повзунок і гарячі клавіші, як для інших навушників; залиште коліщатко посередині.",
    L"Підтримати на Ko-fi",
    L"Смуги",
    L"Основне",
    L"Довідка",
    L"Стиль",
    L"Дії",
    L"Спливаючі вікна",
    L"Прослуховування",
    L"Обробка",
    L"Доповнення",
    L"Обрати, що тут показувати",
    L"Для цієї колонки нічого не обрано.",
    L"Показувати в треї",
    L"Без значка OpenChatMix працює далі, разом із гарячими клавішами та спливаючими вікнами: щоб відкрити його, запустіть його ще раз.",
    L"Швидкі дії",
    L"Картки",
    L"Увімк.",
    L"Швидкі дії на Мікшері",
    L"У широкому вікні: перемикачі з налаштувань, мікрофон і пристрої поруч із ChatMix і групами.",
    L"Тайм-аут екрана",
    L"Після тайм-ауту",
    L"Затемнити",
};

constexpr std::array<const wchar_t*, kCount> kTurkish = {
    L"Kulaklık yok",
    L"Kulaklık yok · yalnızca kısayol tuşları",
    L"Çark: ChatMix",
    L"Çark: ses düzeyi",
    L"SteelSeries GG çalışıyor — kapatın",
    L"Oyun",
    L"Sohbet",
    L"Medya",
    L"Ekle",
    L"Uygulamalar ses çalar çalmaz burada görünür. Diğerleri elle eklenebilir.",
    L"çalışmıyor",
    L"Uygulama ekle",
    L"Uygulama ara",
    L"Şuraya ekle",
    L".exe seç",
    L"Bir uygulama seçin",
    L"Uygulamalar",
    L"Çalışan uygulama yok",
    L"Hiçbir şey bulunamadı",
    L"Ayarlar",
    L"Kısayol tuşları",
    L"Daha çok oyun",
    L"Daha çok sohbet",
    L"Dengeli",
    L"dengeli",
    L"Atanmadı",
    L"Tuşlara basın",
    L"Değiştirmek için bir kısayola tıklayın. Klavyedeki ses düğmesi gibi tek bir tuş da olur; o zaman diğer uygulamalara artık ulaşmaz.",
    L"İptal için Esc · temizlemek için Backspace",
    L"Kırmızı kısayollar başka bir uygulama tarafından kullanılıyor",
    L"Kısayol tuşlarını Ayarlar'dan belirleyin",
    L"Genel",
    L"Dil",
    L"Windows ile başlat",
    L"Kısayol tuşları için",
    L"OpenChatMix'ten çık",
    L"Her kulaklık ve hoparlörle çalışır: denge varsayılan çıkışa uygulanır ve kısayol tuşları ya da fare tekerleğiyle kontrol edilir. ChatMix çarkı ve kulaklığın kendi ayarları Arctis Nova Pro Wired ve Wireless, Nova 7, 7X, 7 Gen 2, Nova Elite, Arctis 7+, Nova 5X ve Arctis 7'de çalışır.",
    L"Aç",
    L"Ayarlar",
    L"Kulaklığı yeniden bağla",
    L"Çık",
    L"Kulaklık",
    L"Ekolayzer",
    L"Özel",
    L"Sıfırla",
    L"Bu ön ayar kulaklıkta saklanır. Eğriyi düzenlemek için Özel'i seçin.",
    L"Mikrofon",
    L"Mikrofon ses düzeyi",
    L"Yan ton",
    L"Sessiz LED parlaklığı",
    L"Ses",
    L"Kazanç",
    L"Ses sınırlayıcı",
    L"Ekran",
    L"Parlaklık",
    L"Ekranı şu süreden sonra karart",
    L"Güç",
    L"Otomatik kapanma",
    L"Kablosuz",
    L"2,4 GHz modu",
    L"Bluetooth",
    L"Kulaklıkla birlikte aç",
    L"Aramalarda oyun sesini kıs",
    L"Kapalı",
    L"Düşük",
    L"Orta",
    L"Yüksek",
    L"Asla",
    L"Sessiz",
    L"Hız",
    L"Menzil",
    L"dk",
    L"ms",
    L"Pil",
    L"şarj oluyor",
    L"Kulaklık kapalı",
    L"SteelSeries GG çalışırken uyar",
    L"SteelSeries GG çalışıyor",
    L"GG çalışırken kulaklığınızı devralır. OpenChatMix'i kullanmak için GG'den çıkın.",
    L"Ses yönlendirme",
    L"Sanal cihaz modu",
    L"Uygulamaların ses düzeyini değiştirmek yerine Oyun ve Sohbet'i iki sanal ses cihazından karıştırır.",
    L"Oyun cihazı",
    L"Sohbet cihazı",
    L"Çıkış",
    L"Seçilmedi",
    L"Kulaklık (otomatik)",
    L"Çalışıyor",
    L"Oyun ve Sohbet için birer cihaz ve bir çıkış seçin",
    L"Her kanalın kendi cihazı olmalı ve hiçbir kanal başka bir kanalın cihazına çalmamalı",
    L"Seçilen bir cihaz kullanılamıyor",
    L"Gizle",
    L"Kayıttan yürütme cihazı bulunamadı",
    L"Kaydet",
    L"İçe aktar",
    L"Klasör",
    L"Ön ayarlarım",
    L"Ekolayzer ön ayarları",
    L"Ekolayzer ön ayarını kaydet",
    L"Ekolayzer ön ayarını içe aktar",
    L"Ön ayarım",
    L"Ekran koruyucu",
    L"Animasyon",
    L"Yıldızlar",
    L"Saat",
    L"Hayat Oyunu",
    L"Ekran kapalı",
    L"Resim veya GIF",
    L"Başlama süresi",
    L"sn",
    L"Dosya",
    L"Seç",
    L"Bir resim veya GIF seçin",
    L"Resimler",
    L"Ses çalmazken GameDAC ekranında oynar, böylece OLED yanmaz. Ses ya da GameDAC düğmesi her zamanki ekranı geri getirir.",
    L"Şu an ekranda",
    L"Cihazları modla birlikte değiştir",
    L"Mod çalışırken Oyun ve Sohbet cihazlarını açar ve Windows varsayılanları yapar; mod durunca veya OpenChatMix kapanınca yeniden kapatır.",
    L"Aşağıdan herhangi iki sanal ses kablosu seçin; yaygın olanlar otomatik seçilir.",
    L"Windows cihazları değiştirmedi",
    L"Mikser",
    L"Gruplar",
    L"Henüz uygulama yok",
    L"Buradaki uygulamalar Oyun tarafını izler. Hiçbir grupta olmayan uygulamalar da buraya gelir; kaldırılanlar siz yeniden ekleyene kadar ChatMix dışında kalır.",
    L"Buradaki uygulamalar dengenin Sohbet tarafını izler.",
    L"Buradaki uygulamalar ChatMix'ten etkilenmez; ses düzeylerini mikserdeki Medya kaydırıcısı belirler.",
    L"Çaldığı yer",
    L"Ekolayzer, Oyun ve Sohbet'in OpenChatMix'ten geçtiği sanal cihaz modunda ve işlenen mikrofonda çalışır.",
    L"Ses ayarları",
    L"Ön ayarlar",
    L"Bant",
    L"Tepe",
    L"Alçak raf",
    L"Yüksek raf",
    L"Alçak geçiren",
    L"Yüksek geçiren",
    L"Çentik",
    L"Frekans",
    L"Kazanç",
    L"Ön yükseltici",
    L"Tür",
    L"OpenChatMix",
    L"SteelSeries GG'den",
    L"Görünüm",
    L"Tema, renk, arka plan",
    L"Ses",
    L"Gruplar, sanal cihazlar, ses kısma",
    L"Bildirimler",
    L"Açılır pencereler, pil, SteelSeries GG",
    L"Uygulama profilleri",
    L"Bir uygulama çalışırken geçerli olan denge ve ekolayzerler",
    L"Tema",
    L"Otomatik",
    L"Açık",
    L"Koyu",
    L"Kontrast",
    L"Standart",
    L"Orta",
    L"Yüksek",
    L"Renk",
    L"Windows vurgu rengi",
    L"Özel renk",
    L"Ton",
    L"Doygunluk",
    L"Bir HEX kodu yazın, ör. #3B82F6",
    L"Oyun rengi",
    L"Sohbet rengi",
    L"Oyun rengiyle eşleşir",
    L"Renkler yumuşak kalır ve Sohbet her zaman Oyun'un yanında kendine ait bir tona sahip olur, böylece iki taraf kolayca ayırt edilir.",
    L"Arka plan",
    L"Akrilik",
    L"Mika",
    L"Düz",
    L"Animasyonları azalt",
    L"Tepsi simgesi",
    L"Renkli",
    L"Tek renk",
    L"Medya grubu",
    L"Medya'daki uygulamalar ChatMix'ten etkilenmez ve kendi ses düzeyleri vardır. Sanal cihaz modunda Medya'nın kendine ait bir sanal cihaza ihtiyacı vardır.",
    L"Uygulamaları kendi cihazlarına gönder",
    L"Sohbet uygulamaları Sohbet cihazında, diğerlerinin tümü Oyun cihazında çalar. Bazı uygulamalar ancak yeniden başlatıldıktan sonra geçer.",
    L"Sohbet sırasında oyunu kıs",
    L"Sohbette ses varken Oyun tarafı kısılır.",
    L"Kısma miktarı",
    L"Kulaklık çarkı için",
    L"Kulaklıktaki ChatMix çarkı döndüğünde dengeyi gösterir.",
    L"Düşük pil uyarısı",
    L"Uyarı düzeyi",
    L"Pil zayıf",
    L"yakında şarj edin",
    L"Sohbeti sustur",
    L"Sohbet susturuldu",
    L"Sohbetin sesi açıldı",
    L"Oyun ekle",
    L"Bir uygulama veya oyun ekleyin: dengesi ve ekolayzerleri o çalışırken uygulanır, kapandığında geri alınır.",
    L"Denge",
    L"Oyun ekolayzeri",
    L"Kulaklık ekolayzeri",
    L"Değişmez",
    L"Profili kaldır",
    L"Ekolayzer",
    L"Efektler",
    L"Bas güçlendirme",
    L"Tiz güçlendirme",
    L"Ses netliği",
    L"Akıllı ses düzeyi",
    L"Yüksek ve alçak anları dengeler.",
    L"Kapalı",
    L"Sessiz",
    L"Dengeli",
    L"Yüksek",
    L"Ekolayzer sekmesini ekler: sanal cihaz modunda Oyun, Sohbet ve Medya, mikrofon ise her zaman ekolayzerle ayarlanabilir.",
    L"Ön ayarları yönet…",
    L"Oyun ön ayarları",
    L"Özel eğri olarak uygulanır. Kaydedilmemiş bir özel eğri önce Ön ayarlarım'a saklanır.",
    L"Özel eğri yedeği",
    L"Güncellemeler",
    L"Güncellemeleri denetle",
    L"Günde bir kez, projenin GitHub sürümlerinden. Başka hiçbir şey gönderilmez.",
    L"Şimdi denetle",
    L"Denetleniyor…",
    L"Güncel",
    L"Yeni sürüm",
    L"Yükle",
    L"İndiriliyor…",
    L"Güncellenemedi",
    L"Denetlenemedi",
    L"Sayfayı aç",
    L"Yeni bir sürüm Ayarlar'dan yüklenmeye hazır.",
    L"Sürüm",
    L"Dengedeyken simge",
    L"kısayol tuşları",
    L"Sonraki çıkış cihazı",
    L"Çıkış cihazı",
    L"Başka çıkış cihazı yok",
    L"Fare tekerleği",
    L"Tuşları basılı tutup tekerleği çevirin: yukarı daha çok sohbet, aşağı daha çok oyun. Eşit denge için tekerleğe tıklayın. Yalnızca bu kombinasyon alınır, bu yüzden Ctrl veya Ctrl + Alt ve tekerlekle yakınlaştırma çalışmaya devam eder.",
    L"Mik",
    L"Gürültü engelleme, kompresör, ekolayzer, eklentiler",
    L"Mikrofonu işle",
    L"İşlenen mikrofon bir sanal kabloya çalar. Discord, OBS veya oyunda mikrofon olarak kablonun diğer ucunu, ör. CABLE Output'u seçin.",
    L"Mikrofon",
    L"Sanal kablo",
    L"Windows varsayılanı",
    L"Otomatik (CABLE Input)",
    L"Mikrofon için sanal kablo yok. VB-Audio Virtual Cable'ı yükleyin veya bir kablo seçin.",
    L"Düzeyleri sabit tut",
    L"Windows ve arama uygulamaları mikrofon düzeylerini kendiliğinden düşürür. Bu, kablonun iki ucunu %100'de, mikrofonu da %100'de ya da ses kısayollarının ayarladığı düzeyde tutar.",
    L"Gürültü engelleme",
    L"Standart",
    L"Güçlü",
    L"Standart; fan, klavye ve oda gürültüsünü giderir. Güçlü ise siz konuşmazken mikrofonu da susturur.",
    L"Kompresör",
    L"Hafif",
    L"Orta",
    L"Güçlü",
    L"Sessiz konuşmayı yükseltir, yüksek konuşmayı alçaltır.",
    L"Ekolayzer",
    L"Eklentiler",
    L"VST 2 ve VST 3 efektleri yerleşik adımlardan sonra, yukarıdan aşağıya çalışır; penceresini açmak için bir eklentiye tıklayın. Yapay zekâ gürültü engellemesi için GitHub'daki OpenChatMix sürümlerinden DeepFilterNet-OpenChatMix.dll'i veya NVIDIA RTX kartla NVIDIA'nın Audio Effects dağıtılabilir paketindeki NVAudioEffects.dll'i ekleyin.",
    L"Eklenti ekle",
    L"Bir eklenti seçin",
    L"Eklentiler",
    L"yüklenemedi",
    L"Çıkış cihazları",
    L"Çıkışlar ve mikrofonlar: öncelik, geçiş",
    L"Bir cihazın bağlantısı kopunca geç",
    L"Ses, aşağıda hâlâ bağlı olan en üstteki cihaza gider.",
    L"Yeniden bağlanan cihaza dön",
    L"Listenin en üstündeki cihaz yeniden bağlandığında ses ona geri döner.",
    L"Öncelik",
    L"Bağlı olmayan ve devre dışı cihazlar burada gösterilmez. Birini yönetmek için önce Windows ses ayarlarından açın (Sistem → Ses → Tüm ses cihazları). Sanal kablolar listelenmez. Hemen kullanmak için bir cihaza tıklayın; Sonraki çıkış cihazı kısayolu bu sırayı izler.",
    L"gecikme",
    L"Dil, Windows ile başlatma, yedekleme, günlük, çıkış",
    L"İşlem sırası",
    L"Mikrofonun adımlardan geçiş sırasını değiştirmek için adımları sürükleyin.",
    L"Mikrofonu dinle",
    L"Ayarları ve eklentileri denemek için işlenen mikrofonu kulaklığınızda çalar. Başkaları onu yine yalnızca kablo üzerinden duyar.",
    L"Yalnızca bağlı cihazlar gösterilir; sanal kablolar gizlenir. Devre dışı bir cihazı kullanmak için Windows ses ayarlarından açın.",
    L"Yalnızca bağlı cihazlar gösterilir. Devre dışı bir cihazı kullanmak için Windows ses ayarlarından açın.",
    L"Renkler",
    L"Değişiklikler hareket etmek yerine anında olur; kaydırma kısa bir süzülmeyi korur.",
    L"Düzey",
    L"Yaklaşık −12 dB'de tepe yapan konuşma doğru duyulur; tepeleri 0 dB'nin altında tutun, yoksa ses bozulur.",
    L"kopya",
    L"Asla geçme",
    L"Bağlantı kopunca geçiş ve Sonraki çıkış cihazı kısayolu bu cihazları atlar. Yine de birine tıklayarak kullanabilirsiniz.",
    L"Bağlı tüm cihazlar Asla geçme listesinde.",
    L"Eşit dengede simge kulaklığın şarjını, şarj olurken de bir şimşek gösterir. Pil bildirmeyen kulaklıklarda çubuklar kalır.",
    L"OpenChatMix'e hoş geldiniz",
    L"Oyun ve sohbeti tek bir kontrolle, her kulaklık veya hoparlörde dengeleyin.",
    L"Ctrl + Alt + ← / → dengeyi kaydırır, Ctrl + Alt + ↓ eşitler. Bunları Ayarlar → Kısayol tuşları'ndan değiştirin.",
    L"ChatMix çarkı olan bir SteelSeries kulaklıkta çark da çalışır.",
    L"Bu paneli açmak için tepsideki simgeye tıklayın; simge dengeyi gösterir.",
    L"Gruplardaki uygulamalar",
    L"ChatMix bir tarafın sesini kısar: Oyun veya Sohbet.",
    L"Uygulamalar, başka bir gruba koymadığınız sürece Oyun'u izler.",
    L"Discord ve Xbox parti sohbeti Sohbet'te başlar.",
    L"Uygulama eklemek için Mikser sayfasında bir grubu açın; çöp kutusu simgesi onu yeniden çıkarır.",
    L"İhtiyaç duyduğunuzda ekstralar",
    L"OpenChatMix hafif kalır: ekstralar siz açana kadar kapalıdır ve ancak o zaman bellek kullanır.",
    L"Medya grubu ve ekolayzer kapalıdır. Bunları Ayarlar → Ses'ten açın.",
    L"Sanal cihaz modu, yayınlar ve kayıtlar için Oyun ve Sohbet'e kendi cihazlarını verir.",
    L"Mikrofon zinciri gürültü engelleme, ekolayzer ve VST eklentileri ekler.",
    L"Kendinize göre ayarlayın",
    L"Göz atmaya değer birkaç yer.",
    L"Ayarlar → Görünüm: tema, renkler ve tepsi simgesinin eşit dengede ne gösterdiği, örneğin pil.",
    L"SteelSeries kulaklık, ekolayzerden mikrofona kadar kendi ayarlarını içeren bir Kulaklık sekmesi alır.",
    L"OpenChatMix Windows ile başlar. Bunu değiştirmek veya bu turu yeniden açmak için Ayarlar → Genel'e gidin.",
    L"Atla",
    L"Geri",
    L"İleri",
    L"Başlayın",
    L"Turu göster",
    L"OpenChatMix'in neler yapabildiğine kısa bir bakış",
    L"Geri",
    L"Paneli açık tut",
    L"Panelin yeniden gizlenmesine izin ver",
    L"Önceki bant",
    L"Sonraki bant",
    L"Eklentiyi kaldır",
    L"Gruptan çıkar; uygulama yeniden Oyun'u izler",
    L"Bu cihaza asla kendiliğinden geçme",
    L"Bu cihaza yeniden geç",
    L"Yeniden adlandır",
    L"Kopyasını oluştur",
    L"Sil (Geri Dönüşüm Kutusu'na)",
    L"Çubuklar",
    L"Kare",
    L"Halka",
    L"Eşittir işareti",
    L"Kulaklık pili",
    L"Çıkışla aynı",
    L"Yok · Medya, Oyun ile birlikte çalar",
    L"Sanal cihaz",
    L"Çaldığı yer",
    L"Medya cihazı",
    L"Sohbet, Medya veya Aux'ta olmayan uygulamalar bu cihaza çalar. Mod çalışırken bu cihaz varsayılan çıkıştır, bu yüzden görev çubuğu kaydırıcısı ve ses tuşları onu ve onunla birlikte çalan kanalları kontrol eder.",
    L"Sohbet grubundaki uygulamalar bu cihaza çalar. Mod çalışırken bu cihaz varsayılan iletişim cihazıdır, bu yüzden aramalar da buraya gelir. ChatMix onu Oyun ile dengeler.",
    L"Medya kendine ait bir sanal kablo alır, örneğin üçüncü bir VB-Audio veya Virtual Audio Cable; hangisi olacağı size kalmış. ChatMix onu hiç değiştirmez, kendi Windows ses düzeyi değiştirir. Mikrofonunuzun çaldığı kabloyu seçmeyin. Kablo olmadan Medya, Oyun ile birlikte çalar.",
    L"Hat çıkışı",
    L"Hat çıkışında çalan",
    L"Hoparlörler",
    L"Yayın",
    L"Yayın: ana ses",
    L"Yayın: aux girişi",
    L"Yayın: mikrofon",
    L"Ekran koruyucu aç/kapat",
    L"Ekran koruyucu yok",
    L"Kulaklık sekmesinden birini seçin",
    L"Oyunu sustur",
    L"Oyun susturuldu",
    L"Oyunun sesi açıldı",
    L"Yalnızca sanal ses kabloları listelenir: kanal bir kablodan çalar, asla kulaklıktan veya hoparlörden değil. Devre dışı bir kabloyu kullanmak için Windows ses ayarlarından açın.",
    L"Sohbet ekolayzeri",
    L"Medya ekolayzeri",
    L"Kulaklıkta dene",
    L"Birkaç saniye gösterir",
    L"Dene",
    L"Medyayı sustur",
    L"Medya susturuldu",
    L"Medyanın sesi açıldı",
    L"Şu SteelSeries GG uygulamaları ekranda bir şey gösterirken geri çekilir: ",
    L"Bluetooth simgesi",
    L"Baz istasyonunun Bluetooth'u açıkken ekran koruyucuda görünür: bir cihaz bağlıyken sabit, bir cihaz beklerken yavaş, eşleşirken hızlı yanıp söner.",
    L"Sol üst",
    L"Sağ üst",
    L"Sol alt",
    L"Sağ alt",
    L"Üçüncü taraf eklentiler",
    L"GG olmadan GameDAC ekranında GameSense programları",
    L"SteelSeries GameSense için yapılmış programlar, SteelSeries GG kapalıyken OpenChatMix aracılığıyla GameDAC ekranında mesajlar ve daha fazlasını gösterebilir. OpenChatMix böyle bir program içermez: zaten sahip olduğunuz birini dosyasını seçerek eklersiniz, OpenChatMix onu başlatır ve gönderdiklerini gösterir.",
    L"SteelSeries GG çalışıyor, bu yüzden bu programları kendisi gösterir. Eklentiler, GG tepsi simgesinden kapatıldığında başlar.",
    L"Eklentiler, Arctis Nova Pro gibi ekranı olan bir kulaklık gerektirir.",
    L"Dosya bulunamadı",
    L"Çalışıyor",
    L"GG kapanana kadar bekler",
    L"Ekranı olan bir kulaklık gerekir",
    L"Çalışmıyor",
    L"OpenChatMix ile başlat",
    L"SteelSeries GG kapalıyken çalışır, GG başlayınca durur.",
    L"Programın SteelSeries ekranları için tanımladığı ekranları gösterir.",
    L"Eklentiyi kaldır",
    L"Bir GameSense programı seçin",
    L"Mikrofon kapalı",
    L"Katıldınız",
    L"Ayrıldınız",
    L"Kanala katılıyor",
    L"Kanaldan ayrılıyor",
    L"Olaylar",
    L"Her Discord olayının GameDAC ekranında ne gösterdiği, SteelSeries GG'deki gibi.",
    L"Mesaj",
    L"Biri konuşuyor",
    L"Siz konuşuyorsunuz",
    L"Mikrofonunuz kapalı",
    L"Biri kanalınıza katılıyor",
    L"Biri kanalınızdan ayrılıyor",
    L"Bir kanala katılıyorsunuz",
    L"Kanaldan ayrılıyorsunuz",
    L"Ekranda göster",
    L"Tekrar",
    L"Bir kez",
    L"Birkaç kez",
    L"Sürdüğü sürece",
    L"Aşağıdaki ekranlar sırayla oynar, ardından her zamanki ekran geri gelir.",
    L"Aşağıdaki ekranlar olay sürdüğü sürece sırayla oynar.",
    L"Kez",
    L"Ekranlar",
    L"Her biri kendi süresince art arda gösterilir. Taşımak için birini sürükleyin.",
    L"Ekran",
    L"Ekran ekle",
    L"Kulaklıkta göster",
    L"Eklentiler çalışırken örnek adlar ve metinle gösterir.",
    L"Varsayılana sıfırla",
    L"Gösterilen",
    L"Metin",
    L"Resim",
    L"Süre",
    L"Simge",
    L"Sözcükler",
    L"Başlık simgenin yanında kalın, metin altında yer alır. Bir alan ekleyin, olay onu doldurur.",
    L"Başlık",
    L"Metin",
    L"Başlık",
    L"Mesaj",
    L"Kullanıcı",
    L"Kanal",
    L"Resim dosyası",
    L"Tüm ekranı kaplayan siyah beyaz bir resim veya GIF.",
    L"Ekranı kaldır",
    L"Alex (#genel)",
    L"Bir mesaj GameDAC'ta böyle görünür.",
    L"Alex",
    L"Genel",
    L"Görselleştirici",
    L"Bir şey çalarken göster",
    L"Sesi izleyen çubuklar bir ekolayzer gibi tüm GameDAC ekranını doldurur. Düğmeyi çevirmek her zamanki ekranı bir an gösterir; Discord mesajları gibi eklenti ekranları üstte görünür.",
    L"Ne zaman gösterilir",
    L"Müzik ve video",
    L"Herhangi bir ses",
    L"Bir uygulama Windows'a çaldığını bildirdiği sürece, Windows medya denetimlerinin gösterdiği gibi: oynatıcılar, tarayıcıdaki YouTube ve benzerleri. Çubuklar yalnızca o uygulamayı gösterir, Discord'u ve oyunu değil.",
    L"Kulaklık ne zaman ses çalsa, oyunlar ve aramalar da dahil.",
    L"2,4 GHz",
    L"3,5 mm",
    L"Pil rengi",
    L"Tema",
    L"Şarj",
    L"Pil, temanın vurgu rengini alır.",
    L"Doluyken yeşilden boşken kırmızıya.",
    L"Yedekleme",
    L"Dışa aktar",
    L"İçe aktar",
    L"Ayarlar, ön ayarlar ve eklentiler tek bir ZIP dosyasında. İçe aktarma OpenChatMix'i yeniden başlatır ve geçerli olanları Backups klasöründe saklar.",
    L"Ayarları dışa aktar",
    L"Ayarları içe aktar",
    L"OpenChatMix ayarları",
    L"Kaydedildi:",
    L"Dosya kaydedilemedi.",
    L"Bu dosya OpenChatMix ayarı içermiyor.",
    L"Sonraki mikrofon",
    L"Başka mikrofon yok",
    L"Mikrofon işleme kapalı",
    L"Bu kulaklıkta deneysel: ses değişmezse lütfen GitHub'da bildirin.",
    L"Azami gürültü azaltma",
    L"Düşük değerler odanın sesinden biraz bırakır, bu daha doğal duyulur; Sınırsız, giderebildiği tüm gürültüyü giderir. DeepFilterNet yaklaşık 20 ms ekler.",
    L"Sınırsız",
    L"Son filtre",
    L"Sözcükler arasında kalan gürültüyü biraz daha giderir; ses biraz incelebilir.",
    L"Windows varsayılanı",
    L"Her grup sanal kablo olmadan kendi cihazında çalabilir, örneğin Oyun ve Sohbet kulaklıkta, Medya hoparlörlerde. Windows grubun uygulamalarını oraya gönderir ve ChatMix yine Oyun ile Sohbet'i dengeler.",
    L"VST 2 ve VST 3 efektleri bu kanalda ses düzeyinden önce, yukarıdan aşağıya çalışır; penceresini açmak için bir eklentiye tıklayın.",
    L"Başkalarının seslerindeki gürültüyü gidermek için GitHub'daki OpenChatMix sürümlerinden DeepFilterNet-OpenChatMix.dll'i ekleyin.",
    L"Eklentilerin gecikmesi",
    L"Düşük değerler odanın sesinden biraz bırakır, bu daha doğal duyulur; Sınırsız, giderebildiği tüm gürültüyü giderir. Bir kanalda DeepFilterNet iki tarafın karışımını süzer ve yaklaşık 30 ms ekler.",
    L"Yan ton, uzatma mikrofonu",
    L"Yan ton, dahili mikrofon",
    L"Gürültü kontrolü",
    L"Gürültü engelleme düzeyi",
    L"Şeffaflık düzeyi",
    L"Ana ekran",
    L"Şeffaflık",
    L"ANC",
    L"Ayrıntılı",
    L"Basit",
    L"Bu kulaklığın ayarları deneyseldir: protokolünün bir açıklamasına dayanır ve henüz kulaklıkta doğrulanmamıştır. Biri çalışmazsa lütfen GitHub'da bildirin.",
    L"Mod",
    L"Tanılama",
    L"Günlük yaz",
    L"OpenChatMix.log, GitHub'daki hata bildirimleri için kulaklığın bildirdiklerini ve hataları kaydeder. Cihaz ve uygulama adları içerebilir; işiniz bitince kapatın.",
    L"Günlük klasörünü aç",
    L"Ses modundaki düğme için",
    L"GameDAC veya baz istasyonundaki düğme döndüğünde kulaklığın ses düzeyini gösterir.",
    L"Kulaklık ses düzeyi",
    L"yedek",
    L"Efekt",
    L"Gürültü",
    L"Oda yankısı",
    L"İkisi de",
    L"Güç",
    L"Düşük değerler özgün sesten daha fazlasını bırakır.",
    L"Model ekran kartına yükleniyor…",
    L"NVIDIA ekran kartında çalışıyor.",
    L"Model yüklenemedi, bu yüzden ses değişmeden geçiyor. Bu ekran kartı için NVIDIA'nın Audio Effects dağıtılabilir paketini yükleyin; günlük açıkken nedeni yazılır.",
    L"Açılır pencereleri göster",
    L"Denge, ses düzeyi ve kısa bildirimler ekranın bir köşesinde.",
    L"Ekranın köşesi",
    L"ChatMix modundaki düğme için",
    L"GameDAC veya baz istasyonundaki düğme döndüğünde dengeyi gösterir.",
    L"Açılır pencereler kapalıyken de görünür.",
    L"Bu oyun için",
    L"Aramak için yazın…",
    L"Hiçbir şey bulunamadı",
    L"Kaydediliyor:",
    L"Tamam",
    L"Gürültü engelleme açık",
    L"Şeffaflık açık",
    L"Gürültü kontrolü kapalı",
    L"Gürültü kontrolü için",
    L"Kulaklığın düğmesiyle değiştiğinde modu gösterir.",
    L"Baz istasyonu ekranında gürültü kontrolü",
    L"SteelSeries GG kapalıyken, kulaklığın düğmesiyle değiştiğinde yeni modu orada kısa bir süre gösterir.",
    L"Bluetooth üzerinden gelen ses için, örneğin bir telefondan.",
    L"Kulaklık mikrofonundaki sesiniz, kulaklığın kendisinde ayarlanır: sanal kablo yok, ek gecikme yok.",
    L"ChatMix dışında bırak: uygulama kendi ses düzeyini korur",
    L"ChatMix dışında",
    L"Aux",
    L"Buradaki uygulamalar ChatMix'ten etkilenmez; ses düzeylerini mikserdeki Aux kaydırıcısı belirler.",
    L"Aux grubu",
    L"SteelSeries Sonar'daki Aux gibi, Medya benzeri ikinci bir grup: uygulamaları ChatMix'ten etkilenmez ve kendi ses düzeyleri vardır. Sanal cihaz modunda Aux'un kendine ait bir sanal cihaza ihtiyacı vardır.",
    L"Yok · Aux, Oyun ile birlikte çalar",
    L"Aux cihazı",
    L"Aux, Medya'nınkinden ayrı, kendine ait bir sanal kablo alır; hangisi olacağı size kalmış. ChatMix onu hiç değiştirmez, kendi Windows ses düzeyi değiştirir. Mikrofonunuzun çaldığı kabloyu seçmeyin. Kablo olmadan Aux, Oyun ile birlikte çalar.",
    L"Aux ekolayzeri",
    L"Aux'u sustur",
    L"Aux susturuldu",
    L"Aux'un sesi açıldı",
    L"Ayarları uygulamanın yanında tut",
    L"Taşınabilir mod: ayarlar, ön ayarlar ve eklenti durumları %APPDATA% yerine OpenChatMix.exe'nin klasöründe durur, böylece uygulamayla birlikte taşınır. Değiştirmek bunları taşır ve OpenChatMix'i yeniden başlatır.",
    L"Ayarlar taşınamadı. Uygulamanın klasörü Program Files gibi salt okunur olabilir; OpenChatMix.exe'yi yazılabilir bir klasöre taşıyın.",
    L"Kulaklığın kendi cihazı",
    L"Bu kulaklığın kendi Oyun ve Sohbet cihazları var, bu yüzden burada sanal cihaz isteğe bağlıdır. Sanal cihaz olmadan kanal doğrudan kulaklıkta çalar; ekolayzer ve eklentiler kullanılmaz.",
    L"Ekolayzer, sanal cihazı olan kanallarda ve işlenen mikrofonda çalışır.",
    L"Aydınlatma",
    L"Kulaklık ışıkları",
    L"Sol kulaklık",
    L"Sağ kulaklık",
    L"Mikrofon açık",
    L"Mikrofon kapalı",
    L"Kaydedildiği cihaz",
    L"Her kulaklık ve hoparlör kendi ekolayzerlerini ve eklentilerini saklar; ilk kez kullanılan bir cihaz bunlar olmadan başlar.",
    L"Her mikrofon kendi işlemesini saklar: gürültü engelleme, ekolayzer, kompresör ve eklentiler.",
    L"Cihazlar",
    L"Mikrofonlar",
    L"Bir mikrofonun bağlantısı kopunca geç",
    L"Aşağıda hâlâ bağlı olan en üstteki mikrofon devreye girer.",
    L"Yeniden bağlanan mikrofona dön",
    L"Listenin en üstündeki mikrofon yeniden bağlandığında yeniden devreye girer.",
    L"Bağlı olmayan ve devre dışı mikrofonlar burada gösterilmez; sanal kablolar listelenmez. Geçilen mikrofon, varsayılan bir sanal kablo değilse Windows'un varsayılan mikrofonu olur; mikrofon işlemede bir giriş seçildiyse o da olur. Hemen kullanmak için bir mikrofona tıklayın; Sonraki mikrofon kısayolu bu sırayı izler.",
    L"Bağlantı kopunca geçiş ve Sonraki mikrofon kısayolu bu mikrofonları atlar. Yine de birine tıklayarak kullanabilirsiniz.",
    L"Bağlı tüm mikrofonlar Asla geçme listesinde.",
    L"Mikrofon bulunamadı",
    L"Bilgisayarın uyumasına izin ver",
    L"Bir ses akışı açıkken Windows uyumaz; sanal cihaz modu ve mikrofon işleme kendi akışlarını açık tutar. Bu açıkken, hiçbir uygulama sanal cihazlara ses çalmadığında ve kabloyu kaydetmediğinde bir dakika sonra akışları kapatır, biri başlayınca yeniden açar; sesin ilk anı o zaman kesilebilir.",
    L"Duraklatıldı: hiçbir uygulama sanal cihazlara ses çalmıyor",
    L"Duraklatıldı: hiçbir uygulama kabloyu kaydetmiyor",
    L"Cihaz",
    L"Tüm cihazlar",
    L"Bu profilde kendi ayarları olmayan tüm kulaklık ve hoparlörler için.",
    L"Aşağıda bir şeyi değiştirene kadar tüm cihazların ayarlarını kullanır.",
    L"Bu cihazı kullanırken geçerlidir: oyun sırasında başka bir cihaza geçerseniz onun ön ayarları uygulanır.",
    L"Tüm cihazların ayarlarını kullan",
    L"Sessize alma ışığı",
    L"Sabit",
    L"Nefes alan",
    L"Deneysel, SteelSeries'in kendi tanımından ve henüz bir kulaklıkta denenmedi: düşük ses seviyesiyle başlayın. Yalnızca OpenChatMix çalışırken geçerlidir; uygulama kulaklık her bağlandığında veya açıldığında onu yeniden ayarlar.",
    L"Kulak içi algılama",
    L"Surround ses",
    L"kutu",
    L"Ekolayzır ön ayarı",
    L"Windows varsayılanıyla aynı",
    L"Çıkış nereye giderse orada çalar. Kanala kendi cihazlarını seçtiğiniz sırayla vermek için bunu kapatın.",
    L"Windows varsayılan cihazında çalar. Gruba kendi cihazlarını seçtiğiniz sırayla vermek için bunu kapatın.",
    L"Buradaki bağlı ve açık ilk cihazda çalar; o cihazın bağlantısı kesildiğinde veya kulaklığı kapandığında sıradakine geçer. Bir cihazı en üste almak için tıklayın ya da başka bir yere sürükleyin. Bağlı olmayan cihazlar gösterilmez.",
    L"Bağlı tüm cihazlar Asla çalma listesinde.",
    L"Asla çalma",
    L"Bu cihazlar atlanır. Listede başka cihaz kalmadığında kanal çıkışta çalar.",
    L"Bu cihazlar atlanır. Listede başka cihaz kalmadığında grup Windows varsayılan cihazında çalar.",
    L"Burada asla çalma",
    L"Burada yeniden çal",
    L"Kulaklık kapalıyken alıcının ışığı yanıp sönsün",
    L"Kendi ekranı olan bir eklenti çalışırken animasyon yerine o ekran gösterilir.",
    L"Yükleniyor…",
    L"Aranıyor…",
    L"Eklenti yanıt vermedi.",
    L"Ses çalarken de açık kalır",
    L"Ses, ekran koruyucuyu geciktirmez. Görselleştirici açıksa, bir şey çalarken yine önce o gösterilir.",
    L"Ses çalarken de GameDAC ekranında oynar, böylece OLED yanmaz. GameDAC düğmesi ya da OpenChatMix'teki bir değişiklik, gecikme yeniden dolana kadar her zamanki ekranı geri getirir.",
    L"Düğme, tek basış",
    L"ANC aç/kapat",
    L"Şeffaflık aç/kapat",
    L"Hiçbir şey",
    L"Deneysel ve yalnızca OpenChatMix çalışırken: kulaklığın düğmesine basmak ANC'yi açtığında mod hemen ardından değiştirilir, bu yüzden ANC yine de bir an açılır. ANC açıkken basmak onu yine kapatır: kulaklık bunu baz istasyonunun menüsüyle aynı şekilde bildirir. Çift basış ve menü eskisi gibi çalışır.",
    L"Oyun sesini artır",
    L"Oyun sesini azalt",
    L"Sohbet sesini artır",
    L"Sohbet sesini azalt",
    L"Medya sesini artır",
    L"Medya sesini azalt",
    L"Aux sesini artır",
    L"Aux sesini azalt",
    L"Ses düzeyi",
    L"Her basış ses düzeyini %5 değiştirir. Medya ve Aux, grupları açıkken görünür.",
    L"Mikrofon sesini artır",
    L"Mikrofon sesini azalt",
    L"Panel simgesi",
    L"Tepsi simgesiyle aynı",
    L"Denge eşitken panelin üstündeki simge, tepsi simgesiyle aynı işarete dönüşür. Başka birini seçmek için bunu kapatın.",
    L"Android",
    L"Android'deki gibi: şarj olurken yeşil, %20 ve altında kırmızı.",
    L"Yukarıda seçilen pil renginde; şarj olurken temanın daha yumuşak yeşili, %20 ve altında kırmızısı.",
    L"Bu kulaklıkta dengeyi ChatMix çarkı ayarlar. Sohbet uygulamaları Chat cihazında, diğerleri Game'de çalar. Dengeyi OpenChatMix'te ayarlamak için Ayarlar → Ses'ten açın.",
    L"Pencerede aç",
    L"Panele dön",
    L"Simge durumuna küçült",
    L"Ekranı kapla",
    L"Önceki boyutuna getir",
    L"Kapat",
    L"Paneli aç",
    L"Tepsiden açılış",
    L"Son kullanılan",
    L"Panel",
    L"Pencere",
    L"Tepsi simgesine tıklamak bunu açar. Diğeri tepsi menüsünde ve üstteki bir düğmededir.",
    L"Denge OpenChatMix'te",
    L"OpenChatMix bu kulaklığın ChatMix çarkını okuyamaz. Bu açıkken Oyun ve Sohbet dengesini diğer kulaklıklarda olduğu gibi kaydırıcı ve kısayollar ayarlar; çarkı ortada bırakın.",
    L"Ko-fi'da destekle",
    L"Bantlar",
    L"Temel",
    L"Yardım",
    L"Stil",
    L"Eylemler",
    L"Açılır pencereler",
    L"Dinleme",
    L"İşleme",
    L"Eklenti",
    L"Burada ne görüneceğini seç",
    L"Bu sütun için hiçbir şey seçilmedi.",
    L"Sistem tepsisinde göster",
    L"Simge olmadan OpenChatMix kısayollar ve açılır pencerelerle birlikte çalışmaya devam eder: açmak için yeniden başlatın.",
    L"Hızlı işlemler",
    L"Kartlar",
    L"Açık",
    L"Mikserde hızlı işlemler",
    L"Geniş pencerede: ayarlardaki anahtarlar, mikrofon ve cihazlar ChatMix ile grupların yanında.",
    L"Ekran zaman aşımı",
    L"Zaman aşımından sonra",
    L"Karart",
};

constexpr std::array<const wchar_t*, kCount> kGerman = {
    L"Kein Headset",
    L"Kein Headset · nur Hotkeys",
    L"Rad: ChatMix",
    L"Rad: Lautstärke",
    L"SteelSeries GG läuft — bitte beenden",
    L"Spiel",
    L"Chat",
    L"Medien",
    L"Hinzufügen",
    L"Apps erscheinen hier, sobald sie Ton wiedergeben. Andere lassen sich manuell hinzufügen.",
    L"läuft nicht",
    L"App hinzufügen",
    L"Apps suchen",
    L"Hinzufügen zu",
    L".exe auswählen",
    L"App auswählen",
    L"Anwendungen",
    L"Keine laufenden Apps",
    L"Nichts gefunden",
    L"Einstellungen",
    L"Hotkeys",
    L"Mehr Spiel",
    L"Mehr Chat",
    L"Ausgeglichen",
    L"ausgeglichen",
    L"Nicht zugewiesen",
    L"Tasten drücken",
    L"Zum Ändern auf einen Hotkey klicken. Auch eine einzelne Taste funktioniert, etwa der Lautstärke-Drehknopf einer Tastatur; sie erreicht dann keine anderen Apps mehr.",
    L"Esc zum Abbrechen · Backspace zum Löschen",
    L"Rote Hotkeys sind von einer anderen App belegt",
    L"Hotkeys in den Einstellungen",
    L"Allgemein",
    L"Sprache",
    L"Mit Windows starten",
    L"Für Hotkeys",
    L"OpenChatMix beenden",
    L"Funktioniert mit jedem Headset oder Lautsprecher: Die Balance gilt für das Standardausgabegerät und wird mit Hotkeys oder dem Mausrad gesteuert. Das ChatMix-Rad und die Headset-Einstellungen funktionieren mit Arctis Nova Pro Wired und Wireless, Nova 7, 7X, 7 Gen 2, Nova Elite, Arctis 7+, Nova 5X und Arctis 7.",
    L"Öffnen",
    L"Einstellungen",
    L"Headset neu verbinden",
    L"Beenden",
    L"Headset",
    L"Equalizer",
    L"Benutzerdefiniert",
    L"Zurücksetzen",
    L"Dieses Preset ist im Headset gespeichert. Zum Bearbeiten der Kurve „Benutzerdefiniert“ wählen.",
    L"Mikrofon",
    L"Mikrofonlautstärke",
    L"Mithörton",
    L"Helligkeit der Stumm-LED",
    L"Klang",
    L"Verstärkung",
    L"Lautstärkebegrenzer",
    L"Display",
    L"Helligkeit",
    L"Abdunkeln nach",
    L"Energie",
    L"Auto-Abschaltung",
    L"Drahtlos",
    L"2,4-GHz-Modus",
    L"Bluetooth",
    L"Mit dem Headset einschalten",
    L"Game-Audio bei Anrufen absenken",
    L"Aus",
    L"Niedrig",
    L"Mittel",
    L"Hoch",
    L"Nie",
    L"Stumm",
    L"Geschwindigkeit",
    L"Reichweite",
    L"min",
    L"ms",
    L"Akku",
    L"lädt",
    L"Headset ist aus",
    L"Warnen, wenn SteelSeries GG läuft",
    L"SteelSeries GG läuft",
    L"Solange GG läuft, übernimmt es dein Headset. Beende GG, um OpenChatMix zu nutzen.",
    L"Audio-Routing",
    L"Modus mit virtuellen Geräten",
    L"Spiel und Chat aus zwei virtuellen Audiogeräten mischen, statt die Lautstärke der Apps zu ändern.",
    L"Gerät für Spiel",
    L"Gerät für Chat",
    L"Ausgabe",
    L"Nicht ausgewählt",
    L"Headset (automatisch)",
    L"Läuft",
    L"Ein Gerät für Spiel und für Chat sowie eine Ausgabe wählen",
    L"Jeder Kanal braucht ein eigenes Gerät, und kein Kanal darf über das Gerät eines anderen wiedergeben",
    L"Ein ausgewähltes Gerät ist nicht verfügbar",
    L"Ausblenden",
    L"Keine Wiedergabegeräte gefunden",
    L"Speichern",
    L"Importieren",
    L"Ordner",
    L"Meine Presets",
    L"Equalizer-Presets",
    L"Equalizer-Preset speichern",
    L"Equalizer-Preset importieren",
    L"Mein Preset",
    L"Bildschirmschoner",
    L"Animation",
    L"Sterne",
    L"Uhr",
    L"Game of Life",
    L"Display aus",
    L"Bild oder GIF",
    L"Starten nach",
    L"s",
    L"Datei",
    L"Auswählen",
    L"Bild oder GIF auswählen",
    L"Bilder",
    L"Wird auf dem GameDAC-Display angezeigt, solange kein Ton läuft, damit das OLED nicht einbrennt. Ton oder der Drehknopf des GameDAC holen die gewohnte Anzeige zurück.",
    L"Gerade angezeigt",
    L"Geräte mit dem Modus schalten",
    L"Schaltet die Geräte für Spiel und Chat ein und macht sie zu Windows-Standardgeräten, solange der Modus läuft, und schaltet sie wieder aus, wenn er stoppt oder OpenChatMix beendet wird.",
    L"Unten zwei beliebige virtuelle Audiokabel wählen; gängige werden automatisch ausgewählt.",
    L"Windows hat die Geräte nicht umgeschaltet",
    L"Mixer",
    L"Gruppen",
    L"Noch keine Apps",
    L"Diese Apps folgen der Spiel-Seite. Apps ohne Gruppe landen ebenfalls hier; entfernte bleiben außerhalb von ChatMix, bis sie wieder hinzugefügt werden.",
    L"Diese Apps folgen der Chat-Seite der Balance.",
    L"Diese Apps ignorieren ChatMix; der Regler „Medien“ im Mixer bestimmt ihre Lautstärke.",
    L"Wiedergabe über",
    L"Der Equalizer funktioniert im Modus mit virtuellen Geräten, in dem Spiel und Chat durch OpenChatMix laufen, sowie für das verarbeitete Mikrofon.",
    L"Audioeinstellungen",
    L"Presets",
    L"Band",
    L"Peak",
    L"Low-Shelf",
    L"High-Shelf",
    L"Tiefpass",
    L"Hochpass",
    L"Notch",
    L"Frequenz",
    L"Verstärkung",
    L"Vorverstärkung",
    L"Typ",
    L"OpenChatMix",
    L"Aus SteelSeries GG",
    L"Darstellung",
    L"Design, Farbe, Hintergrund",
    L"Audio",
    L"Gruppen, virtuelle Geräte, Ducking",
    L"Benachrichtigungen",
    L"Einblendungen, Akku, SteelSeries GG",
    L"App-Profile",
    L"Balance und Equalizer, solange eine App läuft",
    L"Design",
    L"Auto",
    L"Hell",
    L"Dunkel",
    L"Kontrast",
    L"Standard",
    L"Mittel",
    L"Hoch",
    L"Farbe",
    L"Windows-Akzentfarbe",
    L"Eigene Farbe",
    L"Farbton",
    L"Sättigung",
    L"HEX-Code eingeben, z. B. #3B82F6",
    L"Spielfarbe",
    L"Chatfarbe",
    L"Passend zur Spielfarbe",
    L"Die Farben bleiben dezent, und Chat behält neben Spiel immer einen eigenen Farbton, sodass sich beide Seiten leicht unterscheiden lassen.",
    L"Hintergrund",
    L"Acryl",
    L"Mica",
    L"Einfarbig",
    L"Weniger Animationen",
    L"Infobereichssymbol",
    L"Farbig",
    L"Monochrom",
    L"Medien-Gruppe",
    L"Apps in „Medien“ ignorieren ChatMix und haben eine eigene Lautstärke. Im Modus mit virtuellen Geräten braucht „Medien“ ein eigenes virtuelles Gerät.",
    L"Apps an ihr Gerät leiten",
    L"Chat-Apps geben ihren Ton über das Gerät für Chat wieder, alle anderen über das Gerät für Spiel. Manche Apps wechseln erst nach einem Neustart.",
    L"Game-Audio beim Chatten absenken",
    L"Solange im Chat Ton läuft, wird die Spiel-Seite leiser.",
    L"Absenken um",
    L"Für das Rad am Headset",
    L"Zeigt die Balance an, wenn das ChatMix-Rad am Headset gedreht wird.",
    L"Warnung bei schwachem Akku",
    L"Warnen bei",
    L"Akku schwach",
    L"bitte bald aufladen",
    L"Chat stummschalten",
    L"Chat stummgeschaltet",
    L"Chat wieder hörbar",
    L"Spiel hinzufügen",
    L"Eine App oder ein Spiel hinzufügen: Balance und Equalizer gelten dann, solange das Programm läuft, und werden beim Schließen rückgängig gemacht.",
    L"Balance",
    L"Spiel-Equalizer",
    L"Headset-Equalizer",
    L"Unverändert",
    L"Profil entfernen",
    L"Equalizer",
    L"Effekte",
    L"Bass-Boost",
    L"Höhen-Boost",
    L"Stimmklarheit",
    L"Smarte Lautstärke",
    L"Gleicht laute und leise Momente aus.",
    L"Aus",
    L"Leise",
    L"Ausgeglichen",
    L"Laut",
    L"Fügt den Tab „Equalizer“ hinzu: Spiel, Chat und Medien lassen sich im Modus mit virtuellen Geräten klanglich anpassen, das Mikrofon immer.",
    L"Presets verwalten…",
    L"Spiel-Presets",
    L"Wird als benutzerdefinierte Kurve übernommen. Eine nicht gespeicherte benutzerdefinierte Kurve wird vorher unter „Meine Presets“ als Backup abgelegt.",
    L"Backup der benutzerdef. Kurve",
    L"Updates",
    L"Nach Updates suchen",
    L"Einmal täglich, über die GitHub-Releases des Projekts. Sonst wird nichts gesendet.",
    L"Jetzt prüfen",
    L"Wird geprüft…",
    L"Aktuell",
    L"Neue Version",
    L"Installieren",
    L"Wird heruntergeladen…",
    L"Update fehlgeschlagen",
    L"Prüfung fehlgeschlagen",
    L"Seite öffnen",
    L"Eine neue Version kann in den Einstellungen installiert werden.",
    L"Version",
    L"Symbol bei Mittelstellung",
    L"Hotkeys",
    L"Nächstes Ausgabegerät",
    L"Ausgabegerät",
    L"Kein anderes Ausgabegerät",
    L"Mausrad",
    L"Die Tasten gedrückt halten und das Mausrad drehen: nach oben für mehr Chat, nach unten für mehr Spiel. Ein Klick auf das Mausrad gleicht die Balance aus. Nur genau diese Kombination wird abgefangen, sodass Zoomen mit Ctrl oder Ctrl + Alt und dem Mausrad weiter funktioniert.",
    L"Mikro",
    L"Rauschunterdrückung, Kompressor, EQ, Plugins",
    L"Mikrofon verarbeiten",
    L"Das verarbeitete Mikrofon wird in ein virtuelles Kabel ausgegeben. Dessen anderes Ende, etwa CABLE Output, in Discord, OBS oder im Spiel als Mikrofon wählen.",
    L"Mikrofon",
    L"Virtuelles Kabel",
    L"Windows-Standard",
    L"Automatisch (CABLE Input)",
    L"Kein virtuelles Kabel für das Mikrofon. VB-Audio Virtual Cable installieren oder ein Kabel wählen.",
    L"Pegel halten",
    L"Windows und Anruf-Apps senken Mikrofonpegel von selbst. Diese Option hält beide Enden des Kabels auf 100% und das Mikrofon auf 100% oder auf dem Pegel, den seine Lautstärke-Hotkeys einstellen.",
    L"Rauschunterdrückung",
    L"Standard",
    L"Stark",
    L"„Standard“ entfernt Lüfter-, Tastatur- und Raumgeräusche; „Stark“ schaltet das Mikrofon zusätzlich stumm, solange du nicht sprichst.",
    L"Kompressor",
    L"Leicht",
    L"Mittel",
    L"Stark",
    L"Macht leise Sprache lauter und laute Sprache leiser.",
    L"Equalizer",
    L"Plugins",
    L"Effekte im Format VST 2 und VST 3 laufen nach den integrierten Schritten, von oben nach unten; ein Klick auf ein Plugin öffnet sein Fenster. Für KI-Rauschunterdrückung DeepFilterNet-OpenChatMix.dll aus den OpenChatMix-Releases auf GitHub hinzufügen oder, mit einer RTX-Grafikkarte von NVIDIA, NVAudioEffects.dll aus dem Audio Effects Redistributable von NVIDIA.",
    L"Plugin hinzufügen",
    L"Plugin auswählen",
    L"Plugins",
    L"Laden fehlgeschlagen",
    L"Ausgabegeräte",
    L"Ausgaben und Mikrofone: Priorität, Umschalten",
    L"Bei Trennung umschalten",
    L"Der Ton wechselt zum obersten Gerät der Liste unten, das noch verbunden ist.",
    L"Bei Wiederverbindung zurückkehren",
    L"Wenn das oberste Gerät der Liste wieder verbunden wird, kehrt der Ton zu ihm zurück.",
    L"Priorität",
    L"Getrennte und deaktivierte Geräte werden hier nicht angezeigt. Um eines davon zu verwalten, aktiviere es zuerst in den Windows-Soundeinstellungen (System → Sound → Alle Audiogeräte). Virtuelle Kabel werden ausgelassen. Ein Klick auf ein Gerät verwendet es sofort; der Hotkey „Nächstes Ausgabegerät“ folgt dieser Reihenfolge.",
    L"Latenz",
    L"Sprache, Autostart, Backup, Protokoll, Beenden",
    L"Verarbeitungsreihenfolge",
    L"Die Schritte ziehen, um die Reihenfolge zu ändern, in der das Mikrofon sie durchläuft.",
    L"Mikrofon mithören",
    L"Gibt das verarbeitete Mikrofon auf den Kopfhörern wieder, um Einstellungen und Plugins auszuprobieren. Andere hören es weiterhin nur über das Kabel.",
    L"Nur verbundene Geräte werden angezeigt; virtuelle Kabel sind ausgeblendet. Deaktivierte Geräte lassen sich in den Windows-Soundeinstellungen aktivieren.",
    L"Nur verbundene Geräte werden angezeigt. Deaktivierte Geräte lassen sich in den Windows-Soundeinstellungen aktivieren.",
    L"Farben",
    L"Änderungen erfolgen sofort statt animiert; das Scrollen gleitet weiterhin kurz.",
    L"Pegel",
    L"Sprache mit Pegelspitzen um −12 dB klingt richtig; Spitzen über 0 dB verzerren den Ton.",
    L"Kopie",
    L"Nie wechseln zu",
    L"Das Umschalten nach einer Trennung und der Hotkey „Nächstes Ausgabegerät“ überspringen diese Geräte. Per Klick lässt sich eines trotzdem verwenden.",
    L"Jedes verbundene Gerät steht unter „Nie wechseln zu“.",
    L"Bei ausgeglichener Balance zeigt das Symbol den Akkustand des Headsets, beim Laden mit einem Blitz. Headsets, die keinen Akku melden, behalten die Balken.",
    L"Willkommen bei OpenChatMix",
    L"Spiel und Chat mit einem Regler ausbalancieren, auf jedem Headset oder Lautsprecher.",
    L"Ctrl + Alt + ← / → verschieben die Balance, Ctrl + Alt + ↓ gleicht sie aus. Ändern lassen sie sich unter Einstellungen → Hotkeys.",
    L"Bei einem SteelSeries-Headset mit ChatMix-Rad funktioniert auch das Rad.",
    L"Ein Klick auf das Infobereichssymbol öffnet dieses Panel; das Symbol zeigt die Balance.",
    L"Apps in Gruppen",
    L"ChatMix regelt eine Seite herunter: Spiel oder Chat.",
    L"Apps gehören zu „Spiel“, solange sie in keiner anderen Gruppe sind.",
    L"Discord und der Xbox-Partychat sind von Anfang an in „Chat“.",
    L"Zum Hinzufügen einer App eine Gruppe auf der Seite „Mixer“ öffnen; das Papierkorbsymbol entfernt sie wieder.",
    L"Extras bei Bedarf",
    L"OpenChatMix bleibt schlank: Extras sind aus, bis du sie einschaltest, und belegen erst dann Speicher.",
    L"Die Gruppe „Medien“ und der Equalizer sind aus. Einschalten lassen sie sich unter Einstellungen → Audio.",
    L"Der Modus mit virtuellen Geräten gibt Spiel und Chat eigene Geräte, für Streams und Aufnahmen.",
    L"Die Mikrofonverarbeitung ergänzt Rauschunterdrückung, einen Equalizer und VST-Plugins.",
    L"Ganz nach Wunsch",
    L"Ein paar Stellen, die einen Blick wert sind.",
    L"Einstellungen → Darstellung: Design, Farben und was das Infobereichssymbol bei ausgeglichener Balance zeigt, etwa den Akku.",
    L"Ein SteelSeries-Headset erhält einen Tab „Headset“ mit eigenen Einstellungen, vom Equalizer bis zum Mikrofon.",
    L"OpenChatMix startet mit Windows. Das ändern oder diese Tour erneut öffnen kannst du unter Einstellungen → Allgemein.",
    L"Überspringen",
    L"Zurück",
    L"Weiter",
    L"Loslegen",
    L"Tour anzeigen",
    L"Ein kurzer Blick darauf, was OpenChatMix kann",
    L"Zurück",
    L"Panel geöffnet lassen",
    L"Panel wieder ausblenden lassen",
    L"Vorheriges Band",
    L"Nächstes Band",
    L"Plugin entfernen",
    L"Aus der Gruppe entfernen; die App gehört wieder zu „Spiel“",
    L"Nie von selbst zu diesem Gerät wechseln",
    L"Wieder zu diesem Gerät wechseln",
    L"Umbenennen",
    L"Kopie erstellen",
    L"Löschen (in den Papierkorb)",
    L"Balken",
    L"Quadrat",
    L"Ring",
    L"Gleichheitszeichen",
    L"Headset-Akku",
    L"Wie die Ausgabe",
    L"Keins · „Medien“ läuft mit „Spiel“",
    L"Virtuelles Gerät",
    L"Wiedergabe über",
    L"Mediengerät",
    L"Apps, die nicht in „Chat“, „Medien“ oder „Aux“ sind, geben ihren Ton über dieses Gerät aus. Solange der Modus läuft, ist es das Standardausgabegerät; der Regler in der Taskleiste und die Lautstärketasten steuern also dieses Gerät und die Kanäle, die mit ihm laufen.",
    L"Apps in der Gruppe „Chat“ geben ihren Ton über dieses Gerät aus. Solange der Modus läuft, ist es das Standardkommunikationsgerät, sodass auch Anrufe hier landen. ChatMix gleicht es gegen „Spiel“ aus.",
    L"„Medien“ erhält ein eigenes virtuelles Kabel, zum Beispiel ein drittes von VB-Audio oder Virtual Audio Cable; welches, entscheidest du. ChatMix ändert dessen Lautstärke nie; nur die Windows-Lautstärke des Geräts bestimmt sie. Wähle nicht das Kabel, in das dein Mikrofon ausgegeben wird. Ohne Kabel läuft „Medien“ mit „Spiel“.",
    L"Line-Out",
    L"Line-Out-Modus",
    L"Lautsprecher",
    L"Streaming",
    L"Stream: Hauptton",
    L"Stream: Aux-Eingang",
    L"Stream: Mikrofon",
    L"Bildschirmschoner ein/aus",
    L"Kein Bildschirmschoner",
    L"Einen im Tab „Headset“ wählen",
    L"Spiel stummschalten",
    L"Spiel stummgeschaltet",
    L"Spiel wieder hörbar",
    L"Nur virtuelle Audiokabel werden aufgeführt: Ein Kanal bezieht seinen Ton aus einem Kabel, nie aus einem Headset oder Lautsprechern. Deaktivierte Kabel lassen sich in den Windows-Soundeinstellungen aktivieren.",
    L"Chat-Equalizer",
    L"Medien-Equalizer",
    L"Am Headset ausprobieren",
    L"Zeigt ihn für einige Sekunden",
    L"Testen",
    L"Medien stummschalten",
    L"Medien stummgeschaltet",
    L"Medien wieder hörbar",
    L"Tritt zurück, solange diese Apps von SteelSeries GG etwas auf dem Display anzeigen: ",
    L"Bluetooth-Symbol",
    L"Erscheint auf dem Bildschirmschoner, solange Bluetooth der Basisstation an ist: leuchtet dauerhaft bei verbundenem Gerät, blinkt langsam, während es auf eines wartet, und schnell beim Koppeln.",
    L"Oben links",
    L"Oben rechts",
    L"Unten links",
    L"Unten rechts",
    L"Drittanbieter-Add-ons",
    L"GameSense-Programme auf dem GameDAC ohne GG",
    L"Programme für SteelSeries GameSense können über OpenChatMix Nachrichten und mehr auf dem GameDAC-Display anzeigen, während SteelSeries GG geschlossen ist. OpenChatMix enthält keine solchen Programme: Du fügst ein vorhandenes hinzu, indem du seine Datei auswählst, und OpenChatMix startet es und zeigt an, was es sendet.",
    L"SteelSeries GG läuft und zeigt diese Programme daher selbst an. Die Add-ons starten, sobald GG über sein Infobereichssymbol geschlossen wird.",
    L"Add-ons benötigen ein Headset mit Display, etwa das Arctis Nova Pro.",
    L"Datei nicht gefunden",
    L"Läuft",
    L"Wartet, bis GG geschlossen ist",
    L"Benötigt ein Headset mit Display",
    L"Läuft nicht",
    L"Mit OpenChatMix starten",
    L"Läuft, solange SteelSeries GG geschlossen ist, und stoppt, wenn GG startet.",
    L"Zeigt die Anzeigen, die das Programm für SteelSeries-Displays beschreibt.",
    L"Add-on entfernen",
    L"GameSense-Programm auswählen",
    L"Mikro stumm",
    L"Du bist beigetreten",
    L"Du bist gegangen",
    L"Betritt den Kanal",
    L"Verlässt den Kanal",
    L"Ereignisse",
    L"Was jedes Discord-Ereignis auf dem GameDAC-Display anzeigt, wie in SteelSeries GG.",
    L"Nachricht",
    L"Jemand spricht",
    L"Du sprichst",
    L"Dein Mikrofon ist stumm",
    L"Jemand betritt deinen Kanal",
    L"Jemand verlässt deinen Kanal",
    L"Du betrittst einen Kanal",
    L"Du verlässt den Kanal",
    L"Auf dem Display zeigen",
    L"Wiederholung",
    L"Einmal",
    L"Mehrmals",
    L"Solange es dauert",
    L"Die Anzeigen unten laufen nacheinander ab, danach kehrt die normale Anzeige zurück.",
    L"Die Anzeigen unten laufen nacheinander ab, solange das Ereignis andauert.",
    L"Anzahl",
    L"Anzeigen",
    L"Werden nacheinander gezeigt, jede für ihre Dauer. Zum Verschieben eine Anzeige ziehen.",
    L"Anzeige",
    L"Anzeige hinzufügen",
    L"Auf dem Headset zeigen",
    L"Wird gezeigt, solange die Add-ons laufen, mit Beispielnamen und -text.",
    L"Auf Standard zurücksetzen",
    L"Zeigt",
    L"Text",
    L"Bild",
    L"Dauer",
    L"Symbol",
    L"Felder",
    L"Die Überschrift steht fett neben dem Symbol, der Text darunter. Ein hinzugefügtes Feld füllt das Ereignis aus.",
    L"Überschrift",
    L"Text",
    L"Titel",
    L"Nachricht",
    L"Benutzer",
    L"Kanal",
    L"Bilddatei",
    L"Ein Bild oder GIF, in Schwarz-Weiß über das ganze Display.",
    L"Anzeige entfernen",
    L"Alex (#allgemein)",
    L"So sieht eine Nachricht auf dem GameDAC aus.",
    L"Alex",
    L"Allgemein",
    L"Visualizer",
    L"Bei Wiedergabe anzeigen",
    L"Balken, die dem Ton folgen, füllen das ganze GameDAC-Display, wie bei einem Equalizer. Beim Drehen des Drehknopfs erscheint kurz die übliche Anzeige; Add-on-Anzeigen wie Discord-Nachrichten erscheinen darüber.",
    L"Anzeigen bei",
    L"Musik und Video",
    L"Jedem Ton",
    L"Solange eine App Windows meldet, dass sie etwas abspielt, wie es die Mediensteuerung von Windows anzeigt: Player, YouTube im Browser und Ähnliches. Die Balken folgen nur dieser App, ohne Discord oder das Spiel.",
    L"Immer wenn das Headset Ton wiedergibt, auch bei Spielen und Anrufen.",
    L"2,4 GHz",
    L"3,5 mm",
    L"Akkufarbe",
    L"Design",
    L"Ladestand",
    L"Der Akku übernimmt die Akzentfarbe des Designs.",
    L"Von Grün, wenn voll, bis Rot, wenn leer.",
    L"Backup",
    L"Exportieren",
    L"Importieren",
    L"Einstellungen, Presets und Plugins in einer ZIP-Datei. Der Import startet OpenChatMix neu und legt die aktuellen in Backups ab.",
    L"Einstellungen exportieren",
    L"Einstellungen importieren",
    L"OpenChatMix-Einstellungen",
    L"Gespeichert:",
    L"Die Datei konnte nicht gespeichert werden.",
    L"Diese Datei enthält keine OpenChatMix-Einstellungen.",
    L"Nächstes Mikrofon",
    L"Kein anderes Mikrofon",
    L"Mikrofonverarbeitung ist aus",
    L"Experimentell bei diesem Headset: Wenn sich der Ton nicht ändert, bitte auf GitHub melden.",
    L"Max. Rauschunterdrückung",
    L"Niedrigere Werte lassen etwas vom Raum übrig, was natürlicher klingt; „Unbegrenzt“ entfernt so viel Rauschen wie möglich. DeepFilterNet fügt etwa 20 ms hinzu.",
    L"Unbegrenzt",
    L"Nachfilter",
    L"Entfernt noch etwas mehr vom Rauschen, das zwischen den Wörtern bleibt; die Stimme kann etwas dünner klingen.",
    L"Windows-Standard",
    L"Jede Gruppe kann ohne virtuelle Kabel auf einem eigenen Gerät wiedergeben, zum Beispiel Spiel und Chat auf dem Headset und Medien auf den Lautsprechern. Windows leitet die Apps der Gruppe dorthin, und ChatMix gleicht Spiel und Chat weiterhin aus.",
    L"VST-2- und VST-3-Effekte laufen auf diesem Kanal vor seiner Lautstärke, von oben nach unten; ein Klick auf ein Plugin öffnet sein Fenster.",
    L"Gegen Rauschen in den Stimmen anderer hilft DeepFilterNet-OpenChatMix.dll aus den OpenChatMix-Releases auf GitHub.",
    L"Latenz der Plugins",
    L"Niedrigere Werte lassen etwas vom Raum übrig, was natürlicher klingt; „Unbegrenzt“ entfernt so viel Rauschen wie möglich. Auf einem Kanal filtert DeepFilterNet den Mix beider Seiten und fügt etwa 30 ms hinzu.",
    L"Mithörton, Mikrofonarm",
    L"Mithörton, internes Mikrofon",
    L"Geräuschsteuerung",
    L"ANC-Stufe",
    L"Transparenzstufe",
    L"Startbildschirm",
    L"Transparenz",
    L"ANC",
    L"Detailliert",
    L"Einfach",
    L"Die Einstellungen dieses Headsets sind experimentell; sie beruhen auf einer Beschreibung seines Protokolls und wurden am Headset noch nicht bestätigt. Wenn eine nicht übernommen wird, bitte auf GitHub melden.",
    L"Modus",
    L"Diagnose",
    L"Protokoll schreiben",
    L"OpenChatMix.log zeichnet auf, was das Headset meldet, und alle Fehler, für Fehlerberichte auf GitHub. Das Protokoll kann Geräte- und App-Namen enthalten; danach am besten wieder ausschalten.",
    L"Protokollordner öffnen",
    L"Für den Drehknopf im Lautstärkemodus",
    L"Zeigt die Headset-Lautstärke, wenn der Drehknopf am GameDAC oder an der Basisstation gedreht wird.",
    L"Headset-Lautstärke",
    L"Zusatzakku",
    L"Effekt",
    L"Rauschen",
    L"Raumhall",
    L"Beides",
    L"Stärke",
    L"Niedrigere Werte lassen mehr vom Originalton übrig.",
    L"Modell wird auf die Grafikkarte geladen…",
    L"Läuft auf der NVIDIA-Grafikkarte.",
    L"Das Modell wurde nicht geladen, daher bleibt der Ton unverändert. Das Audio Effects Redistributable von NVIDIA für diese Grafikkarte installieren; bei eingeschaltetem Protokoll steht dort der Grund.",
    L"Einblendungen zeigen",
    L"Die Balance, die Lautstärke und kurze Hinweise in einer Ecke des Bildschirms.",
    L"Bildschirmecke",
    L"Für den Drehknopf im ChatMix-Modus",
    L"Zeigt die Balance, wenn der Drehknopf am GameDAC oder an der Basisstation gedreht wird.",
    L"Erscheint auch, wenn Einblendungen aus sind.",
    L"Für dieses Spiel",
    L"Zum Suchen tippen…",
    L"Nichts gefunden",
    L"Speichern in",
    L"Fertig",
    L"Geräuschunterdrückung ein",
    L"Transparenz ein",
    L"Geräuschsteuerung aus",
    L"Für die Geräuschsteuerung",
    L"Zeigt den Modus, wenn er mit der Taste am Headset gewechselt wird.",
    L"Geräuschsteuerung am Display der Basisstation",
    L"Zeigt dort kurz den neuen Modus, wenn er mit der Taste am Headset gewechselt wird, solange SteelSeries GG geschlossen ist.",
    L"Für Ton über Bluetooth, etwa von einem Telefon.",
    L"Deine Stimme am Mikrofon des Headsets, im Headset selbst eingestellt: kein virtuelles Kabel und keine zusätzliche Latenz.",
    L"Aus ChatMix herausnehmen: Die App behält ihre eigene Lautstärke",
    L"ohne ChatMix",
    L"Aux",
    L"Diese Apps ignorieren ChatMix; der Aux-Regler im Mixer legt ihre Lautstärke fest.",
    L"Aux-Gruppe",
    L"Eine zweite Gruppe wie Medien, vergleichbar mit Aux in SteelSeries Sonar; ihre Apps ignorieren ChatMix und haben eine eigene Lautstärke. Im Modus mit virtuellen Geräten braucht Aux ein eigenes virtuelles Gerät.",
    L"Keins · „Aux“ läuft mit „Spiel“",
    L"Aux-Gerät",
    L"Aux bekommt ein eigenes virtuelles Kabel, getrennt von dem für Medien; welches, entscheidest du. ChatMix ändert dessen Lautstärke nie; nur die Windows-Lautstärke des Geräts bestimmt sie. Wähle nicht das Kabel, in das dein Mikrofon ausgegeben wird. Ohne Kabel läuft Aux mit Spiel.",
    L"Aux-Equalizer",
    L"Aux stummschalten",
    L"Aux stummgeschaltet",
    L"Aux wieder hörbar",
    L"Einstellungen neben der App speichern",
    L"Portabler Modus: Einstellungen, Presets und Plugin-Zustände liegen im Ordner von OpenChatMix.exe statt in %APPDATA% und wandern so mit. Das Umschalten verschiebt sie und startet OpenChatMix neu.",
    L"Die Einstellungen konnten nicht verschoben werden. Der Ordner der App ist möglicherweise schreibgeschützt, etwa Program Files; OpenChatMix.exe in einen beschreibbaren Ordner verschieben.",
    L"Eigenes Gerät des Headsets",
    L"Dieses Headset hat eigene Geräte für Spiel und Chat, daher ist ein virtuelles Gerät hier optional. Ohne eines wird der Kanal direkt auf dem Headset wiedergegeben, ohne Equalizer oder Plugins.",
    L"Der Equalizer arbeitet auf Kanälen mit einem virtuellen Gerät und auf dem verarbeiteten Mikrofon.",
    L"Beleuchtung",
    L"Ohrmuschel-Licht",
    L"Linke Ohrmuschel",
    L"Rechte Ohrmuschel",
    L"Mikro aktiv",
    L"Mikro stumm",
    L"Gespeichert für",
    L"Jedes Headset und jedes Lautsprecherpaar behält eigene Equalizer und Plugins; ein erstmals verwendetes beginnt ohne sie.",
    L"Jedes Mikrofon behält seine eigene Verarbeitung: Rauschunterdrückung, Equalizer, Kompressor und Plugins.",
    L"Geräte",
    L"Mikrofone",
    L"Wechseln, wenn ein Mikrofon getrennt wird",
    L"Das oberste Mikrofon der Liste unten, das noch verbunden ist, übernimmt.",
    L"Zu wieder verbundenem Mikrofon zurückkehren",
    L"Wenn das oberste Mikrofon der Liste wieder verbunden wird, übernimmt es erneut.",
    L"Getrennte und deaktivierte Mikrofone werden hier nicht angezeigt; virtuelle Kabel sind ausgenommen. Das gewählte Mikrofon wird zum Windows-Standard, außer ein virtuelles Kabel ist Standard, und zum Eingang der Mikrofonverarbeitung, wenn dort eines gewählt ist. Ein Klick auf ein Mikrofon verwendet es sofort; der Hotkey „Nächstes Mikrofon“ folgt dieser Reihenfolge.",
    L"Der Wechsel nach einer Trennung und der Hotkey „Nächstes Mikrofon“ überspringen diese Mikrofone. Per Klick lässt sich eines trotzdem verwenden.",
    L"Alle verbundenen Mikrofone stehen unter „Nie wechseln zu“.",
    L"Keine Mikrofone gefunden",
    L"Energiesparmodus zulassen",
    L"Windows wechselt nicht in den Energiesparmodus, solange ein Audiostream offen ist, und der Modus mit virtuellen Geräten sowie die Mikrofonverarbeitung halten ihre offen. Ist dies eingeschaltet, schließen sie sie eine Minute, nachdem keine App mehr über die virtuellen Geräte Ton wiedergibt oder das Kabel aufnimmt, und öffnen sie wieder, sobald eine es tut; der allererste Moment eines Tons kann dann abgeschnitten werden.",
    L"Pausiert: Keine App nutzt die virtuellen Geräte",
    L"Pausiert: Keine App nimmt das Kabel auf",
    L"Gerät",
    L"Alle Geräte",
    L"Für jedes Headset und Lautsprecherpaar, das in diesem Profil keine eigenen Einstellungen hat.",
    L"Verwendet die Einstellungen für alle Geräte, bis unten etwas geändert wird.",
    L"Gelten, solange dieses Gerät verwendet wird: Bei einem Wechsel zu einem anderen während des Spiels gelten stattdessen dessen Presets.",
    L"Einstellungen für alle Geräte verwenden",
    L"Stumm-LED",
    L"Konstant",
    L"Pulsierend",
    L"Experimentell, nach der eigenen Beschreibung von SteelSeries und noch an keinem Headset getestet: Mit niedriger Lautstärke beginnen. Der Equalizer wirkt nur, solange OpenChatMix läuft; OpenChatMix setzt ihn neu, sobald sich das Headset verbindet oder einschaltet.",
    L"Ohrerkennung",
    L"Surround-Sound",
    L"Ladecase",
    L"Equalizer-Preset",
    L"Wie Windows-Standard",
    L"Wird dort wiedergegeben, wohin die Ausgabe geht. Ausschalten, um dem Kanal eigene Geräte in selbst gewählter Reihenfolge zu geben.",
    L"Wird auf dem Windows-Standardgerät wiedergegeben. Ausschalten, um der Gruppe eigene Geräte in selbst gewählter Reihenfolge zu geben.",
    L"Wird über das erste Gerät hier wiedergegeben, das verbunden und eingeschaltet ist, und wechselt zum nächsten, wenn dieses Gerät getrennt wird oder sein Headset sich ausschaltet. Ein Klick setzt ein Gerät an die erste Stelle; per Ziehen lässt es sich an eine andere Stelle verschieben. Nicht verbundene Geräte werden nicht angezeigt.",
    L"Alle verbundenen Geräte stehen unter „Nie wiedergeben auf“.",
    L"Nie wiedergeben auf",
    L"Diese Geräte werden übersprungen. Ist kein anderes Gerät der Liste mehr übrig, wird der Kanal auf der Ausgabe wiedergegeben.",
    L"Diese Geräte werden übersprungen. Ist kein anderes Gerät der Liste mehr übrig, wird die Gruppe auf dem Windows-Standardgerät wiedergegeben.",
    L"Hier nie wiedergeben",
    L"Wiedergabe hier wieder zulassen",
    L"Dongle-Licht blinken lassen, solange das Headset aus ist",
    L"Während ein Add-on mit eigener Anzeige läuft, wird diese Anzeige statt der Animation gezeigt.",
    L"Wird geladen…",
    L"Wird gesucht…",
    L"Das Add-on hat nicht geantwortet.",
    L"Auch bei Ton aktiv lassen",
    L"Ton hält den Bildschirmschoner nicht mehr auf. Der Visualizer erscheint, wenn er eingeschaltet ist, weiterhin zuerst, während etwas spielt.",
    L"Läuft auf dem GameDAC-Display auch während der Tonwiedergabe, damit sich das OLED nicht einbrennt. Der Drehknopf des GameDAC oder eine Änderung in OpenChatMix bringt die übliche Anzeige zurück, bis die Wartezeit erneut abgelaufen ist.",
    L"Taste, einfacher Druck",
    L"ANC ein/aus",
    L"Transparenz ein/aus",
    L"Nichts",
    L"Experimentell und nur, solange OpenChatMix läuft: Wenn ein Druck ANC einschaltet, wechselt OpenChatMix gleich danach den Modus, sodass ANC trotzdem kurz eingeschaltet wird. Ein Druck bei eingeschaltetem ANC schaltet es weiterhin aus, da das Headset dies genauso meldet wie das Menü der Basisstation. Ein doppelter Druck und das Menü funktionieren wie bisher.",
    L"Spiel lauter",
    L"Spiel leiser",
    L"Chat lauter",
    L"Chat leiser",
    L"Medien lauter",
    L"Medien leiser",
    L"Aux lauter",
    L"Aux leiser",
    L"Lautstärke",
    L"Jeder Druck ändert die Lautstärke um 5%. Medien und Aux erscheinen, solange ihre Gruppe eingeschaltet ist.",
    L"Mikrofon lauter",
    L"Mikrofon leiser",
    L"Symbol im Panel",
    L"Wie das Infobereichssymbol",
    L"Bei Mittelstellung wird das Symbol oben im Panel zum selben Zeichen wie das Infobereichssymbol. Schalte das aus, um ein anderes zu wählen.",
    L"Android",
    L"Wie bei Android: grün beim Laden, rot bei 20% oder weniger.",
    L"In der oben gewählten Akkufarbe, mit dem sanfteren Grün des Designs beim Laden und Rot bei 20% oder weniger.",
    L"Bei diesem Headset regelt das ChatMix-Rad die Balance. Chat-Apps spielen auf seinem Chat-Gerät, alles andere auf Game. Um sie in OpenChatMix zu regeln, schalte das unter Einstellungen → Audio ein.",
    L"Im Fenster öffnen",
    L"Zurück ins Panel",
    L"Minimieren",
    L"Maximieren",
    L"Wiederherstellen",
    L"Schließen",
    L"Panel öffnen",
    L"Aus dem Infobereich öffnen",
    L"Zuletzt genutzt",
    L"Panel",
    L"Fenster",
    L"Ein Klick auf das Infobereichssymbol öffnet das. Das andere gibt es im Menü des Infobereichs und oben als Schaltfläche.",
    L"Balance in OpenChatMix",
    L"OpenChatMix kann das ChatMix-Rad dieses Headsets nicht auslesen. Ist das an, regeln Regler und Tastenkürzel die Balance zwischen Spiel und Chat wie bei anderen Kopfhörern; lass das Rad in der Mitte.",
    L"Auf Ko-fi unterstützen",
    L"Bänder",
    L"Grundlegendes",
    L"Hilfe",
    L"Stil",
    L"Aktionen",
    L"Einblendungen",
    L"Mithören",
    L"Verarbeitung",
    L"Add-on",
    L"Wählen, was hier erscheint",
    L"Für diese Spalte ist nichts ausgewählt.",
    L"Im Infobereich anzeigen",
    L"Ohne das Symbol läuft OpenChatMix weiter, Tastenkürzel und Einblendungen eingeschlossen: Starte es erneut, um es zu öffnen.",
    L"Schnellaktionen",
    L"Karten",
    L"An",
    L"Schnellaktionen im Mixer",
    L"Im breiten Fenster: Schalter aus den Einstellungen, Mikrofon und Geräte neben ChatMix und den Gruppen.",
    L"Display-Timeout",
    L"Nach dem Timeout",
    L"Abdunkeln",
};

constexpr bool IsComplete(const std::array<const wchar_t*, kCount>& table) {
    for (const wchar_t* text : table) {
        if (!text) {
            return false;
        }
    }
    return true;
}
static_assert(IsComplete(kEnglish) && IsComplete(kUkrainian) && IsComplete(kTurkish) && IsComplete(kGerman),
              "every Text needs a translation");

Language g_language = Language::English;

}  // namespace

void SetLanguage(Language language) {
    g_language = language;
}

Language CurrentLanguage() {
    return g_language;
}

const wchar_t* T(Text text) {
    const auto& table = g_language == Language::Ukrainian ? kUkrainian
                        : g_language == Language::Turkish ? kTurkish
                        : g_language == Language::German  ? kGerman
                                                          : kEnglish;
    return table[static_cast<size_t>(text)];
}

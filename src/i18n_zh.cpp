#include "i18n_tables.h"

// Simplified Chinese.
constexpr TextTable kChinese = {
    L"未连接耳机",  // NoHeadset
    L"未连接耳机 · 仅快捷键",  // NoHeadsetStatus
    L"旋钮：ChatMix",  // DialChatMix
    L"旋钮：音量",  // DialVolume
    L"SteelSeries GG 正在运行，请将其关闭",  // GgRunning
    L"游戏",  // Game
    L"聊天",  // Chat
    L"媒体",  // Media
    L"添加",  // Add
    L"应用播放声音后会自动显示在这里，其他应用可手动添加。",  // AppsEmpty
    L"未运行",  // NotRunning
    L"添加应用",  // AddApp
    L"搜索应用",  // SearchApps
    L"添加到",  // AddTo
    L"浏览 .exe",  // BrowseExe
    L"选择应用",  // BrowseTitle
    L"应用程序",  // BrowseFilter
    L"没有正在运行的应用",  // NoRunningApps
    L"未找到结果",  // NothingFound
    L"设置",  // Settings
    L"快捷键",  // Hotkeys
    L"偏向游戏",  // MoreGame
    L"偏向聊天",  // MoreChat
    L"平衡居中",  // Balanced
    L"居中",  // BalancedSuffix
    L"未设置",  // NotAssigned
    L"请按下按键",  // PressKeys
    L"点击快捷键即可更改。也可以使用单个按键，例如键盘上的音量旋钮；设置后，其他应用将不再收到该按键。",  // HotkeyHintIdle
    L"按 Esc 取消 · 按 Backspace 清除",  // HotkeyHintRecording
    L"红色的快捷键已被其他应用占用",  // HotkeyTaken
    L"在设置中设定快捷键",  // HotkeysInSettings
    L"常规",  // General
    L"语言",  // LanguageLabel
    L"开机启动",  // StartWithWindows
    L"使用快捷键时",  // ShowPopup
    L"退出 OpenChatMix",  // Quit
    L"适用于任何耳机或扬声器：平衡作用于默认输出设备，可用快捷键或鼠标滚轮调节。ChatMix 旋钮和耳机自带设置支持 Arctis Nova Pro Wired 和 Wireless、Nova 7、7X、7 Gen 2、Nova Elite、Arctis 7+、Nova 5X 和 Arctis 7。",  // SupportFooter
    L"打开",  // TrayOpen
    L"设置",  // TraySettings
    L"重新连接耳机",  // TrayReconnect
    L"退出",  // TrayExit
    L"耳机",  // HeadsetPage
    L"均衡器",  // Equalizer
    L"自定义",  // EqCustom
    L"重置",  // EqReset
    L"此预设存储在耳机中。选择“自定义”即可编辑曲线。",  // EqPresetActive
    L"麦克风",  // Microphone
    L"麦克风音量",  // MicVolume
    L"侧音",  // Sidetone
    L"静音指示灯亮度",  // MicLed
    L"声音",  // Sound
    L"增益",  // Gain
    L"音量限制",  // VolumeLimiter
    L"显示屏",  // Display
    L"亮度",  // Brightness
    L"屏幕调暗时间",  // ScreenDim
    L"电源",  // Power
    L"自动关机",  // AutoOff
    L"无线",  // Wireless
    L"2.4 GHz 模式",  // WirelessMode
    L"蓝牙",  // Bluetooth
    L"随耳机一起开启",  // BluetoothPowerOn
    L"通话时降低游戏音量",  // BluetoothAutoMute
    L"关",  // OptOff
    L"低",  // OptLow
    L"中",  // OptMedium
    L"高",  // OptHigh
    L"从不",  // OptNever
    L"静音",  // OptMute
    L"速度优先",  // OptSpeed
    L"距离优先",  // OptRange
    L"分钟",  // MinutesShort
    L"ms",  // MillisecondsShort
    L"电池",  // Battery
    L"正在充电",  // Charging
    L"耳机已关机",  // HeadsetOff
    L"SteelSeries GG 运行时提醒",  // WarnGg
    L"SteelSeries GG 正在运行",  // GgBalloonTitle
    L"GG 运行时会接管耳机。退出 GG 后即可使用 OpenChatMix。",  // GgBalloonText
    L"音频路由",  // Routing
    L"虚拟设备模式",  // RoutingMode
    L"通过两个虚拟音频设备混合游戏和聊天的声音，而不是调节各应用的音量。",  // RoutingModeHint
    L"游戏设备",  // RoutingGame
    L"聊天设备",  // RoutingChat
    L"输出",  // RoutingOutput
    L"未选择",  // NotSelected
    L"耳机（自动）",  // AutomaticHeadset
    L"正在运行",  // RoutingRunning
    L"请为游戏和聊天各选择一个设备，并选择输出",  // RoutingNeedsDevices
    L"每个通道都需要单独的设备，且不能播放到其他通道的设备",  // RoutingSameDevice
    L"所选设备不可用",  // RoutingDeviceMissing
    L"隐藏",  // Dismiss
    L"未找到播放设备",  // NoPlaybackDevices
    L"保存",  // EqSave
    L"导入",  // EqImport
    L"文件夹",  // EqFolder
    L"我的预设",  // MyPresets
    L"均衡器预设",  // PresetFilter
    L"保存均衡器预设",  // SavePresetTitle
    L"导入均衡器预设",  // ImportPresetTitle
    L"我的预设",  // DefaultPresetName
    L"屏保",  // IdleScreen
    L"动画",  // IdleAnimation
    L"星空",  // IdleStars
    L"时钟",  // IdleClock
    L"生命游戏",  // IdleLife
    L"关闭屏幕",  // IdleBlank
    L"图片或 GIF",  // IdleImage
    L"等待时间",  // IdleDelay
    L"秒",  // SecondsShort
    L"文件",  // IdleFile
    L"选择",  // IdleChoose
    L"选择图片或 GIF",  // IdleImageTitle
    L"图片",  // ImageFilter
    L"没有声音播放时在耳机的显示屏上显示，防止 OLED 烧屏。播放声音或转动显示屏旁的旋钮即可恢复常规画面。",  // IdleHint
    L"正在显示",  // IdleShowing
    L"随模式切换设备",  // RoutingManage
    L"模式运行时启用游戏和聊天设备并设为 Windows 默认设备，模式停止或 OpenChatMix 退出时再将其禁用。",  // RoutingManageHint
    L"请在下方任选两条虚拟音频线，常见的会自动选中。",  // RoutingNoCables
    L"Windows 未能切换设备",  // RoutingManageFailed
    L"混音器",  // Mixer
    L"分组",  // Groups
    L"还没有应用",  // GroupEmpty
    L"这里的应用跟随平衡的游戏一侧。未加入任何分组的应用也归入这里；移除的应用不受 ChatMix 控制，直到重新添加。",  // GroupGameHint
    L"这里的应用跟随平衡的聊天一侧。",  // GroupChatHint
    L"这里的应用不受 ChatMix 影响，音量由混音器上的媒体滑块调节。",  // GroupMediaHint
    L"播放设备",  // PlaysOn
    L"均衡器在虚拟设备模式下可用（此时游戏和聊天的声音会经过 OpenChatMix），也可用于处理后的麦克风。",  // EqNeedsRouting
    L"音频设置",  // OpenAudioSettings
    L"预设",  // Presets
    L"频段",  // Band
    L"峰值",  // FilterPeak
    L"低架",  // FilterLowShelf
    L"高架",  // FilterHighShelf
    L"低通",  // FilterLowPass
    L"高通",  // FilterHighPass
    L"陷波",  // FilterNotch
    L"频率",  // Frequency
    L"增益",  // Level
    L"前置增益",  // Preamp
    L"类型",  // FilterType
    L"OpenChatMix",  // PresetsBuiltin
    L"来自 SteelSeries GG",  // PresetsSonar
    L"外观",  // Appearance
    L"主题、颜色、背景",  // AppearanceSummary
    L"音频",  // AudioSection
    L"分组、虚拟设备、自动降低音量",  // AudioSummary
    L"通知",  // Notifications
    L"弹出提示、电池、SteelSeries GG",  // NotificationsSummary
    L"应用配置文件",  // Profiles
    L"应用运行时生效的平衡和均衡器",  // ProfilesSummary
    L"主题",  // Theme
    L"自动",  // ThemeAuto
    L"浅色",  // ThemeLight
    L"深色",  // ThemeDark
    L"对比度",  // Contrast
    L"标准",  // ContrastStandard
    L"中",  // ContrastMedium
    L"高",  // ContrastHigh
    L"颜色",  // Color
    L"Windows 主题色",  // WindowsColor
    L"自定义颜色",  // CustomColor
    L"色调",  // Hue
    L"饱和度",  // Saturation
    L"输入 HEX 颜色代码，例如 #3B82F6",  // HexHint
    L"游戏颜色",  // GameColor
    L"聊天颜色",  // ChatColor
    L"与游戏颜色搭配",  // ChatColorAuto
    L"颜色始终保持柔和，聊天的色调也总与游戏不同，两侧一目了然。",  // ColorsHint
    L"背景",  // Background
    L"亚克力",  // Acrylic
    L"云母",  // Mica
    L"纯色",  // Solid
    L"减少动画",  // ReduceMotion
    L"托盘图标",  // TrayIcon
    L"彩色",  // TrayColor
    L"单色",  // TrayMono
    L"媒体分组",  // MediaGroupToggle
    L"媒体分组中的应用不受 ChatMix 影响，音量单独调节。在虚拟设备模式下，媒体需要单独的虚拟设备。",  // MediaGroupHint
    L"将应用分配到对应设备",  // AutoRoute
    L"聊天应用在聊天设备上播放，其他应用在游戏设备上播放。部分应用需要重启后才会切换。",  // AutoRouteHint
    L"聊天时降低游戏音量",  // Ducking
    L"聊天中有声音时，游戏一侧会变轻。",  // DuckingHint
    L"降低幅度",  // DuckingAmount
    L"转动耳机旋钮时",  // DialPopup
    L"转动耳机上的 ChatMix 旋钮时显示平衡。",  // DialPopupHint
    L"低电量提醒",  // BatteryAlert
    L"提醒电量",  // BatteryThreshold
    L"电量不足",  // BatteryLowTitle
    L"请尽快充电",  // BatteryLowText
    L"聊天静音",  // MuteChat
    L"聊天已静音",  // ChatMuted
    L"聊天已取消静音",  // ChatUnmuted
    L"添加游戏",  // AddGame
    L"添加应用或游戏：其平衡和均衡器在运行期间生效，关闭后自动还原。",  // NoProfiles
    L"平衡",  // ProfileBalance
    L"游戏均衡器",  // ProfileGameEq
    L"耳机均衡器",  // ProfileHeadsetEq
    L"不更改",  // Unchanged
    L"移除配置文件",  // RemoveProfile
    L"均衡器",  // Equalizers
    L"音效",  // EqEffects
    L"低音增强",  // BassBoost
    L"高音增强",  // TrebleBoost
    L"人声清晰度",  // VoiceClarity
    L"智能音量",  // SmartVolume
    L"平衡过响和过轻的声音。",  // SmartVolumeHint
    L"关",  // EffectOff
    L"轻",  // SmartQuiet
    L"适中",  // SmartBalanced
    L"响",  // SmartLoud
    L"添加“均衡器”选项卡：游戏、聊天和媒体在虚拟设备模式下可用均衡器，麦克风则始终可用。",  // EqFeatureHint
    L"管理预设…",  // ManagePresets
    L"游戏预设",  // GamePresets
    L"将作为自定义曲线应用。未保存的自定义曲线会先存入“我的预设”。",  // GamePresetsHint
    L"自定义曲线备份",  // CurveBackup
    L"更新",  // Updates
    L"检查更新",  // CheckUpdates
    L"每天一次，从本项目的 GitHub 发布页检查。不会发送其他任何信息。",  // CheckUpdatesHint
    L"立即检查",  // UpdateCheckNow
    L"正在检查…",  // UpdateChecking
    L"已是最新版本",  // UpdateCurrent
    L"新版本",  // UpdateAvailable
    L"安装",  // UpdateInstall
    L"正在下载…",  // UpdateDownloading
    L"更新失败",  // UpdateFailed
    L"检查失败",  // UpdateCheckFailed
    L"打开页面",  // UpdateOpenPage
    L"新版本已就绪，可在设置中安装。",  // UpdateBalloonText
    L"版本",  // VersionLabel
    L"平衡居中时的图标",  // TrayBalancedIcon
    L"快捷键",  // HotkeysOnly
    L"下一个输出设备",  // NextOutput
    L"输出设备",  // OutputDevice
    L"没有其他输出设备",  // NoOtherOutput
    L"鼠标滚轮",  // WheelControl
    L"按住按键并滚动滚轮：向上偏向聊天，向下偏向游戏。按下滚轮可使平衡居中。仅占用这一组合，因此用 Ctrl 或 Ctrl + Alt 加滚轮缩放不受影响。",  // WheelControlHint
    L"麦克风",  // MicShort
    L"噪音抑制、压缩器、均衡器、插件",  // MicSummary
    L"处理麦克风声音",  // MicProcessing
    L"处理后的麦克风声音会播放到虚拟音频线。请在 Discord、OBS 或游戏中将其另一端（例如 CABLE Output）选为麦克风。",  // MicProcessingHint
    L"麦克风",  // MicInput
    L"虚拟音频线",  // MicOutput
    L"Windows 默认设备",  // MicDefaultInput
    L"自动 (CABLE Input)",  // MicAutomaticCable
    L"没有可供麦克风使用的虚拟音频线。请安装 VB-Audio Virtual Cable 或选择一条虚拟音频线。",  // MicNoCable
    L"保持音量",  // MicKeepLevels
    L"Windows 和通话应用会自行调低麦克风音量。开启后，虚拟音频线两端保持在 100%，麦克风保持在 100% 或音量快捷键所设的音量。",  // MicKeepLevelsHint
    L"噪音抑制",  // NoiseSuppressionLabel
    L"标准",  // NoiseStandard
    L"强",  // NoiseStrong
    L"“标准”可去除风扇、键盘和房间噪音；“强”还会在不说话时让麦克风静音。",  // NoiseHint
    L"压缩器",  // CompressorLabel
    L"弱",  // CompressorLight
    L"中",  // CompressorMedium
    L"强",  // CompressorStrong
    L"让轻声更响，让大声更轻。",  // CompressorHint
    L"均衡器",  // MicEqualizer
    L"插件",  // Plugins
    L"VST 2 和 VST 3 效果在内置步骤之后从上到下依次运行；点击插件可打开其窗口。如需 AI 噪音抑制，请添加 GitHub 上 OpenChatMix 发布页中的 DeepFilterNet-OpenChatMix.dll；如有 NVIDIA RTX 显卡，也可添加 NVIDIA Audio Effects 可再发行组件包中的 NVAudioEffects.dll。",  // PluginsHint
    L"添加插件",  // AddPlugin
    L"选择插件",  // PluginTitle
    L"插件",  // PluginFilter
    L"无法加载",  // PluginNotLoaded
    L"输出设备",  // OutputDevices
    L"输出设备和麦克风：优先级、切换",  // DevicesSummary
    L"设备断开时切换",  // SwitchOnLoss
    L"声音会转到下方列表中仍连接且排序最靠前的设备。",  // SwitchOnLossHint
    L"设备重新连接后切回",  // ReturnToPreferred
    L"列表中排在首位的设备重新连接后，声音会切回该设备。",  // ReturnToPreferredHint
    L"优先级",  // Priority
    L"此处不显示已断开和已禁用的设备。如需管理，请先在 Windows 声音设置中启用（系统 → 声音 → 所有声音设备）。虚拟音频线不会列出。点击设备可立即使用；“下一个输出设备”快捷键按此顺序切换。",  // PriorityHint
    L"增加",  // AddsLatency
    L"语言、开机启动、备份、日志、退出",  // GeneralSummary
    L"处理顺序",  // ProcessingOrder
    L"拖动各步骤，可更改麦克风声音的处理顺序。",  // ProcessingOrderHint
    L"监听麦克风",  // MicMonitor
    L"在耳机中播放处理后的麦克风声音，方便试听设置和插件效果。其他人仍只能通过虚拟音频线听到。",  // MicMonitorHint
    L"仅显示已连接的设备，虚拟音频线已隐藏。如需使用已禁用的设备，请在 Windows 声音设置中启用。",  // HiddenDevicesHint
    L"仅显示已连接的设备。如需使用已禁用的设备，请在 Windows 声音设置中启用。",  // DisabledDevicesHint
    L"颜色",  // TrayIconColors
    L"变化立即完成，不再显示移动过程；滚动时仍保留短暂的滑动效果。",  // ReduceMotionHint
    L"电平",  // MicLevel
    L"说话时峰值在 −12 dB 左右较为合适；峰值请保持在 0 dB 以下，否则会失真。",  // MicLevelHint
    L"副本",  // CopySuffix
    L"从不切换到",  // NeverSwitchTo
    L"设备断开后的切换和“下一个输出设备”快捷键会跳过这些设备。仍可点击设备来使用。",  // NeverSwitchToHint
    L"所有已连接的设备都在“从不切换到”中。",  // AllOutputsExcluded
    L"平衡居中时，图标显示耳机电量，充电时带有闪电标志。不报告电量的耳机仍显示条形。",  // TrayBatteryHint
    L"欢迎使用 OpenChatMix",  // TourWelcomeTitle
    L"一个控件即可平衡游戏和聊天，适用于任何耳机或扬声器。",  // TourWelcomeText
    L"Ctrl + Alt + ← / → 调节平衡，Ctrl + Alt + ↓ 使平衡居中。可在“设置 → 快捷键”中更改。",  // TourHotkeys
    L"如果 SteelSeries 耳机带有 ChatMix 旋钮，也可以直接用旋钮调节。",  // TourDial
    L"点击托盘中的图标可打开此面板；图标会显示当前平衡。",  // TourTray
    L"应用分组",  // TourGroupsTitle
    L"ChatMix 会调低其中一侧：游戏或聊天。",  // TourGroupsText
    L"应用默认跟随游戏，除非放入其他分组。",  // TourGroupsGame
    L"Discord 和 Xbox 派对聊天默认在聊天分组中。",  // TourGroupsChat
    L"在“混音器”页面打开分组即可添加应用；点击垃圾桶图标可将其移出。",  // TourGroupsAdd
    L"按需启用附加功能",  // TourExtrasTitle
    L"OpenChatMix 始终轻量：附加功能默认关闭，开启后才会占用内存。",  // TourExtrasText
    L"媒体分组和均衡器默认关闭，可在“设置 → 音频”中开启。",  // TourExtrasEq
    L"虚拟设备模式为游戏和聊天提供各自的设备，便于直播和录制。",  // TourExtrasRouting
    L"麦克风处理提供噪音抑制、均衡器和 VST 插件。",  // TourExtrasMic
    L"个性化设置",  // TourYoursTitle
    L"这些地方值得一看。",  // TourYoursText
    L"设置 → 外观：主题、颜色，以及平衡居中时托盘图标显示的内容，例如电量。",  // TourYoursLook
    L"连接 SteelSeries 耳机后会出现“耳机”选项卡，可调整从均衡器到麦克风的各项耳机设置。",  // TourYoursHeadset
    L"OpenChatMix 会开机启动。可在“设置 → 常规”中更改，或再次打开本导览。",  // TourYoursStart
    L"跳过",  // TourSkip
    L"上一步",  // TourBack
    L"下一步",  // TourNext
    L"开始使用",  // TourDone
    L"查看导览",  // TourShow
    L"快速了解 OpenChatMix 的功能",  // TourShowHint
    L"返回",  // TipBack
    L"保持面板打开",  // TipPin
    L"允许面板自动隐藏",  // TipUnpin
    L"上一个频段",  // TipPreviousBand
    L"下一个频段",  // TipNextBand
    L"移除插件",  // TipRemovePlugin
    L"移出分组，应用将重新跟随游戏",  // TipRemoveFromGroup
    L"从不自动切换到此设备",  // TipNeverSwitch
    L"重新允许切换到此设备",  // TipSwitchAgain
    L"重命名",  // TipRename
    L"创建副本",  // TipCopy
    L"删除（移到回收站）",  // TipDelete
    L"条形",  // TipMarkBars
    L"方形",  // TipMarkSquare
    L"圆环",  // TipMarkRing
    L"等号",  // TipMarkEquals
    L"耳机电量",  // TipMarkBattery
    L"与输出设备相同",  // SameAsOutput
    L"无 · 媒体随游戏一起播放",  // RoutingMediaNone
    L"虚拟设备",  // RoutingDevice
    L"播放设备",  // RoutingPlaysOn
    L"媒体设备",  // RoutingMediaDevice
    L"不在聊天、媒体或辅助分组中的应用会播放到此设备。模式运行时它是默认输出设备，因此任务栏音量滑块和音量键会控制它以及与它一起播放的通道。",  // RoutingGameHint
    L"聊天分组中的应用会播放到此设备。模式运行时它是默认通信设备，因此通话声音也会进入这里。ChatMix 调节它与游戏之间的平衡。",  // RoutingChatHint
    L"媒体使用单独的虚拟音频线，例如第三条 VB-Audio 或 Virtual Audio Cable，需自行选择。ChatMix 不会改变它的音量，音量由它自己的 Windows 音量控制。请勿选择麦克风所用的虚拟音频线。如不选择，媒体将随游戏一起播放。",  // RoutingMediaHint
    L"线路输出",  // LineOut
    L"线路输出用途",  // LineOutMode
    L"扬声器",  // OptSpeakers
    L"直播",  // OptStreaming
    L"直播：主声音",  // StreamMain
    L"直播：AUX 输入",  // StreamAux
    L"直播：麦克风",  // StreamMic
    L"开启/关闭屏保",  // StartScreensaver
    L"未设置屏保",  // ScreensaverOffTitle
    L"请在“耳机”选项卡中选择",  // ScreensaverOffText
    L"游戏静音",  // MuteGame
    L"游戏已静音",  // GameMuted
    L"游戏已取消静音",  // GameUnmuted
    L"仅列出虚拟音频线：通道的声音取自虚拟音频线，而不是耳机或扬声器。如需使用已禁用的虚拟音频线，请在 Windows 声音设置中启用。",  // ChannelDevicesHint
    L"聊天均衡器",  // ProfileChatEq
    L"媒体均衡器",  // ProfileMediaEq
    L"在耳机上试用",  // IdleTest
    L"显示几秒钟",  // IdleTestHint
    L"测试",  // IdleTestButton
    L"媒体静音",  // MuteMedia
    L"媒体已静音",  // MediaMuted
    L"媒体已取消静音",  // MediaUnmuted
    L"以下 SteelSeries GG 应用在屏幕上显示内容时，屏保会让位：",  // IdleGgApps
    L"蓝牙图标",  // IdleBluetoothIcon
    L"基站的蓝牙开启时显示在屏保上：已连接设备时常亮，等待连接时慢闪，配对时快闪。",  // IdleBluetoothIconHint
    L"左上角",  // CornerTopLeft
    L"右上角",  // CornerTopRight
    L"左下角",  // CornerBottomLeft
    L"右下角",  // CornerBottomRight
    L"第三方附加程序",  // AddOns
    L"无需 GG，在耳机显示屏上使用 GameSense 程序",  // AddOnsSummary
    L"SteelSeries GG 关闭时，为 SteelSeries GameSense 开发的程序可通过 OpenChatMix 在耳机显示屏上显示消息等内容。OpenChatMix 不附带此类程序：选择已有程序的文件即可添加，OpenChatMix 会启动它并显示它发送的内容。",  // AddOnsHint
    L"SteelSeries GG 正在运行，会自行显示这些程序。通过 GG 的托盘图标将其关闭后，附加程序才会启动。",  // AddOnsGgHint
    L"附加程序需要带屏幕的耳机，例如 Arctis Nova Pro。",  // AddOnsNoDisplayHint
    L"找不到文件",  // AddOnMissing
    L"正在运行",  // AddOnRunning
    L"等待 GG 关闭",  // AddOnsWaitGg
    L"需要带屏幕的耳机",  // AddOnsNoDisplay
    L"未运行",  // AddOnNotRunning
    L"随 OpenChatMix 启动",  // AddOnEnabled
    L"在 SteelSeries GG 关闭时运行，GG 启动后停止。",  // AddOnEnabledHint
    L"显示该程序为 SteelSeries 显示屏定义的画面。",  // AddOnGenericHint
    L"移除附加程序",  // AddOnRemove
    L"选择 GameSense 程序",  // AddOnBrowseTitle
    L"麦克风已静音",  // CardMuted
    L"你已加入",  // CardSelfJoined
    L"你已离开",  // CardSelfLeft
    L"加入了频道",  // CardJoins
    L"离开了频道",  // CardLeaves
    L"事件",  // AddOnEvents
    L"设置各个 Discord 事件在耳机显示屏上显示的内容，与 SteelSeries GG 中相同。",  // AddOnEventsHint
    L"消息",  // EventMessage
    L"有人说话",  // EventVoiceActivity
    L"你在说话",  // EventYourVoice
    L"你的麦克风静音",  // EventMuted
    L"有人加入你的频道",  // EventUserJoined
    L"有人离开你的频道",  // EventUserLeft
    L"你加入频道",  // EventYouJoined
    L"你离开频道",  // EventYouLeft
    L"在屏幕上显示",  // AddOnShowEvent
    L"重复",  // AddOnRepeat
    L"一次",  // RepeatOnce
    L"多次",  // RepeatTimes
    L"事件持续期间",  // RepeatWhileOn
    L"依次播放下方的画面，然后恢复常规画面。",  // RepeatHint
    L"事件持续期间，依次循环播放下方的画面。",  // RepeatWhileOnHint
    L"次数",  // AddOnTimes
    L"画面",  // AddOnDisplays
    L"逐个显示，每个画面按各自的时长停留。拖动可调整顺序。",  // AddOnDisplaysHint
    L"画面",  // AddOnDisplay
    L"添加画面",  // AddOnAddDisplay
    L"在耳机上显示",  // AddOnPreview
    L"附加程序运行时，用示例名称和文本显示。",  // AddOnPreviewHint
    L"恢复默认设置",  // AddOnReset
    L"显示内容",  // AddOnDisplayKind
    L"文本",  // AddOnKindText
    L"图片",  // AddOnKindImage
    L"时长",  // AddOnLength
    L"图标",  // AddOnIcon
    L"文字",  // AddOnWords
    L"标题以粗体显示在图标旁，正文在其下方。可添加字段，内容由事件自动填入。",  // AddOnFieldsHint
    L"标题",  // AddOnHeading
    L"正文",  // AddOnText
    L"标题",  // FieldTitle
    L"消息",  // FieldMessage
    L"用户",  // FieldUser
    L"频道",  // FieldChannel
    L"图片文件",  // AddOnImageFile
    L"图片或 GIF，以黑白方式铺满整个屏幕。",  // AddOnImageHint
    L"移除画面",  // AddOnRemoveDisplay
    L"小明 (#常规)",  // PreviewTitle
    L"消息在显示屏上就是这个样子。",  // PreviewMessage
    L"小明",  // PreviewUser
    L"常规",  // PreviewChannel
    L"音频可视化",  // Visualizer
    L"播放时显示",  // VisualizerShow
    L"随声音跳动的频谱条会铺满耳机的整个显示屏，类似均衡器。转动旋钮会短暂显示常规画面；Discord 消息等附加程序的画面会显示在最上层。",  // VisualizerHint
    L"显示条件",  // VisualizerFor
    L"音乐和视频",  // VisualizerMedia
    L"任何声音",  // VisualizerSound
    L"当应用告知 Windows 正在播放时显示，与 Windows 的媒体控件一致：播放器、浏览器中的 YouTube 等。频谱条只跟随该应用，不包含 Discord 或游戏的声音。",  // VisualizerMediaHint
    L"只要耳机在播放声音就会显示，包括游戏和通话。",  // VisualizerSoundHint
    L"2.4 GHz",  // Link24Ghz
    L"3.5 mm",  // LinkJack
    L"电池颜色",  // BatteryColor
    L"主题",  // BatteryByTheme
    L"电量",  // BatteryByCharge
    L"电池使用主题的强调色。",  // BatteryThemeHint
    L"从满电时的绿色渐变为没电时的红色。",  // BatteryChargeHint
    L"备份",  // SettingsBackup
    L"导出",  // SettingsExport
    L"导入",  // SettingsImport
    L"将设置、预设和插件存入一个 ZIP 文件。导入时会重启 OpenChatMix，并将当前设置保留在 Backups 文件夹中。",  // SettingsTransferHint
    L"导出设置",  // SettingsExportTitle
    L"导入设置",  // SettingsImportTitle
    L"OpenChatMix 设置",  // SettingsFilter
    L"已保存：",  // SettingsExported
    L"无法保存文件。",  // SettingsExportFailed
    L"此文件不包含 OpenChatMix 设置。",  // SettingsImportFailed
    L"下一个麦克风",  // NextMicrophone
    L"没有其他麦克风",  // NoOtherMicrophone
    L"麦克风处理已关闭",  // MicProcessingOff
    L"在此耳机上为实验性功能：如果声音没有变化，请在 GitHub 上反馈。",  // EqExperimental
    L"最大降噪量",  // DeepFilterReduction
    L"数值越低，保留的环境声越多，听起来更自然；“无限制”会尽可能去除所有噪音。DeepFilterNet 会增加约 30 ms 延迟。",  // DeepFilterReductionHint
    L"无限制",  // DeepFilterUnlimited
    L"后置滤波",  // DeepFilterPostFilter
    L"进一步去除字词之间残留的噪音，人声可能会略显单薄。",  // DeepFilterPostFilterHint
    L"Windows 默认设备",  // WindowsDefaultOutput
    L"无需虚拟音频线，每个分组都可以在单独的设备上播放，例如游戏和聊天用耳机，媒体用扬声器。Windows 会将分组中的应用发送到对应设备，ChatMix 仍会平衡游戏和聊天。",  // GroupOutputsHint
    L"VST 2 和 VST 3 效果在此通道的音量调节之前从上到下依次运行；点击插件可打开其窗口。",  // ChannelPluginsHint
    L"如需去除其他人语音中的噪音，请添加 GitHub 上 OpenChatMix 发布页中的 DeepFilterNet-OpenChatMix.dll。",  // ChatPluginsHint
    L"插件延迟",  // PluginsLatency
    L"数值越低，保留的环境声越多，听起来更自然；“无限制”会尽可能去除所有噪音。用于通道时，DeepFilterNet 处理左右声道的混合声音，会增加约 40 ms 延迟。",  // DeepFilterChannelHint
    L"侧音（吊杆麦克风）",  // SidetoneBoomMic
    L"侧音（内置麦克风）",  // SidetoneOnEarMic
    L"噪音控制",  // NoiseControl
    L"主动降噪强度",  // NoiseCancellingLevel
    L"通透模式强度",  // TransparencyLevel
    L"主屏幕",  // HomeScreen
    L"通透模式",  // OptTransparency
    L"主动降噪",  // OptNoiseCancelling
    L"详细",  // OptDetailed
    L"简洁",  // OptSimple
    L"此耳机的设置为实验性功能：依据其协议说明实现，尚未在实机上确认。如果某项设置不生效，请在 GitHub 上反馈。",  // HeadsetExperimental
    L"模式",  // NoiseMode
    L"诊断",  // LogSection
    L"记录日志",  // LogEnabled
    L"OpenChatMix.log 会记录耳机报告的数据和所有错误，便于在 GitHub 上反馈问题。其中可能包含设备和应用名称，用完后请关闭。",  // LogHint
    L"打开日志文件夹",  // LogFolder
    L"旋钮处于音量模式时",  // VolumePopup
    L"转动 GameDAC 或基站上的旋钮时显示耳机音量。",  // VolumePopupHint
    L"耳机音量",  // HeadsetVolume
    L"备用",  // SpareBattery
    L"效果",  // NvidiaAfxEffect
    L"噪音",  // NvidiaAfxNoise
    L"房间回声",  // NvidiaAfxEcho
    L"两者",  // NvidiaAfxBoth
    L"强度",  // NvidiaAfxIntensity
    L"数值越低，保留的原声越多。",  // NvidiaAfxIntensityHint
    L"正在将模型加载到显卡…",  // NvidiaAfxLoading
    L"正在 NVIDIA 显卡上运行。",  // NvidiaAfxReady
    L"模型未能加载，声音将不经处理直接通过。请安装适用于此显卡的 NVIDIA Audio Effects 可再发行组件包；开启日志后可查看具体原因。",  // NvidiaAfxFailed
    L"显示弹出提示",  // ShowPopups
    L"在屏幕一角显示平衡、音量和简短通知。",  // ShowPopupsHint
    L"屏幕位置",  // PopupCorner
    L"旋钮处于 ChatMix 模式时",  // KnobPopup
    L"转动 GameDAC 或基站上的旋钮时显示平衡。",  // KnobPopupHint
    L"即使关闭了弹出提示也会显示。",  // BatteryAlertHint
    L"适用于此游戏",  // PresetsForGame
    L"输入以搜索…",  // MenuSearchHint
    L"未找到结果",  // MenuNoMatches
    L"保存倒计时",  // EqSavingIn
    L"完成",  // EqSaved
    L"主动降噪已开启",  // NoiseCancellingOn
    L"通透模式已开启",  // TransparencyOn
    L"噪音控制已关闭",  // NoiseControlOff
    L"切换噪音控制时",  // NoisePopup
    L"用耳机按键切换模式时显示当前模式。",  // NoisePopupHint
    L"在基站屏幕上显示噪音控制",  // NoiseScreen
    L"SteelSeries GG 关闭时，用耳机按键切换模式后，会在基站屏幕上短暂显示新模式。",  // NoiseScreenHint
    L"用于通过蓝牙播放的声音，例如来自手机的声音。",  // BluetoothEqHint
    L"调节耳机麦克风中的人声，直接在耳机内生效：无需虚拟音频线，也不增加延迟。",  // MicEqHint
    L"不受 ChatMix 控制：应用保持自己的音量",  // TipLeaveOutOfChatMix
    L"不受 ChatMix 控制",  // OutOfChatMix
    L"辅助",  // Aux
    L"这里的应用不受 ChatMix 影响，音量由混音器上的辅助滑块调节。",  // GroupAuxHint
    L"辅助分组",  // AuxGroupToggle
    L"与媒体类似的第二个分组，相当于 SteelSeries Sonar 中的 Aux：其中的应用不受 ChatMix 影响，音量单独调节。在虚拟设备模式下，辅助需要单独的虚拟设备。",  // AuxGroupHint
    L"无 · 辅助随游戏一起播放",  // RoutingAuxNone
    L"辅助设备",  // RoutingAuxDevice
    L"辅助使用单独的虚拟音频线，不与媒体共用，需自行选择。ChatMix 不会改变它的音量，音量由它自己的 Windows 音量控制。请勿选择麦克风所用的虚拟音频线。如不选择，辅助将随游戏一起播放。",  // RoutingAuxHint
    L"辅助均衡器",  // ProfileAuxEq
    L"辅助静音",  // MuteAux
    L"辅助已静音",  // AuxMuted
    L"辅助已取消静音",  // AuxUnmuted
    L"将设置保存在程序文件夹中",  // PortableMode
    L"便携模式：设置、预设和插件状态保存在 OpenChatMix.exe 所在的文件夹，而不是 %APPDATA%，可随程序一起携带。切换时会移动这些文件并重启 OpenChatMix。",  // PortableModeHint
    L"无法移动设置。程序所在文件夹可能是只读的，例如 Program Files；请将 OpenChatMix.exe 移到有写入权限的文件夹。",  // PortableFailed
    L"耳机自带的设备",  // RoutingOwnDevice
    L"此耳机自带游戏和聊天设备，因此虚拟设备是可选的。如不使用，该通道会直接在耳机上播放，没有均衡器和插件。",  // RoutingOwnDeviceHint
    L"均衡器可用于设有虚拟设备的通道，也可用于处理后的麦克风。",  // EqNeedsDevice
    L"灯光",  // Lighting
    L"耳罩灯光",  // EarcupLights
    L"左耳罩",  // LeftEarcup
    L"右耳罩",  // RightEarcup
    L"麦克风未静音",  // MicUnmutedLed
    L"麦克风已静音",  // MicMutedLed
    L"保存用于",  // SoundDeviceLabel
    L"每副耳机和每组扬声器都有各自的均衡器和插件；首次使用的设备初始不带这些设置。",  // OutputSoundHint
    L"每个麦克风都有各自的处理设置：噪音抑制、均衡器、压缩器和插件。",  // MicSoundHint
    L"设备",  // DevicesTitle
    L"麦克风",  // MicrophonesTab
    L"麦克风断开时切换",  // MicSwitchOnLoss
    L"切换到下方列表中仍连接且排序最靠前的麦克风。",  // MicSwitchOnLossHint
    L"麦克风重新连接后切回",  // MicReturnToPreferred
    L"列表中排在首位的麦克风重新连接后，会切回该麦克风。",  // MicReturnToPreferredHint
    L"此处不显示已断开和已禁用的麦克风，虚拟音频线也不会列出。切换到的麦克风会成为 Windows 默认设备（默认设备为虚拟音频线时除外）；如果麦克风处理中指定了麦克风，也会成为其输入。点击麦克风可立即使用；“下一个麦克风”快捷键按此顺序切换。",  // MicPriorityHint
    L"麦克风断开后的切换和“下一个麦克风”快捷键会跳过这些麦克风。仍可点击麦克风来使用。",  // MicNeverSwitchToHint
    L"所有已连接的麦克风都在“从不切换到”中。",  // AllMicsExcluded
    L"未找到麦克风",  // NoMicrophones
    L"允许电脑睡眠",  // AllowSleep
    L"音频流打开时 Windows 不会睡眠，而虚拟设备模式和麦克风处理会一直保持音频流打开。开启此项后，如果没有应用播放到虚拟设备或从虚拟音频线录音，一分钟后会关闭音频流，需要时再重新打开；此时声音的开头可能会被截掉一点。",  // AllowSleepHint
    L"已暂停：没有应用播放到虚拟设备",  // RoutingPaused
    L"已暂停：没有应用从虚拟音频线录音",  // MicPaused
    L"设备",  // ProfileDevice
    L"所有设备",  // AllDevices
    L"用于此配置文件中没有单独设置的所有耳机和扬声器。",  // ProfileAllDevicesHint
    L"在下方做出更改之前，使用所有设备的设置。",  // ProfileInheritsHint
    L"使用此设备时生效：游戏过程中切换到其他设备后，会改用该设备的预设。",  // ProfileOwnHint
    L"使用所有设备的设置",  // ProfileUseAllDevices
    L"静音指示灯",  // MuteLightStyle
    L"常亮",  // OptSteady
    L"呼吸",  // OptBreathing
    L"实验性功能，依据 SteelSeries 自己的说明实现，尚未在耳机上测试：请先从低音量开始。仅在 OpenChatMix 运行时有效，每次耳机连接或开机时都会重新应用。",  // EqChipHint
    L"入耳检测",  // InEarDetection
    L"环绕声",  // SurroundSound
    L"充电盒",  // CaseBattery
    L"均衡器预设",  // EqualizerPreset
    L"与 Windows 默认设备相同",  // SameAsWindowsDefault
    L"跟随输出设备播放。关闭后，可为该通道单独指定设备并自定顺序。",  // ChannelFollowHint
    L"在 Windows 默认设备上播放。关闭后，可为该分组单独指定设备并自定顺序。",  // GroupFollowHint
    L"在此处第一个已连接且已开机的设备上播放；该设备断开或耳机关机后，会转到下一个设备。点击设备可将其置顶，也可拖动调整位置。未连接的设备不会显示。",  // ChannelPriorityHint
    L"所有已连接的设备都在“从不使用”中。",  // AllChannelDevicesExcluded
    L"从不使用",  // NeverPlaysOn
    L"这些设备会被跳过。如果列表中没有其他可用设备，该通道会在输出设备上播放。",  // ChannelExcludedHint
    L"这些设备会被跳过。如果列表中没有其他可用设备，该分组会在 Windows 默认设备上播放。",  // GroupExcludedHint
    L"从不在此设备上播放",  // TipNeverPlayHere
    L"重新允许在此设备上播放",  // TipPlayHereAgain
    L"耳机关机时接收器指示灯闪烁",  // DongleLightBlink
    L"自带画面的附加程序运行时，会显示该画面而不是动画。",  // IdleAddOnHint
    L"正在加载…",  // AddOnLoading
    L"正在搜索…",  // AddOnSearching
    L"附加程序没有响应。",  // AddOnNoAnswer
    L"播放声音时保持显示",  // IdleWhileSound
    L"播放声音时屏保也会显示。如果开启了音频可视化，播放时仍优先显示音频可视化。",  // IdleWhileSoundHint
    L"即使正在播放声音，也会在耳机的显示屏上显示，防止 OLED 烧屏。转动显示屏旁的旋钮或在 OpenChatMix 中进行更改会恢复常规画面，等待时间过后再次显示屏保。",  // IdleHintWhileSound
    L"按键单击",  // NoiseButton
    L"主动降噪开/关",  // NoiseButtonHeadset
    L"通透模式开/关",  // NoiseButtonTransparency
    L"无操作",  // NoiseButtonNothing
    L"实验性功能，仅在 OpenChatMix 运行时有效：单击开启主动降噪后，会立即切换到所选模式，因此主动降噪仍会短暂开启。主动降噪已开启时，单击仍会将其关闭，因为耳机对此的报告与基站菜单操作相同。双击和菜单的功能不变。",  // NoiseButtonHint
    L"提高游戏音量",  // GameLouder
    L"降低游戏音量",  // GameQuieter
    L"提高聊天音量",  // ChatLouder
    L"降低聊天音量",  // ChatQuieter
    L"提高媒体音量",  // MediaLouder
    L"降低媒体音量",  // MediaQuieter
    L"提高辅助音量",  // AuxLouder
    L"降低辅助音量",  // AuxQuieter
    L"音量",  // VolumeHotkeys
    L"每按一次，音量变化 5%。媒体和辅助仅在对应分组开启时显示。",  // VolumeHotkeysHint
    L"提高麦克风音量",  // MicLouder
    L"降低麦克风音量",  // MicQuieter
    L"面板图标",  // PanelIcon
    L"与托盘图标相同",  // PanelIconLikeTray
    L"平衡居中时，面板顶部的图标与托盘图标样式一致。关闭后可另选样式。",  // PanelIconLikeTrayHint
    L"Android",  // BatteryAndroid
    L"与 Android 相同：充电时为绿色，电量不高于 20% 时为红色。",  // PanelBatteryAndroidHint
    L"使用上方选择的电池颜色，充电时为主题中较柔和的绿色，电量不高于 20% 时为红色。",  // PanelBatteryThemeHint
    L"此耳机的平衡由 ChatMix 旋钮调节。聊天应用在耳机的聊天设备上播放，其他应用在游戏设备上播放。如需改在 OpenChatMix 中调节平衡，请在“设置 → 音频”中开启。",  // BalanceOnHeadset
    L"在窗口中打开",  // TipOpenWindow
    L"返回面板",  // TipDockPanel
    L"最小化",  // TipMinimize
    L"最大化",  // TipMaximize
    L"还原",  // TipRestore
    L"关闭",  // TipClose
    L"打开面板",  // TrayOpenPanel
    L"从托盘打开",  // OpenFromTray
    L"上次使用",  // OpenLast
    L"面板",  // OpenPanel
    L"窗口",  // OpenWindow
    L"点击托盘图标时打开此项。另一项可从托盘菜单或顶部的按钮打开。",  // OpenFromTrayHint
    L"在 OpenChatMix 中调节平衡",  // BalanceInApp
    L"OpenChatMix 无法读取此耳机的 ChatMix 旋钮。开启后，可像其他耳机一样用滑块和快捷键平衡游戏和聊天；请将旋钮保持在中间位置。",  // BalanceInAppHint
    L"在 Ko-fi 上支持",  // SupportKofi
    L"频段",  // EqBands
    L"基本",  // SectionBasics
    L"帮助",  // SectionHelp
    L"样式",  // SectionStyle
    L"操作",  // SectionActions
    L"弹出提示",  // SectionPopups
    L"监听",  // SectionListening
    L"处理",  // SectionProcessing
    L"附加程序",  // AddOnSection
    L"选择此处显示的内容",  // MixerCardsTip
    L"此栏未选择任何内容。",  // MixerCardsEmpty
    L"在托盘中显示",  // TrayIconShown
    L"隐藏图标后，OpenChatMix 仍会继续工作，快捷键和弹出提示照常可用；再次启动即可打开界面。",  // TrayIconShownHint
    L"快捷操作",  // QuickActions
    L"卡片",  // MixerCardsSection
    L"开",  // OptOn
    L"在混音器中显示快捷操作",  // MixerColumn
    L"窗口较宽时，在 ChatMix 和分组旁显示设置中的开关、麦克风和设备。",  // MixerColumnHint
    L"屏幕超时",  // ScreenTimeout
    L"超时后",  // ScreenTimeoutMode
    L"调暗",  // OptDim
    L"应用声音",  // SectionAppSound
    L"加入应用的声音",  // MicAppSound
    L"其他人会同时听到该应用和你的声音；麦克风效果不会作用于该应用。请关闭 Discord 中的噪音抑制，否则音乐会被当作噪音。",  // MicAppSoundHint
    L"应用",  // MicAppSource
    L"其他人听到的音量",  // MicAppLevel
    L"说话时降低音量",  // MicAppDuck
    L"麦克风中的应用声音",  // MicAppToggle
    L"此系统上的 Windows 无法单独录制某个应用：需要 Windows 10 版本 2004 或更高版本。",  // MicAppUnavailable
    L"没有声音播放时在耳机的显示屏上显示，防止 OLED 烧屏。播放声音或在 OpenChatMix 中进行更改会恢复常规画面，转动旋钮则不会。",  // IdleHintSilentKnob
    L"即使正在播放声音，也会在耳机的显示屏上显示，防止 OLED 烧屏。在 OpenChatMix 中进行更改或按下屏保快捷键会恢复常规画面，等待时间过后再次显示屏保；转动旋钮则不会恢复。",  // IdleHintWhileSoundSilentKnob
    L"画面快速变化时（例如“星空”或快速的 GIF），基站不会响应自身的旋钮和按键。耳机上的仍可使用。",  // IdleFastHint
    L"随声音跳动的频谱条会铺满耳机的整个显示屏，类似均衡器。此时基站不会响应自身的旋钮和按键，耳机上的仍可使用。Discord 消息等附加程序的画面会显示在最上层。",  // VisualizerHintSilentKnob
    L"这是基站自身的超时，播放声音时也会计时。OpenChatMix 的屏保播放时，基站不会启动自己的屏保。如果“等待时间”比“屏幕超时”长，基站会先动作。",  // ScreenTimeoutHint
    L"开启或关闭 SteelSeries GG 安装到 Windows 中的 DTS 效果，基站上的图标随之变化。GG 可以保持关闭。没有该效果时，只有图标会变化。",  // SurroundHint
    L"环绕声配置",  // SurroundProfile
    L"立体声配置",  // StereoProfile
    L"低音增强",  // BassEnhancement
    L"对话增强",  // DialogueEnhancement
    L"工作室",  // OptStudio
    L"影院",  // OptCinema
    L"默认",  // OptDefault
    L"小房间",  // OptSmallRoom
    L"大房间",  // OptLargeRoom
    L"实验性功能，尚未在耳机上试用。环绕声配置用于 5.1 和 7.1 声音，立体声配置用于双声道声音。未选择的项目会保留在 GG 中的选择：OpenChatMix 无法读取它。",  // DtsHint
};
static_assert(IsComplete(kChinese), "every Text needs a translation");

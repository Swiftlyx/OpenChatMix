#include "i18n_tables.h"

// Korean.
constexpr TextTable kKorean = {
    L"헤드셋 없음",  // NoHeadset
    L"헤드셋 없음 · 단축키만 사용",  // NoHeadsetStatus
    L"다이얼: ChatMix",  // DialChatMix
    L"다이얼: 볼륨",  // DialVolume
    L"SteelSeries GG 실행 중 — 종료하세요",  // GgRunning
    L"게임",  // Game
    L"채팅",  // Chat
    L"미디어",  // Media
    L"추가",  // Add
    L"소리를 재생하는 앱이 여기에 표시됩니다. 다른 앱은 직접 추가할 수 있습니다.",  // AppsEmpty
    L"실행 중 아님",  // NotRunning
    L"앱 추가",  // AddApp
    L"앱 검색",  // SearchApps
    L"추가할 그룹",  // AddTo
    L".exe 찾아보기",  // BrowseExe
    L"앱 선택",  // BrowseTitle
    L"응용 프로그램",  // BrowseFilter
    L"실행 중인 앱 없음",  // NoRunningApps
    L"검색 결과 없음",  // NothingFound
    L"설정",  // Settings
    L"단축키",  // Hotkeys
    L"게임 쪽으로",  // MoreGame
    L"채팅 쪽으로",  // MoreChat
    L"균등",  // Balanced
    L"균등",  // BalancedSuffix
    L"설정 안 됨",  // NotAssigned
    L"키 입력",  // PressKeys
    L"변경하려면 단축키를 클릭하세요. 키보드의 볼륨 노브처럼 단일 키도 사용할 수 있으며, 이 경우 다른 앱에는 해당 키가 전달되지 않습니다.",  // HotkeyHintIdle
    L"Esc: 취소 · Backspace: 지우기",  // HotkeyHintRecording
    L"빨간색 단축키는 다른 앱에서 사용 중입니다",  // HotkeyTaken
    L"설정에서 단축키 지정",  // HotkeysInSettings
    L"일반",  // General
    L"언어",  // LanguageLabel
    L"Windows 시작 시 실행",  // StartWithWindows
    L"단축키 사용 시",  // ShowPopup
    L"OpenChatMix 종료",  // Quit
    L"모든 헤드셋과 스피커에서 사용할 수 있습니다. 밸런스는 기본 출력에 적용되며 단축키나 마우스 휠로 조절합니다. ChatMix 다이얼과 헤드셋 자체 설정은 Arctis Nova Pro Wired 및 Wireless, Nova 7, 7X, 7 Gen 2, Nova Elite, Arctis 7+, Nova 5X, Arctis 7에서 지원됩니다.",  // SupportFooter
    L"열기",  // TrayOpen
    L"설정",  // TraySettings
    L"헤드셋 다시 연결",  // TrayReconnect
    L"종료",  // TrayExit
    L"헤드셋",  // HeadsetPage
    L"이퀄라이저",  // Equalizer
    L"사용자 지정",  // EqCustom
    L"초기화",  // EqReset
    L"이 프리셋은 헤드셋에 저장되어 있습니다. 곡선을 편집하려면 '사용자 지정'을 선택하세요.",  // EqPresetActive
    L"마이크",  // Microphone
    L"마이크 볼륨",  // MicVolume
    L"사이드톤",  // Sidetone
    L"음소거 LED 밝기",  // MicLed
    L"소리",  // Sound
    L"게인",  // Gain
    L"볼륨 제한",  // VolumeLimiter
    L"디스플레이",  // Display
    L"밝기",  // Brightness
    L"화면 어둡게 하기",  // ScreenDim
    L"전원",  // Power
    L"자동 전원 끄기",  // AutoOff
    L"무선",  // Wireless
    L"2.4 GHz 모드",  // WirelessMode
    L"Bluetooth",  // Bluetooth
    L"헤드셋과 함께 켜기",  // BluetoothPowerOn
    L"통화 중 게임 소리 줄이기",  // BluetoothAutoMute
    L"끔",  // OptOff
    L"낮음",  // OptLow
    L"중간",  // OptMedium
    L"높음",  // OptHigh
    L"안 함",  // OptNever
    L"음소거",  // OptMute
    L"속도",  // OptSpeed
    L"거리",  // OptRange
    L"분",  // MinutesShort
    L"ms",  // MillisecondsShort
    L"배터리",  // Battery
    L"충전 중",  // Charging
    L"헤드셋이 꺼져 있음",  // HeadsetOff
    L"SteelSeries GG 실행 중일 때 경고",  // WarnGg
    L"SteelSeries GG가 실행 중입니다",  // GgBalloonTitle
    L"GG가 실행되는 동안에는 GG가 헤드셋을 제어합니다. OpenChatMix를 사용하려면 GG를 종료하세요.",  // GgBalloonText
    L"오디오 라우팅",  // Routing
    L"가상 장치 모드",  // RoutingMode
    L"앱 볼륨을 바꾸는 대신 두 개의 가상 오디오 장치에서 게임과 채팅을 믹싱합니다.",  // RoutingModeHint
    L"게임 장치",  // RoutingGame
    L"채팅 장치",  // RoutingChat
    L"출력",  // RoutingOutput
    L"선택 안 됨",  // NotSelected
    L"헤드셋(자동)",  // AutomaticHeadset
    L"작동 중",  // RoutingRunning
    L"게임 및 채팅 장치와 출력을 선택하세요",  // RoutingNeedsDevices
    L"채널마다 별도의 장치가 필요하며, 다른 채널의 장치로 재생할 수 없습니다",  // RoutingSameDevice
    L"선택한 장치를 사용할 수 없습니다",  // RoutingDeviceMissing
    L"숨기기",  // Dismiss
    L"재생 장치를 찾을 수 없음",  // NoPlaybackDevices
    L"저장",  // EqSave
    L"가져오기",  // EqImport
    L"폴더",  // EqFolder
    L"내 프리셋",  // MyPresets
    L"이퀄라이저 프리셋",  // PresetFilter
    L"이퀄라이저 프리셋 저장",  // SavePresetTitle
    L"이퀄라이저 프리셋 가져오기",  // ImportPresetTitle
    L"내 프리셋",  // DefaultPresetName
    L"화면 보호기",  // IdleScreen
    L"애니메이션",  // IdleAnimation
    L"별",  // IdleStars
    L"시계",  // IdleClock
    L"라이프 게임",  // IdleLife
    L"화면 끄기",  // IdleBlank
    L"이미지 또는 GIF",  // IdleImage
    L"시작 대기 시간",  // IdleDelay
    L"초",  // SecondsShort
    L"파일",  // IdleFile
    L"선택",  // IdleChoose
    L"이미지 또는 GIF 선택",  // IdleImageTitle
    L"이미지",  // ImageFilter
    L"OLED 번인을 막기 위해 소리가 재생되지 않는 동안 헤드셋 디스플레이에 표시됩니다. 소리가 재생되거나 디스플레이 옆의 노브를 조작하면 평소 화면으로 돌아갑니다.",  // IdleHint
    L"현재 표시 중",  // IdleShowing
    L"모드에 맞춰 장치 전환",  // RoutingManage
    L"모드가 작동하는 동안 게임 및 채팅 장치를 켜서 Windows 기본값으로 설정하고, 모드가 중지되거나 OpenChatMix가 종료되면 다시 끕니다.",  // RoutingManageHint
    L"아래에서 가상 오디오 케이블 두 개를 선택하세요. 널리 쓰이는 케이블은 자동으로 선택됩니다.",  // RoutingNoCables
    L"Windows에서 장치를 전환하지 못했습니다",  // RoutingManageFailed
    L"믹서",  // Mixer
    L"그룹",  // Groups
    L"아직 앱이 없음",  // GroupEmpty
    L"이 그룹의 앱은 밸런스의 게임 쪽을 따릅니다. 어느 그룹에도 없는 앱도 여기에 포함됩니다. 제거한 앱은 다시 추가할 때까지 ChatMix에서 제외됩니다.",  // GroupGameHint
    L"이 그룹의 앱은 밸런스의 채팅 쪽을 따릅니다.",  // GroupChatHint
    L"이 그룹의 앱은 ChatMix의 영향을 받지 않습니다. 볼륨은 믹서의 미디어 슬라이더로 조절합니다.",  // GroupMediaHint
    L"재생 장치",  // PlaysOn
    L"이퀄라이저는 게임과 채팅이 OpenChatMix를 거치는 가상 장치 모드와 처리된 마이크에서 작동합니다.",  // EqNeedsRouting
    L"오디오 설정",  // OpenAudioSettings
    L"프리셋",  // Presets
    L"밴드",  // Band
    L"피크",  // FilterPeak
    L"로우 셸프",  // FilterLowShelf
    L"하이 셸프",  // FilterHighShelf
    L"로우 패스",  // FilterLowPass
    L"하이 패스",  // FilterHighPass
    L"노치",  // FilterNotch
    L"주파수",  // Frequency
    L"게인",  // Level
    L"프리앰프",  // Preamp
    L"유형",  // FilterType
    L"OpenChatMix",  // PresetsBuiltin
    L"SteelSeries GG 제공",  // PresetsSonar
    L"모양",  // Appearance
    L"테마, 색, 배경",  // AppearanceSummary
    L"오디오",  // AudioSection
    L"그룹, 가상 장치, 더킹",  // AudioSummary
    L"알림",  // Notifications
    L"팝업, 배터리, SteelSeries GG",  // NotificationsSummary
    L"앱 프로필",  // Profiles
    L"앱 실행 중에 적용되는 밸런스와 이퀄라이저",  // ProfilesSummary
    L"테마",  // Theme
    L"자동",  // ThemeAuto
    L"밝게",  // ThemeLight
    L"어둡게",  // ThemeDark
    L"대비",  // Contrast
    L"표준",  // ContrastStandard
    L"중간",  // ContrastMedium
    L"높음",  // ContrastHigh
    L"색",  // Color
    L"Windows 테마 컬러",  // WindowsColor
    L"사용자 지정 색",  // CustomColor
    L"색상",  // Hue
    L"채도",  // Saturation
    L"HEX 코드 입력(예: #3B82F6)",  // HexHint
    L"게임 색",  // GameColor
    L"채팅 색",  // ChatColor
    L"게임 색에 맞춤",  // ChatColorAuto
    L"색은 부드럽게 유지되며, 채팅은 항상 게임과 다른 색상을 사용하므로 양쪽을 쉽게 구분할 수 있습니다.",  // ColorsHint
    L"배경",  // Background
    L"아크릴",  // Acrylic
    L"Mica",  // Mica
    L"단색",  // Solid
    L"애니메이션 줄이기",  // ReduceMotion
    L"알림 영역 아이콘",  // TrayIcon
    L"컬러",  // TrayColor
    L"흑백",  // TrayMono
    L"미디어 그룹",  // MediaGroupToggle
    L"미디어 그룹의 앱은 ChatMix의 영향을 받지 않고 별도의 볼륨을 사용합니다. 가상 장치 모드에서는 미디어 전용 가상 장치가 필요합니다.",  // MediaGroupHint
    L"앱을 해당 장치로 보내기",  // AutoRoute
    L"채팅 앱은 채팅 장치에서, 나머지 앱은 게임 장치에서 재생됩니다. 일부 앱은 다시 시작해야 전환됩니다.",  // AutoRouteHint
    L"채팅 중 게임 소리 줄이기",  // Ducking
    L"채팅에서 소리가 나는 동안 게임 쪽 소리가 작아집니다.",  // DuckingHint
    L"줄이는 정도",  // DuckingAmount
    L"헤드셋 다이얼 사용 시",  // DialPopup
    L"헤드셋의 ChatMix 다이얼을 돌리면 밸런스를 표시합니다.",  // DialPopupHint
    L"배터리 부족 경고",  // BatteryAlert
    L"경고 기준",  // BatteryThreshold
    L"배터리 부족",  // BatteryLowTitle
    L"곧 충전하세요",  // BatteryLowText
    L"채팅 음소거",  // MuteChat
    L"채팅 음소거됨",  // ChatMuted
    L"채팅 음소거 해제됨",  // ChatUnmuted
    L"게임 추가",  // AddGame
    L"앱이나 게임을 추가하면 실행 중에 해당 밸런스와 이퀄라이저가 적용되고, 종료하면 원래대로 돌아갑니다.",  // NoProfiles
    L"밸런스",  // ProfileBalance
    L"게임 이퀄라이저",  // ProfileGameEq
    L"헤드셋 이퀄라이저",  // ProfileHeadsetEq
    L"변경 안 함",  // Unchanged
    L"프로필 제거",  // RemoveProfile
    L"이퀄라이저",  // Equalizers
    L"효과",  // EqEffects
    L"저음 강조",  // BassBoost
    L"고음 강조",  // TrebleBoost
    L"음성 선명도",  // VoiceClarity
    L"스마트 볼륨",  // SmartVolume
    L"큰 소리와 작은 소리의 차이를 고르게 합니다.",  // SmartVolumeHint
    L"끔",  // EffectOff
    L"작게",  // SmartQuiet
    L"보통",  // SmartBalanced
    L"크게",  // SmartLoud
    L"이퀄라이저 탭을 추가합니다. 게임, 채팅, 미디어는 가상 장치 모드에서, 마이크는 항상 조절할 수 있습니다.",  // EqFeatureHint
    L"프리셋 관리…",  // ManagePresets
    L"게임별 프리셋",  // GamePresets
    L"사용자 지정 곡선으로 적용됩니다. 저장하지 않은 사용자 지정 곡선은 먼저 '내 프리셋'에 보관됩니다.",  // GamePresetsHint
    L"사용자 지정 곡선 백업",  // CurveBackup
    L"업데이트",  // Updates
    L"업데이트 확인",  // CheckUpdates
    L"하루에 한 번 프로젝트의 GitHub 릴리스를 확인합니다. 그 밖의 정보는 전송하지 않습니다.",  // CheckUpdatesHint
    L"지금 확인",  // UpdateCheckNow
    L"확인 중…",  // UpdateChecking
    L"최신 버전",  // UpdateCurrent
    L"새 버전",  // UpdateAvailable
    L"설치",  // UpdateInstall
    L"다운로드 중…",  // UpdateDownloading
    L"업데이트하지 못함",  // UpdateFailed
    L"확인하지 못함",  // UpdateCheckFailed
    L"페이지 열기",  // UpdateOpenPage
    L"설정에서 새 버전을 설치할 수 있습니다.",  // UpdateBalloonText
    L"버전",  // VersionLabel
    L"균등할 때 아이콘",  // TrayBalancedIcon
    L"단축키",  // HotkeysOnly
    L"다음 출력 장치",  // NextOutput
    L"출력 장치",  // OutputDevice
    L"다른 출력 장치 없음",  // NoOtherOutput
    L"마우스 휠",  // WheelControl
    L"키를 누른 채 휠을 돌리세요. 위로 돌리면 채팅, 아래로 돌리면 게임 쪽으로 이동하고, 휠을 클릭하면 균등해집니다. 이 조합만 사용하므로 Ctrl 또는 Ctrl + Alt와 휠을 이용한 확대/축소는 그대로 작동합니다.",  // WheelControlHint
    L"마이크",  // MicShort
    L"노이즈 억제, 컴프레서, 이퀄라이저, 플러그인",  // MicSummary
    L"마이크 소리 처리",  // MicProcessing
    L"처리된 마이크 소리는 가상 케이블로 출력됩니다. Discord, OBS 또는 게임에서 CABLE Output 등 케이블의 반대쪽을 마이크로 선택하세요.",  // MicProcessingHint
    L"마이크",  // MicInput
    L"가상 케이블",  // MicOutput
    L"Windows 기본값",  // MicDefaultInput
    L"자동(CABLE Input)",  // MicAutomaticCable
    L"마이크용 가상 케이블이 없습니다. VB-Audio Virtual Cable을 설치하거나 케이블을 선택하세요.",  // MicNoCable
    L"레벨 유지",  // MicKeepLevels
    L"Windows와 통화 앱은 마이크 레벨을 임의로 낮추기도 합니다. 이 옵션을 켜면 케이블 양쪽은 100%로, 마이크는 100% 또는 볼륨 단축키로 설정한 레벨로 유지됩니다.",  // MicKeepLevelsHint
    L"노이즈 억제",  // NoiseSuppressionLabel
    L"표준",  // NoiseStandard
    L"강력",  // NoiseStrong
    L"'표준'은 팬, 키보드, 실내 소음을 제거합니다. '강력'은 말하지 않는 동안 마이크 소리까지 완전히 없앱니다.",  // NoiseHint
    L"컴프레서",  // CompressorLabel
    L"약",  // CompressorLight
    L"중",  // CompressorMedium
    L"강",  // CompressorStrong
    L"작은 목소리는 크게, 큰 목소리는 작게 만듭니다.",  // CompressorHint
    L"이퀄라이저",  // MicEqualizer
    L"플러그인",  // Plugins
    L"VST 2 및 VST 3 효과는 기본 제공 단계 다음에 위에서 아래로 실행됩니다. 플러그인을 클릭하면 창이 열립니다. AI 노이즈 억제를 사용하려면 GitHub의 OpenChatMix 릴리스에 있는 DeepFilterNet-OpenChatMix.dll을 추가하세요. NVIDIA RTX 카드가 있다면 NVIDIA Audio Effects 재배포 가능 패키지의 NVAudioEffects.dll도 사용할 수 있습니다.",  // PluginsHint
    L"플러그인 추가",  // AddPlugin
    L"플러그인 선택",  // PluginTitle
    L"플러그인",  // PluginFilter
    L"불러오지 못함",  // PluginNotLoaded
    L"출력 장치",  // OutputDevices
    L"출력 및 마이크 우선순위, 전환",  // DevicesSummary
    L"장치 연결이 끊기면 전환",  // SwitchOnLoss
    L"아래 목록에서 연결된 장치 중 가장 위에 있는 장치로 소리가 전환됩니다.",  // SwitchOnLossHint
    L"다시 연결된 장치로 돌아가기",  // ReturnToPreferred
    L"목록의 맨 위 장치가 다시 연결되면 소리가 그 장치로 돌아갑니다.",  // ReturnToPreferredHint
    L"우선순위",  // Priority
    L"연결이 끊긴 장치와 사용 안 함으로 설정된 장치는 여기에 표시되지 않습니다. 관리하려면 먼저 Windows 소리 설정(시스템 → 소리 → 모든 사운드 장치)에서 켜세요. 가상 케이블은 제외됩니다. 장치를 클릭하면 바로 사용합니다. '다음 출력 장치' 단축키는 이 순서를 따릅니다.",  // PriorityHint
    L"지연",  // AddsLatency
    L"언어, 자동 실행, 백업, 로그, 종료",  // GeneralSummary
    L"처리 순서",  // ProcessingOrder
    L"단계를 끌어서 마이크 소리가 처리되는 순서를 변경하세요.",  // ProcessingOrderHint
    L"마이크 소리 듣기",  // MicMonitor
    L"설정과 플러그인을 시험해 볼 수 있도록 처리된 마이크 소리를 헤드폰으로 재생합니다. 다른 사람에게는 여전히 케이블을 통한 소리만 들립니다.",  // MicMonitorHint
    L"연결된 장치만 표시되며 가상 케이블은 숨겨집니다. 사용 안 함으로 설정된 장치를 사용하려면 Windows 소리 설정에서 켜세요.",  // HiddenDevicesHint
    L"연결된 장치만 표시됩니다. 사용 안 함으로 설정된 장치를 사용하려면 Windows 소리 설정에서 켜세요.",  // DisabledDevicesHint
    L"색",  // TrayIconColors
    L"움직임 없이 바로 바뀝니다. 스크롤할 때의 짧은 움직임은 유지됩니다.",  // ReduceMotionHint
    L"레벨",  // MicLevel
    L"말소리의 피크가 −12 dB 정도면 적당합니다. 피크가 0 dB를 넘으면 소리가 왜곡되므로 그 아래로 유지하세요.",  // MicLevelHint
    L"복사본",  // CopySuffix
    L"전환 제외",  // NeverSwitchTo
    L"연결이 끊겨 전환할 때와 '다음 출력 장치' 단축키를 사용할 때 이 장치들을 건너뜁니다. 클릭하면 계속 사용할 수 있습니다.",  // NeverSwitchToHint
    L"연결된 장치가 모두 '전환 제외'에 있습니다.",  // AllOutputsExcluded
    L"밸런스가 균등하면 아이콘에 헤드셋 배터리 잔량이 표시되고, 충전 중에는 번개가 함께 표시됩니다. 배터리 정보를 알려 주지 않는 헤드셋에서는 막대가 유지됩니다.",  // TrayBatteryHint
    L"OpenChatMix에 오신 것을 환영합니다",  // TourWelcomeTitle
    L"어떤 헤드셋이나 스피커에서든 컨트롤 하나로 게임과 채팅의 밸런스를 조절하세요.",  // TourWelcomeText
    L"Ctrl + Alt + ← / →로 밸런스를 옮기고 Ctrl + Alt + ↓로 균등하게 맞춥니다. 설정 → 단축키에서 변경할 수 있습니다.",  // TourHotkeys
    L"ChatMix 다이얼이 있는 SteelSeries 헤드셋에서는 다이얼도 사용할 수 있습니다.",  // TourDial
    L"알림 영역의 아이콘을 클릭하면 이 패널이 열립니다. 아이콘은 밸런스를 표시합니다.",  // TourTray
    L"그룹으로 나눈 앱",  // TourGroupsTitle
    L"ChatMix는 게임과 채팅 중 한쪽의 소리를 줄입니다.",  // TourGroupsText
    L"다른 그룹에 넣지 않은 앱은 게임을 따릅니다.",  // TourGroupsGame
    L"Discord와 Xbox 파티 채팅은 처음부터 채팅에 들어 있습니다.",  // TourGroupsChat
    L"앱을 추가하려면 믹서 페이지에서 그룹을 여세요. 휴지통 아이콘을 누르면 다시 제거됩니다.",  // TourGroupsAdd
    L"필요할 때 켜는 추가 기능",  // TourExtrasTitle
    L"OpenChatMix는 가볍습니다. 추가 기능은 직접 켜기 전까지 꺼져 있으며, 켰을 때만 메모리를 사용합니다.",  // TourExtrasText
    L"미디어 그룹과 이퀄라이저는 꺼져 있습니다. 설정 → 오디오에서 켜세요.",  // TourExtrasEq
    L"가상 장치 모드를 사용하면 방송과 녹화를 위해 게임과 채팅에 별도의 장치가 지정됩니다.",  // TourExtrasRouting
    L"마이크 처리에는 노이즈 억제, 이퀄라이저, VST 플러그인을 추가할 수 있습니다.",  // TourExtrasMic
    L"내게 맞게 설정",  // TourYoursTitle
    L"살펴볼 만한 설정 몇 가지를 소개합니다.",  // TourYoursText
    L"설정 → 모양: 테마, 색, 그리고 밸런스가 균등할 때 알림 영역 아이콘에 표시할 내용(예: 배터리).",  // TourYoursLook
    L"SteelSeries 헤드셋을 사용하면 헤드셋 탭이 표시되어 이퀄라이저부터 마이크까지 헤드셋 자체 설정을 바꿀 수 있습니다.",  // TourYoursHeadset
    L"OpenChatMix는 Windows 시작 시 실행됩니다. 설정 → 일반에서 이를 변경하거나 이 둘러보기를 다시 열 수 있습니다.",  // TourYoursStart
    L"건너뛰기",  // TourSkip
    L"뒤로",  // TourBack
    L"다음",  // TourNext
    L"시작하기",  // TourDone
    L"둘러보기 표시",  // TourShow
    L"OpenChatMix의 기능을 간단히 소개합니다",  // TourShowHint
    L"뒤로",  // TipBack
    L"패널을 열어 두기",  // TipPin
    L"패널을 자동으로 숨기기",  // TipUnpin
    L"이전 밴드",  // TipPreviousBand
    L"다음 밴드",  // TipNextBand
    L"플러그인 제거",  // TipRemovePlugin
    L"그룹에서 제거(앱이 다시 게임을 따름)",  // TipRemoveFromGroup
    L"이 장치로 자동 전환하지 않기",  // TipNeverSwitch
    L"이 장치로 다시 전환 허용",  // TipSwitchAgain
    L"이름 바꾸기",  // TipRename
    L"복사본 만들기",  // TipCopy
    L"삭제(휴지통으로 이동)",  // TipDelete
    L"막대",  // TipMarkBars
    L"사각형",  // TipMarkSquare
    L"고리",  // TipMarkRing
    L"등호",  // TipMarkEquals
    L"헤드셋 배터리",  // TipMarkBattery
    L"출력과 동일",  // SameAsOutput
    L"없음 · 미디어를 게임과 함께 재생",  // RoutingMediaNone
    L"가상 장치",  // RoutingDevice
    L"재생 장치",  // RoutingPlaysOn
    L"미디어 장치",  // RoutingMediaDevice
    L"채팅, 미디어, AUX에 속하지 않은 앱이 이 장치로 재생됩니다. 모드가 작동하는 동안 기본 출력이 되므로 작업 표시줄 슬라이더와 볼륨 키로 이 장치와 함께 재생되는 채널을 조절할 수 있습니다.",  // RoutingGameHint
    L"채팅 그룹의 앱이 이 장치로 재생됩니다. 모드가 작동하는 동안 기본 통신 장치가 되므로 통화 소리도 여기로 들어옵니다. ChatMix가 게임과의 밸런스를 조절합니다.",  // RoutingChatHint
    L"미디어에는 세 번째 VB-Audio나 Virtual Audio Cable 같은 전용 가상 케이블을 사용합니다. 선택은 자유입니다. ChatMix는 이 볼륨을 바꾸지 않으며, Windows의 해당 장치 볼륨으로 조절합니다. 마이크가 출력되는 케이블은 선택하지 마세요. 선택하지 않으면 미디어는 게임과 함께 재생됩니다.",  // RoutingMediaHint
    L"라인 출력",  // LineOut
    L"라인 출력 용도",  // LineOutMode
    L"스피커",  // OptSpeakers
    L"스트리밍",  // OptStreaming
    L"스트리밍: 메인 사운드",  // StreamMain
    L"스트리밍: AUX 입력",  // StreamAux
    L"스트리밍: 마이크",  // StreamMic
    L"화면 보호기 켜기/끄기",  // StartScreensaver
    L"화면 보호기 없음",  // ScreensaverOffTitle
    L"헤드셋 탭에서 선택하세요",  // ScreensaverOffText
    L"게임 음소거",  // MuteGame
    L"게임 음소거됨",  // GameMuted
    L"게임 음소거 해제됨",  // GameUnmuted
    L"가상 오디오 케이블만 표시됩니다. 채널은 항상 케이블에서 재생되며 헤드셋이나 스피커는 사용할 수 없습니다. 사용 안 함으로 설정된 케이블을 사용하려면 Windows 소리 설정에서 켜세요.",  // ChannelDevicesHint
    L"채팅 이퀄라이저",  // ProfileChatEq
    L"미디어 이퀄라이저",  // ProfileMediaEq
    L"헤드셋에서 미리 보기",  // IdleTest
    L"몇 초 동안 표시합니다",  // IdleTestHint
    L"테스트",  // IdleTestButton
    L"미디어 음소거",  // MuteMedia
    L"미디어 음소거됨",  // MediaMuted
    L"미디어 음소거 해제됨",  // MediaUnmuted
    L"다음 SteelSeries GG 앱이 화면에 표시되는 동안에는 자리를 내줍니다: ",  // IdleGgApps
    L"Bluetooth 아이콘",  // IdleBluetoothIcon
    L"베이스 스테이션의 Bluetooth가 켜져 있는 동안 화면 보호기에 표시됩니다. 장치가 연결되면 계속 켜져 있고, 연결을 기다릴 때는 천천히, 페어링 중에는 빠르게 깜박입니다.",  // IdleBluetoothIconHint
    L"왼쪽 위",  // CornerTopLeft
    L"오른쪽 위",  // CornerTopRight
    L"왼쪽 아래",  // CornerBottomLeft
    L"오른쪽 아래",  // CornerBottomRight
    L"타사 애드온",  // AddOns
    L"GG 없이 헤드셋 디스플레이에 GameSense 프로그램 표시",  // AddOnsSummary
    L"SteelSeries GG가 종료되어 있는 동안 SteelSeries GameSense용 프로그램이 OpenChatMix를 통해 헤드셋 디스플레이에 메시지 등을 표시할 수 있습니다. OpenChatMix에는 이런 프로그램이 포함되어 있지 않습니다. 이미 가지고 있는 프로그램의 파일을 선택해 추가하면 OpenChatMix가 실행하고 전송된 내용을 표시합니다.",  // AddOnsHint
    L"SteelSeries GG가 실행 중이므로 이 프로그램들은 GG가 직접 표시합니다. 알림 영역 아이콘에서 GG를 종료하면 애드온이 시작됩니다.",  // AddOnsGgHint
    L"애드온을 사용하려면 Arctis Nova Pro처럼 화면이 있는 헤드셋이 필요합니다.",  // AddOnsNoDisplayHint
    L"파일을 찾을 수 없음",  // AddOnMissing
    L"실행 중",  // AddOnRunning
    L"GG 종료 대기 중",  // AddOnsWaitGg
    L"화면이 있는 헤드셋 필요",  // AddOnsNoDisplay
    L"실행 중 아님",  // AddOnNotRunning
    L"OpenChatMix와 함께 시작",  // AddOnEnabled
    L"SteelSeries GG가 종료되어 있는 동안 실행되고 GG가 시작되면 중지됩니다.",  // AddOnEnabledHint
    L"프로그램이 SteelSeries 디스플레이용으로 정의한 화면을 표시합니다.",  // AddOnGenericHint
    L"애드온 제거",  // AddOnRemove
    L"GameSense 프로그램 선택",  // AddOnBrowseTitle
    L"마이크 음소거됨",  // CardMuted
    L"참가했습니다",  // CardSelfJoined
    L"나갔습니다",  // CardSelfLeft
    L"채널에 참가",  // CardJoins
    L"채널에서 나감",  // CardLeaves
    L"이벤트",  // AddOnEvents
    L"SteelSeries GG에서처럼 Discord 이벤트마다 헤드셋 디스플레이에 표시할 내용입니다.",  // AddOnEventsHint
    L"메시지",  // EventMessage
    L"다른 사람이 말할 때",  // EventVoiceActivity
    L"내가 말할 때",  // EventYourVoice
    L"내 마이크 음소거",  // EventMuted
    L"다른 사람이 채널에 참가",  // EventUserJoined
    L"다른 사람이 채널에서 나감",  // EventUserLeft
    L"내가 채널에 참가",  // EventYouJoined
    L"내가 채널에서 나감",  // EventYouLeft
    L"화면에 표시",  // AddOnShowEvent
    L"반복",  // AddOnRepeat
    L"한 번",  // RepeatOnce
    L"여러 번",  // RepeatTimes
    L"지속되는 동안",  // RepeatWhileOn
    L"아래 항목을 차례로 표시한 다음 평소 화면으로 돌아갑니다.",  // RepeatHint
    L"이벤트가 지속되는 동안 아래 항목을 차례로 표시합니다.",  // RepeatWhileOnHint
    L"횟수",  // AddOnTimes
    L"표시 항목",  // AddOnDisplays
    L"각각 정해진 시간 동안 차례로 표시됩니다. 끌어서 순서를 바꿀 수 있습니다.",  // AddOnDisplaysHint
    L"항목",  // AddOnDisplay
    L"항목 추가",  // AddOnAddDisplay
    L"헤드셋에 표시",  // AddOnPreview
    L"애드온이 실행 중일 때 예시 이름과 텍스트로 표시합니다.",  // AddOnPreviewHint
    L"기본값으로 복원",  // AddOnReset
    L"표시 내용",  // AddOnDisplayKind
    L"텍스트",  // AddOnKindText
    L"이미지",  // AddOnKindImage
    L"표시 시간",  // AddOnLength
    L"아이콘",  // AddOnIcon
    L"문구",  // AddOnWords
    L"머리글은 아이콘 옆에 굵게, 본문은 그 아래에 표시됩니다. 필드를 추가하면 이벤트 내용이 채워집니다.",  // AddOnFieldsHint
    L"머리글",  // AddOnHeading
    L"본문",  // AddOnText
    L"제목",  // FieldTitle
    L"메시지",  // FieldMessage
    L"사용자",  // FieldUser
    L"채널",  // FieldChannel
    L"이미지 파일",  // AddOnImageFile
    L"사진이나 GIF를 흑백으로 화면 전체에 표시합니다.",  // AddOnImageHint
    L"항목 제거",  // AddOnRemoveDisplay
    L"Alex (#일반)",  // PreviewTitle
    L"메시지는 디스플레이에 이렇게 표시됩니다.",  // PreviewMessage
    L"Alex",  // PreviewUser
    L"일반",  // PreviewChannel
    L"비주얼라이저",  // Visualizer
    L"재생 중에 표시",  // VisualizerShow
    L"소리에 따라 움직이는 막대가 이퀄라이저처럼 헤드셋 디스플레이 전체를 채웁니다. 노브를 돌리면 평소 화면이 잠시 표시되고, Discord 메시지 같은 애드온 화면은 그 위에 표시됩니다.",  // VisualizerHint
    L"표시 대상",  // VisualizerFor
    L"음악 및 동영상",  // VisualizerMedia
    L"모든 소리",  // VisualizerSound
    L"음악 플레이어나 브라우저의 YouTube처럼 앱이 Windows 미디어 컨트롤에 재생 중으로 표시되는 동안 나타납니다. 막대는 그 앱의 소리에만 반응하며 Discord나 게임 소리는 포함하지 않습니다.",  // VisualizerMediaHint
    L"게임과 통화를 포함해 헤드셋에서 소리가 날 때마다 표시합니다.",  // VisualizerSoundHint
    L"2.4 GHz",  // Link24Ghz
    L"3.5 mm",  // LinkJack
    L"배터리 색",  // BatteryColor
    L"테마",  // BatteryByTheme
    L"잔량",  // BatteryByCharge
    L"배터리를 테마 컬러로 표시합니다.",  // BatteryThemeHint
    L"가득 차면 녹색, 비어 갈수록 빨간색으로 바뀝니다.",  // BatteryChargeHint
    L"백업",  // SettingsBackup
    L"내보내기",  // SettingsExport
    L"가져오기",  // SettingsImport
    L"설정, 프리셋, 플러그인을 하나의 ZIP 파일에 담습니다. 가져오면 OpenChatMix가 다시 시작되고 현재 설정은 Backups에 보관됩니다.",  // SettingsTransferHint
    L"설정 내보내기",  // SettingsExportTitle
    L"설정 가져오기",  // SettingsImportTitle
    L"OpenChatMix 설정",  // SettingsFilter
    L"저장됨:",  // SettingsExported
    L"파일을 저장할 수 없습니다.",  // SettingsExportFailed
    L"이 파일에는 OpenChatMix 설정이 없습니다.",  // SettingsImportFailed
    L"다음 마이크",  // NextMicrophone
    L"다른 마이크 없음",  // NoOtherMicrophone
    L"마이크 처리가 꺼져 있음",  // MicProcessingOff
    L"이 헤드셋에서는 실험적 기능입니다. 소리가 바뀌지 않으면 GitHub에 알려 주세요.",  // EqExperimental
    L"최대 노이즈 감소",  // DeepFilterReduction
    L"값을 낮추면 주변 소리가 조금 남아 더 자연스럽게 들립니다. '제한 없음'은 노이즈를 최대한 제거합니다. DeepFilterNet을 사용하면 약 30 ms의 지연이 추가됩니다.",  // DeepFilterReductionHint
    L"제한 없음",  // DeepFilterUnlimited
    L"포스트 필터",  // DeepFilterPostFilter
    L"말 사이에 남은 노이즈를 조금 더 제거합니다. 목소리가 약간 얇게 들릴 수 있습니다.",  // DeepFilterPostFilterHint
    L"Windows 기본값",  // WindowsDefaultOutput
    L"가상 케이블 없이도 그룹마다 다른 장치에서 재생할 수 있습니다. 예를 들어 게임과 채팅은 헤드셋에서, 미디어는 스피커에서 재생할 수 있습니다. Windows가 그룹의 앱을 해당 장치로 보내며, 게임과 채팅의 밸런스는 계속 ChatMix가 조절합니다.",  // GroupOutputsHint
    L"VST 2 및 VST 3 효과는 이 채널의 볼륨 조절 전에 위에서 아래로 실행됩니다. 플러그인을 클릭하면 창이 열립니다.",  // ChannelPluginsHint
    L"다른 사람의 목소리에서 노이즈를 제거하려면 GitHub의 OpenChatMix 릴리스에 있는 DeepFilterNet-OpenChatMix.dll을 추가하세요.",  // ChatPluginsHint
    L"플러그인 지연 시간",  // PluginsLatency
    L"값을 낮추면 주변 소리가 조금 남아 더 자연스럽게 들립니다. '제한 없음'은 노이즈를 최대한 제거합니다. 채널에서는 DeepFilterNet이 좌우를 합친 소리를 처리하며 약 40 ms의 지연이 추가됩니다.",  // DeepFilterChannelHint
    L"사이드톤(붐 마이크)",  // SidetoneBoomMic
    L"사이드톤(내장 마이크)",  // SidetoneOnEarMic
    L"소음 제어",  // NoiseControl
    L"노이즈 캔슬링 강도",  // NoiseCancellingLevel
    L"주변음 허용 강도",  // TransparencyLevel
    L"홈 화면",  // HomeScreen
    L"주변음 허용",  // OptTransparency
    L"ANC",  // OptNoiseCancelling
    L"자세히",  // OptDetailed
    L"간단히",  // OptSimple
    L"이 헤드셋의 설정은 실험적 기능입니다. 프로토콜 설명을 바탕으로 만들었으며 실제 기기에서는 아직 확인되지 않았습니다. 적용되지 않는 설정이 있으면 GitHub에 알려 주세요.",  // HeadsetExperimental
    L"모드",  // NoiseMode
    L"진단",  // LogSection
    L"로그 기록",  // LogEnabled
    L"GitHub에 버그를 신고할 때 쓸 수 있도록 헤드셋이 보내는 정보와 오류를 OpenChatMix.log에 기록합니다. 장치 및 앱 이름이 포함될 수 있습니다. 다 사용한 후에는 끄세요.",  // LogHint
    L"로그 폴더 열기",  // LogFolder
    L"노브 사용 시(볼륨 모드)",  // VolumePopup
    L"GameDAC 또는 베이스 스테이션의 노브를 돌리면 헤드셋 볼륨을 표시합니다.",  // VolumePopupHint
    L"헤드셋 볼륨",  // HeadsetVolume
    L"예비",  // SpareBattery
    L"효과",  // NvidiaAfxEffect
    L"노이즈",  // NvidiaAfxNoise
    L"실내 울림",  // NvidiaAfxEcho
    L"둘 다",  // NvidiaAfxBoth
    L"강도",  // NvidiaAfxIntensity
    L"값을 낮추면 원래 소리가 더 많이 남습니다.",  // NvidiaAfxIntensityHint
    L"그래픽 카드에 모델을 불러오는 중…",  // NvidiaAfxLoading
    L"NVIDIA 그래픽 카드에서 실행됩니다.",  // NvidiaAfxReady
    L"모델을 불러오지 못해 소리가 처리되지 않고 그대로 출력됩니다. 이 그래픽 카드용 NVIDIA Audio Effects 재배포 가능 패키지를 설치하세요. 로그를 켜면 원인이 기록됩니다.",  // NvidiaAfxFailed
    L"팝업 표시",  // ShowPopups
    L"밸런스, 볼륨, 짧은 알림을 화면 모서리에 표시합니다.",  // ShowPopupsHint
    L"표시할 모서리",  // PopupCorner
    L"노브 사용 시(ChatMix 모드)",  // KnobPopup
    L"GameDAC 또는 베이스 스테이션의 노브를 돌리면 밸런스를 표시합니다.",  // KnobPopupHint
    L"팝업이 꺼져 있어도 표시합니다.",  // BatteryAlertHint
    L"이 게임용",  // PresetsForGame
    L"입력하여 검색…",  // MenuSearchHint
    L"검색 결과 없음",  // MenuNoMatches
    L"저장까지",  // EqSavingIn
    L"완료",  // EqSaved
    L"노이즈 캔슬링 켜짐",  // NoiseCancellingOn
    L"주변음 허용 켜짐",  // TransparencyOn
    L"소음 제어 꺼짐",  // NoiseControlOff
    L"소음 제어 변경 시",  // NoisePopup
    L"헤드셋 버튼으로 모드를 바꾸면 표시합니다.",  // NoisePopupHint
    L"베이스 스테이션 화면에 소음 제어 표시",  // NoiseScreen
    L"SteelSeries GG가 종료되어 있을 때 헤드셋 버튼으로 모드를 바꾸면 베이스 스테이션 화면에 새 모드를 잠시 표시합니다.",  // NoiseScreenHint
    L"휴대폰 등 Bluetooth로 재생되는 소리에 적용됩니다.",  // BluetoothEqHint
    L"헤드셋 마이크로 들어오는 목소리를 헤드셋 자체에서 조절합니다. 가상 케이블이 필요 없고 지연도 늘어나지 않습니다.",  // MicEqHint
    L"ChatMix에서 제외(앱의 볼륨은 그대로 유지)",  // TipLeaveOutOfChatMix
    L"ChatMix 제외",  // OutOfChatMix
    L"AUX",  // Aux
    L"이 그룹의 앱은 ChatMix의 영향을 받지 않습니다. 볼륨은 믹서의 AUX 슬라이더로 조절합니다.",  // GroupAuxHint
    L"AUX 그룹",  // AuxGroupToggle
    L"SteelSeries Sonar의 Aux처럼 미디어와 비슷한 두 번째 그룹입니다. 이 그룹의 앱은 ChatMix의 영향을 받지 않고 별도의 볼륨을 사용합니다. 가상 장치 모드에서는 AUX 전용 가상 장치가 필요합니다.",  // AuxGroupHint
    L"없음 · AUX를 게임과 함께 재생",  // RoutingAuxNone
    L"AUX 장치",  // RoutingAuxDevice
    L"AUX에는 미디어와 별도로 전용 가상 케이블을 사용합니다. 선택은 자유입니다. ChatMix는 이 볼륨을 바꾸지 않으며, Windows의 해당 장치 볼륨으로 조절합니다. 마이크가 출력되는 케이블은 선택하지 마세요. 선택하지 않으면 AUX는 게임과 함께 재생됩니다.",  // RoutingAuxHint
    L"AUX 이퀄라이저",  // ProfileAuxEq
    L"AUX 음소거",  // MuteAux
    L"AUX 음소거됨",  // AuxMuted
    L"AUX 음소거 해제됨",  // AuxUnmuted
    L"설정을 앱 폴더에 보관",  // PortableMode
    L"휴대용 모드: 설정, 프리셋, 플러그인 상태를 %APPDATA% 대신 OpenChatMix.exe 폴더에 저장하여 함께 옮길 수 있습니다. 전환하면 데이터를 옮기고 OpenChatMix를 다시 시작합니다.",  // PortableModeHint
    L"설정을 옮길 수 없습니다. Program Files처럼 앱 폴더가 읽기 전용일 수 있습니다. OpenChatMix.exe를 쓰기 가능한 폴더로 옮기세요.",  // PortableFailed
    L"헤드셋 자체 장치",  // RoutingOwnDevice
    L"이 헤드셋에는 자체 게임 및 채팅 장치가 있어 가상 장치는 선택 사항입니다. 가상 장치가 없으면 채널이 헤드셋에서 바로 재생되며 이퀄라이저와 플러그인은 사용할 수 없습니다.",  // RoutingOwnDeviceHint
    L"이퀄라이저는 가상 장치가 있는 채널과 처리된 마이크에서 작동합니다.",  // EqNeedsDevice
    L"조명",  // Lighting
    L"이어컵 조명",  // EarcupLights
    L"왼쪽 이어컵",  // LeftEarcup
    L"오른쪽 이어컵",  // RightEarcup
    L"마이크 켜짐",  // MicUnmutedLed
    L"마이크 음소거됨",  // MicMutedLed
    L"저장 대상",  // SoundDeviceLabel
    L"이퀄라이저와 플러그인은 헤드셋과 스피커마다 따로 저장됩니다. 처음 사용하는 장치는 둘 다 없는 상태로 시작합니다.",  // OutputSoundHint
    L"노이즈 억제, 이퀄라이저, 컴프레서, 플러그인 등의 처리 설정은 마이크마다 따로 저장됩니다.",  // MicSoundHint
    L"장치",  // DevicesTitle
    L"마이크",  // MicrophonesTab
    L"마이크 연결이 끊기면 전환",  // MicSwitchOnLoss
    L"아래 목록에서 연결된 마이크 중 가장 위에 있는 마이크로 전환됩니다.",  // MicSwitchOnLossHint
    L"다시 연결된 마이크로 돌아가기",  // MicReturnToPreferred
    L"목록의 맨 위 마이크가 다시 연결되면 그 마이크로 돌아갑니다.",  // MicReturnToPreferredHint
    L"연결이 끊긴 마이크와 사용 안 함으로 설정된 마이크는 여기에 표시되지 않으며 가상 케이블은 제외됩니다. 전환한 마이크는 Windows 기본값이 되고(가상 케이블이 기본값인 경우 제외), 마이크 처리에서 특정 마이크를 입력으로 선택했다면 그 입력도 함께 바뀝니다. 마이크를 클릭하면 바로 사용합니다. '다음 마이크' 단축키는 이 순서를 따릅니다.",  // MicPriorityHint
    L"연결이 끊겨 전환할 때와 '다음 마이크' 단축키를 사용할 때 이 마이크들을 건너뜁니다. 클릭하면 계속 사용할 수 있습니다.",  // MicNeverSwitchToHint
    L"연결된 마이크가 모두 '전환 제외'에 있습니다.",  // AllMicsExcluded
    L"마이크를 찾을 수 없음",  // NoMicrophones
    L"PC 절전 모드 허용",  // AllowSleep
    L"오디오 스트림이 열려 있으면 Windows가 절전 모드로 전환되지 않는데, 가상 장치 모드와 마이크 처리는 스트림을 계속 열어 둡니다. 이 옵션을 켜면 가상 장치로 재생하거나 케이블을 녹음하는 앱이 없어진 지 1분 후에 스트림을 닫고, 그런 앱이 생기면 다시 엽니다. 이때 소리의 맨 앞부분이 잘릴 수 있습니다.",  // AllowSleepHint
    L"일시 중지됨: 가상 장치로 재생하는 앱 없음",  // RoutingPaused
    L"일시 중지됨: 케이블을 녹음하는 앱 없음",  // MicPaused
    L"장치",  // ProfileDevice
    L"모든 장치",  // AllDevices
    L"이 프로필에 자체 설정이 없는 모든 헤드셋과 스피커에 적용됩니다.",  // ProfileAllDevicesHint
    L"아래에서 설정을 변경할 때까지 모든 장치용 설정을 사용합니다.",  // ProfileInheritsHint
    L"이 장치를 사용하는 동안 적용됩니다. 게임 중에 다른 장치로 전환하면 그 장치의 프리셋이 대신 적용됩니다.",  // ProfileOwnHint
    L"모든 장치용 설정 사용",  // ProfileUseAllDevices
    L"음소거 표시등",  // MuteLightStyle
    L"계속 켜짐",  // OptSteady
    L"숨쉬기",  // OptBreathing
    L"SteelSeries의 자체 설명을 바탕으로 한 실험적 기능이며 실제 헤드셋에서는 아직 시험하지 않았습니다. 낮은 볼륨에서 시작하세요. OpenChatMix가 실행되는 동안에만 작동하며, 헤드셋이 연결되거나 켜질 때마다 다시 설정됩니다.",  // EqChipHint
    L"착용 감지",  // InEarDetection
    L"서라운드 사운드",  // SurroundSound
    L"케이스",  // CaseBattery
    L"이퀄라이저 프리셋",  // EqualizerPreset
    L"Windows 기본값과 동일",  // SameAsWindowsDefault
    L"출력과 같은 장치에서 재생합니다. 끄면 이 채널에 전용 장치를 원하는 순서로 지정할 수 있습니다.",  // ChannelFollowHint
    L"Windows 기본 장치에서 재생합니다. 끄면 이 그룹에 전용 장치를 원하는 순서로 지정할 수 있습니다.",  // GroupFollowHint
    L"여기에서 연결되어 있고 켜져 있는 첫 번째 장치에서 재생하며, 그 장치의 연결이 끊기거나 헤드셋이 꺼지면 다음 장치로 넘어갑니다. 장치를 클릭하면 맨 위로 이동하고, 끌어서 순서를 바꿀 수도 있습니다. 연결되지 않은 장치는 표시되지 않습니다.",  // ChannelPriorityHint
    L"연결된 장치가 모두 '재생 제외'에 있습니다.",  // AllChannelDevicesExcluded
    L"재생 제외",  // NeverPlaysOn
    L"이 장치들은 건너뜁니다. 목록에 다른 장치가 남아 있지 않으면 채널은 출력에서 재생됩니다.",  // ChannelExcludedHint
    L"이 장치들은 건너뜁니다. 목록에 다른 장치가 남아 있지 않으면 그룹은 Windows 기본 장치에서 재생됩니다.",  // GroupExcludedHint
    L"여기서 재생하지 않기",  // TipNeverPlayHere
    L"여기서 다시 재생",  // TipPlayHereAgain
    L"헤드셋이 꺼져 있을 때 동글 표시등 깜박이기",  // DongleLightBlink
    L"자체 화면이 있는 애드온이 실행되는 동안에는 애니메이션 대신 그 화면이 표시됩니다.",  // IdleAddOnHint
    L"불러오는 중…",  // AddOnLoading
    L"검색 중…",  // AddOnSearching
    L"애드온이 응답하지 않았습니다.",  // AddOnNoAnswer
    L"소리 재생 중에도 표시",  // IdleWhileSound
    L"소리가 나도 화면 보호기를 표시합니다. 비주얼라이저가 켜져 있으면 재생 중에는 비주얼라이저가 먼저 표시됩니다.",  // IdleWhileSoundHint
    L"OLED 번인을 막기 위해 소리가 재생되는 동안에도 헤드셋 디스플레이에 표시됩니다. 디스플레이 옆의 노브를 조작하거나 OpenChatMix에서 설정을 바꾸면 평소 화면으로 돌아가고, 대기 시간이 지나면 다시 표시됩니다.",  // IdleHintWhileSound
    L"버튼을 한 번 누를 때",  // NoiseButton
    L"ANC 켜기/끄기",  // NoiseButtonHeadset
    L"주변음 허용 켜기/끄기",  // NoiseButtonTransparency
    L"동작 없음",  // NoiseButtonNothing
    L"OpenChatMix가 실행되는 동안에만 작동하는 실험적 기능입니다. 버튼을 눌러 ANC가 켜지면 바로 모드를 바꾸므로 ANC가 잠깐 켜집니다. ANC가 켜져 있을 때 누르면 기존처럼 꺼집니다. 헤드셋이 이를 베이스 스테이션 메뉴에서 끈 것과 똑같이 알리기 때문입니다. 두 번 누르기와 메뉴는 이전과 같이 작동합니다.",  // NoiseButtonHint
    L"게임 볼륨 높이기",  // GameLouder
    L"게임 볼륨 낮추기",  // GameQuieter
    L"채팅 볼륨 높이기",  // ChatLouder
    L"채팅 볼륨 낮추기",  // ChatQuieter
    L"미디어 볼륨 높이기",  // MediaLouder
    L"미디어 볼륨 낮추기",  // MediaQuieter
    L"AUX 볼륨 높이기",  // AuxLouder
    L"AUX 볼륨 낮추기",  // AuxQuieter
    L"볼륨",  // VolumeHotkeys
    L"한 번 누를 때마다 볼륨이 5%씩 바뀝니다. 미디어와 AUX는 해당 그룹이 켜져 있을 때 표시됩니다.",  // VolumeHotkeysHint
    L"마이크 볼륨 높이기",  // MicLouder
    L"마이크 볼륨 낮추기",  // MicQuieter
    L"패널 아이콘",  // PanelIcon
    L"알림 영역 아이콘과 동일",  // PanelIconLikeTray
    L"밸런스가 균등하면 패널 위쪽의 아이콘이 알림 영역 아이콘과 같은 모양이 됩니다. 다른 모양을 선택하려면 끄세요.",  // PanelIconLikeTrayHint
    L"Android",  // BatteryAndroid
    L"Android처럼 충전 중에는 녹색, 20% 이하에서는 빨간색으로 표시됩니다.",  // PanelBatteryAndroidHint
    L"위에서 선택한 배터리 색으로 표시됩니다. 충전 중에는 테마에 맞춘 부드러운 녹색, 20% 이하에서는 빨간색이 됩니다.",  // PanelBatteryThemeHint
    L"이 헤드셋에서는 ChatMix 다이얼로 밸런스를 조절합니다. 채팅 앱은 헤드셋의 채팅 장치에서, 나머지 앱은 게임 장치에서 재생됩니다. 대신 OpenChatMix에서 조절하려면 설정 → 오디오에서 켜세요.",  // BalanceOnHeadset
    L"창으로 열기",  // TipOpenWindow
    L"패널로 돌아가기",  // TipDockPanel
    L"최소화",  // TipMinimize
    L"최대화",  // TipMaximize
    L"이전 크기로 복원",  // TipRestore
    L"닫기",  // TipClose
    L"패널 열기",  // TrayOpenPanel
    L"알림 영역에서 열기",  // OpenFromTray
    L"마지막 사용",  // OpenLast
    L"패널",  // OpenPanel
    L"창",  // OpenWindow
    L"알림 영역 아이콘을 클릭하면 열리는 화면입니다. 다른 하나는 아이콘 메뉴와 위쪽 버튼에서 열 수 있습니다.",  // OpenFromTrayHint
    L"OpenChatMix에서 밸런스 조절",  // BalanceInApp
    L"OpenChatMix는 이 헤드셋의 ChatMix 다이얼을 읽을 수 없습니다. 이 옵션을 켜면 다른 헤드폰처럼 슬라이더와 단축키로 게임과 채팅의 밸런스를 조절합니다. 다이얼은 가운데에 두세요.",  // BalanceInAppHint
    L"Ko-fi에서 후원",  // SupportKofi
    L"밴드",  // EqBands
    L"기본",  // SectionBasics
    L"도움말",  // SectionHelp
    L"스타일",  // SectionStyle
    L"작업",  // SectionActions
    L"팝업",  // SectionPopups
    L"듣기",  // SectionListening
    L"처리",  // SectionProcessing
    L"애드온",  // AddOnSection
    L"여기에 표시할 항목 선택",  // MixerCardsTip
    L"이 열에 표시할 항목이 선택되지 않았습니다.",  // MixerCardsEmpty
    L"알림 영역에 표시",  // TrayIconShown
    L"아이콘이 없어도 단축키와 팝업을 포함해 OpenChatMix는 계속 작동합니다. 열려면 OpenChatMix를 다시 실행하세요.",  // TrayIconShownHint
    L"빠른 작업",  // QuickActions
    L"카드",  // MixerCardsSection
    L"켬",  // OptOn
    L"믹서에 빠른 작업 표시",  // MixerColumn
    L"창이 넓을 때 ChatMix와 그룹 옆에 설정 스위치, 마이크, 장치를 표시합니다.",  // MixerColumnHint
    L"화면 대기 시간",  // ScreenTimeout
    L"대기 시간 후",  // ScreenTimeoutMode
    L"어둡게",  // OptDim
    L"앱 소리",  // SectionAppSound
    L"앱 소리 추가",  // MicAppSound
    L"다른 사람에게 내 목소리와 앱 소리가 함께 들립니다. 마이크 효과는 앱 소리에 적용되지 않습니다. Discord의 노이즈 억제는 음악을 노이즈로 처리하므로 끄세요.",  // MicAppSoundHint
    L"앱",  // MicAppSource
    L"상대방에게 들리는 볼륨",  // MicAppLevel
    L"내가 말할 때 줄이기",  // MicAppDuck
    L"마이크에 앱 소리 추가",  // MicAppToggle
    L"이 Windows에서는 앱 하나만 따로 녹음할 수 없습니다. Windows 10 버전 2004 이상이 필요합니다.",  // MicAppUnavailable
    L"OLED 번인을 막기 위해 소리가 재생되지 않는 동안 헤드셋 디스플레이에 표시됩니다. 소리가 재생되거나 OpenChatMix에서 설정을 바꾸면 평소 화면으로 돌아가지만, 노브로는 돌아가지 않습니다.",  // IdleHintSilentKnob
    L"OLED 번인을 막기 위해 소리가 재생되는 동안에도 헤드셋 디스플레이에 표시됩니다. OpenChatMix에서 설정을 바꾸거나 화면 보호기 단축키를 누르면 평소 화면으로 돌아가고, 대기 시간이 지나면 다시 표시됩니다. 노브로는 돌아가지 않습니다.",  // IdleHintWhileSoundSilentKnob
    L"‘별’이나 빠른 GIF처럼 화면이 빠르게 바뀌는 동안에는 베이스 스테이션이 자체 노브와 버튼에 반응하지 않습니다. 헤드셋의 조작 버튼은 계속 작동합니다.",  // IdleFastHint
    L"소리에 따라 움직이는 막대가 이퀄라이저처럼 헤드셋 디스플레이 전체를 채웁니다. 그동안 베이스 스테이션은 자체 노브와 버튼에 반응하지 않지만, 헤드셋의 조작 버튼은 계속 작동합니다. Discord 메시지 같은 애드온 화면은 그 위에 표시됩니다.",  // VisualizerHintSilentKnob
    L"베이스 스테이션 자체의 대기 시간이며, 소리가 재생되는 동안에도 줄어듭니다. OpenChatMix의 화면 보호기가 표시되는 동안에는 베이스 스테이션의 화면 보호기가 시작되지 않습니다. ‘시작 대기 시간’이 ‘화면 대기 시간’보다 길면 베이스 스테이션이 먼저 동작합니다.",  // ScreenTimeoutHint
    L"SteelSeries GG가 Windows에 설치하는 DTS 효과를 켜고 끄며, 베이스 스테이션의 아이콘도 함께 바뀝니다. GG는 닫아 두어도 됩니다. 이 효과가 없으면 아이콘만 바뀝니다.",  // SurroundHint
    L"서라운드 프로필",  // SurroundProfile
    L"스테레오 프로필",  // StereoProfile
    L"저음 강화",  // BassEnhancement
    L"대화 강화",  // DialogueEnhancement
    L"스튜디오",  // OptStudio
    L"시네마",  // OptCinema
    L"기본값",  // OptDefault
    L"작은 방",  // OptSmallRoom
    L"큰 방",  // OptLargeRoom
    L"실험적 기능이며 아직 헤드셋에서 시험해 보지 않았습니다. 서라운드 프로필은 5.1 및 7.1 사운드에, 스테레오 프로필은 2채널 사운드에 적용됩니다. 아무것도 선택하지 않은 항목은 GG에서 선택한 값이 유지됩니다. OpenChatMix는 그 값을 읽을 수 없습니다.",  // DtsHint
};
static_assert(IsComplete(kKorean), "every Text needs a translation");

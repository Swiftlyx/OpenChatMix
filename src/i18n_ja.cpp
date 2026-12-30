#include "i18n_tables.h"

// Japanese.
constexpr TextTable kJapanese = {
    L"ヘッドセットなし",  // NoHeadset
    L"ヘッドセットなし · ホットキーのみ",  // NoHeadsetStatus
    L"ダイヤル: ChatMix",  // DialChatMix
    L"ダイヤル: 音量",  // DialVolume
    L"SteelSeries GG が実行中 — 終了してください",  // GgRunning
    L"ゲーム",  // Game
    L"チャット",  // Chat
    L"メディア",  // Media
    L"追加",  // Add
    L"音を再生したアプリがここに表示されます。それ以外のアプリは手動で追加できます。",  // AppsEmpty
    L"停止中",  // NotRunning
    L"アプリを追加",  // AddApp
    L"アプリを検索",  // SearchApps
    L"追加先",  // AddTo
    L".exe を参照",  // BrowseExe
    L"アプリの選択",  // BrowseTitle
    L"アプリケーション",  // BrowseFilter
    L"実行中のアプリはありません",  // NoRunningApps
    L"見つかりません",  // NothingFound
    L"設定",  // Settings
    L"ホットキー",  // Hotkeys
    L"ゲーム寄りにする",  // MoreGame
    L"チャット寄りにする",  // MoreChat
    L"均等",  // Balanced
    L"均等",  // BalancedSuffix
    L"未設定",  // NotAssigned
    L"キーを押す",  // PressKeys
    L"変更するにはホットキーをクリックします。キーボードの音量ノブなど、単独のキーも使えます。その場合、そのキーは他のアプリに届かなくなります。",  // HotkeyHintIdle
    L"Esc でキャンセル · Backspace でクリア",  // HotkeyHintRecording
    L"赤いホットキーは他のアプリが使用中です",  // HotkeyTaken
    L"ホットキーは「設定」で変更",  // HotkeysInSettings
    L"全般",  // General
    L"言語",  // LanguageLabel
    L"Windows の起動時に開始",  // StartWithWindows
    L"ホットキーの操作時",  // ShowPopup
    L"OpenChatMix を終了",  // Quit
    L"どのヘッドセットやスピーカーでも使えます。バランスは既定の出力に適用され、ホットキーまたはマウスホイールで操作します。ChatMix ダイヤルと本体設定は、Arctis Nova Pro Wired と Wireless、Nova 7、7X、7 Gen 2、Nova Elite、Arctis 7+、Nova 5X、Arctis 7 に対応しています。",  // SupportFooter
    L"開く",  // TrayOpen
    L"設定",  // TraySettings
    L"ヘッドセットに再接続",  // TrayReconnect
    L"終了",  // TrayExit
    L"ヘッドセット",  // HeadsetPage
    L"イコライザー",  // Equalizer
    L"カスタム",  // EqCustom
    L"リセット",  // EqReset
    L"このプリセットはヘッドセットに保存されています。カーブを編集するには「カスタム」を選んでください。",  // EqPresetActive
    L"マイク",  // Microphone
    L"マイク音量",  // MicVolume
    L"サイドトーン",  // Sidetone
    L"ミュート LED の明るさ",  // MicLed
    L"サウンド",  // Sound
    L"ゲイン",  // Gain
    L"音量リミッター",  // VolumeLimiter
    L"ディスプレイ",  // Display
    L"明るさ",  // Brightness
    L"画面を暗くするまで",  // ScreenDim
    L"電源",  // Power
    L"自動電源オフ",  // AutoOff
    L"ワイヤレス",  // Wireless
    L"2.4 GHz モード",  // WirelessMode
    L"Bluetooth",  // Bluetooth
    L"ヘッドセットと同時にオン",  // BluetoothPowerOn
    L"通話中はゲーム音を下げる",  // BluetoothAutoMute
    L"オフ",  // OptOff
    L"低",  // OptLow
    L"中",  // OptMedium
    L"高",  // OptHigh
    L"なし",  // OptNever
    L"ミュート",  // OptMute
    L"速度",  // OptSpeed
    L"距離",  // OptRange
    L"分",  // MinutesShort
    L"ms",  // MillisecondsShort
    L"バッテリー",  // Battery
    L"充電中",  // Charging
    L"ヘッドセットの電源がオフです",  // HeadsetOff
    L"SteelSeries GG の実行中に警告",  // WarnGg
    L"SteelSeries GG が実行中です",  // GgBalloonTitle
    L"GG は実行中、ヘッドセットを占有します。OpenChatMix を使うには GG を終了してください。",  // GgBalloonText
    L"オーディオルーティング",  // Routing
    L"仮想デバイスモード",  // RoutingMode
    L"アプリの音量を変える代わりに、2 つの仮想オーディオデバイスからゲームとチャットをミックスします。",  // RoutingModeHint
    L"ゲーム用デバイス",  // RoutingGame
    L"チャット用デバイス",  // RoutingChat
    L"出力",  // RoutingOutput
    L"未選択",  // NotSelected
    L"ヘッドセット（自動）",  // AutomaticHeadset
    L"動作中",  // RoutingRunning
    L"ゲームとチャットのデバイス、および出力を選択してください",  // RoutingNeedsDevices
    L"チャンネルごとに別々のデバイスが必要です。他のチャンネルのデバイスには出力できません",  // RoutingSameDevice
    L"選択したデバイスを使用できません",  // RoutingDeviceMissing
    L"非表示",  // Dismiss
    L"再生デバイスが見つかりません",  // NoPlaybackDevices
    L"保存",  // EqSave
    L"インポート",  // EqImport
    L"フォルダー",  // EqFolder
    L"マイプリセット",  // MyPresets
    L"イコライザープリセット",  // PresetFilter
    L"イコライザープリセットの保存",  // SavePresetTitle
    L"イコライザープリセットのインポート",  // ImportPresetTitle
    L"マイプリセット",  // DefaultPresetName
    L"スクリーンセーバー",  // IdleScreen
    L"アニメーション",  // IdleAnimation
    L"星",  // IdleStars
    L"時計",  // IdleClock
    L"ライフゲーム",  // IdleLife
    L"画面オフ",  // IdleBlank
    L"画像または GIF",  // IdleImage
    L"開始までの時間",  // IdleDelay
    L"秒",  // SecondsShort
    L"ファイル",  // IdleFile
    L"選択",  // IdleChoose
    L"画像または GIF の選択",  // IdleImageTitle
    L"画像",  // ImageFilter
    L"OLED の焼き付きを防ぐため、音が鳴っていない間、ヘッドセットのディスプレイに表示します。音が鳴るか、ディスプレイ横のノブを操作すると通常の画面に戻ります。",  // IdleHint
    L"現在表示中",  // IdleShowing
    L"モードに合わせてデバイスを切り替え",  // RoutingManage
    L"モードの動作中はゲームとチャットのデバイスを有効にして Windows の既定に設定し、モードの停止時や OpenChatMix の終了時に無効に戻します。",  // RoutingManageHint
    L"下から仮想オーディオケーブルを 2 つ選んでください。一般的なものは自動で選択されます。",  // RoutingNoCables
    L"Windows でデバイスを切り替えられませんでした",  // RoutingManageFailed
    L"ミキサー",  // Mixer
    L"グループ",  // Groups
    L"アプリはまだありません",  // GroupEmpty
    L"ここのアプリはバランスのゲーム側に従います。どのグループにもないアプリもここに入ります。削除したアプリは、もう一度追加するまで ChatMix の対象外になります。",  // GroupGameHint
    L"ここのアプリはバランスのチャット側に従います。",  // GroupChatHint
    L"ここのアプリは ChatMix の影響を受けません。音量はミキサーのメディアスライダーで調整します。",  // GroupMediaHint
    L"再生先",  // PlaysOn
    L"イコライザーは、ゲームとチャットが OpenChatMix を通る仮想デバイスモードと、処理済みのマイクで使えます。",  // EqNeedsRouting
    L"オーディオ設定",  // OpenAudioSettings
    L"プリセット",  // Presets
    L"バンド",  // Band
    L"ピーク",  // FilterPeak
    L"ローシェルフ",  // FilterLowShelf
    L"ハイシェルフ",  // FilterHighShelf
    L"ローパス",  // FilterLowPass
    L"ハイパス",  // FilterHighPass
    L"ノッチ",  // FilterNotch
    L"周波数",  // Frequency
    L"ゲイン",  // Level
    L"プリアンプ",  // Preamp
    L"種類",  // FilterType
    L"OpenChatMix",  // PresetsBuiltin
    L"SteelSeries GG から",  // PresetsSonar
    L"外観",  // Appearance
    L"テーマ、色、背景",  // AppearanceSummary
    L"オーディオ",  // AudioSection
    L"グループ、仮想デバイス、ダッキング",  // AudioSummary
    L"通知",  // Notifications
    L"ポップアップ、バッテリー、SteelSeries GG",  // NotificationsSummary
    L"アプリプロファイル",  // Profiles
    L"アプリの実行中に適用するバランスとイコライザー",  // ProfilesSummary
    L"テーマ",  // Theme
    L"自動",  // ThemeAuto
    L"ライト",  // ThemeLight
    L"ダーク",  // ThemeDark
    L"コントラスト",  // Contrast
    L"標準",  // ContrastStandard
    L"中",  // ContrastMedium
    L"高",  // ContrastHigh
    L"色",  // Color
    L"Windows のアクセントカラー",  // WindowsColor
    L"カスタムカラー",  // CustomColor
    L"色相",  // Hue
    L"彩度",  // Saturation
    L"HEX コードを入力（例: #3B82F6）",  // HexHint
    L"ゲームの色",  // GameColor
    L"チャットの色",  // ChatColor
    L"ゲームの色に合わせる",  // ChatColorAuto
    L"色は柔らかい色調に保たれ、チャットは常にゲームと異なる色相になるため、両者を簡単に見分けられます。",  // ColorsHint
    L"背景",  // Background
    L"アクリル",  // Acrylic
    L"Mica",  // Mica
    L"単色",  // Solid
    L"アニメーションを減らす",  // ReduceMotion
    L"通知領域のアイコン",  // TrayIcon
    L"カラー",  // TrayColor
    L"モノクロ",  // TrayMono
    L"メディアグループ",  // MediaGroupToggle
    L"メディアのアプリは ChatMix の影響を受けず、専用の音量を持ちます。仮想デバイスモードでは、メディア専用の仮想デバイスが必要です。",  // MediaGroupHint
    L"アプリを各デバイスに振り分け",  // AutoRoute
    L"チャットアプリはチャット用デバイスで、その他のアプリはゲーム用デバイスで再生します。再起動するまで切り替わらないアプリもあります。",  // AutoRouteHint
    L"チャット中はゲーム音を下げる",  // Ducking
    L"チャットの音が鳴っている間、ゲーム側の音量を下げます。",  // DuckingHint
    L"下げる量",  // DuckingAmount
    L"ヘッドセットのダイヤル操作時",  // DialPopup
    L"ヘッドセットの ChatMix ダイヤルを回すとバランスを表示します。",  // DialPopupHint
    L"バッテリー低下の警告",  // BatteryAlert
    L"警告する残量",  // BatteryThreshold
    L"バッテリー残量低下",  // BatteryLowTitle
    L"早めに充電してください",  // BatteryLowText
    L"チャットをミュート",  // MuteChat
    L"チャット: ミュート中",  // ChatMuted
    L"チャット: ミュート解除",  // ChatUnmuted
    L"ゲームを追加",  // AddGame
    L"アプリやゲームを追加すると、実行中だけそのバランスとイコライザーが適用され、終了すると元に戻ります。",  // NoProfiles
    L"バランス",  // ProfileBalance
    L"ゲームのイコライザー",  // ProfileGameEq
    L"ヘッドセットのイコライザー",  // ProfileHeadsetEq
    L"変更なし",  // Unchanged
    L"プロファイルを削除",  // RemoveProfile
    L"イコライザー",  // Equalizers
    L"エフェクト",  // EqEffects
    L"低音ブースト",  // BassBoost
    L"高音ブースト",  // TrebleBoost
    L"声の明瞭度",  // VoiceClarity
    L"スマート音量",  // SmartVolume
    L"大きい音と小さい音の差をならします。",  // SmartVolumeHint
    L"オフ",  // EffectOff
    L"小さめ",  // SmartQuiet
    L"標準",  // SmartBalanced
    L"大きめ",  // SmartLoud
    L"「イコライザー」タブを追加します。ゲーム、チャット、メディアは仮想デバイスモードで、マイクは常に調整できます。",  // EqFeatureHint
    L"プリセットの管理…",  // ManagePresets
    L"ゲーム別プリセット",  // GamePresets
    L"カスタムカーブとして適用されます。未保存のカスタムカーブは、先に「マイプリセット」に保存されます。",  // GamePresetsHint
    L"カスタムカーブのバックアップ",  // CurveBackup
    L"更新",  // Updates
    L"更新を確認",  // CheckUpdates
    L"1 日 1 回、プロジェクトの GitHub リリースを確認します。それ以外の情報は送信しません。",  // CheckUpdatesHint
    L"今すぐ確認",  // UpdateCheckNow
    L"確認中…",  // UpdateChecking
    L"最新の状態です",  // UpdateCurrent
    L"新しいバージョン",  // UpdateAvailable
    L"インストール",  // UpdateInstall
    L"ダウンロード中…",  // UpdateDownloading
    L"更新できませんでした",  // UpdateFailed
    L"確認できませんでした",  // UpdateCheckFailed
    L"ページを開く",  // UpdateOpenPage
    L"新しいバージョンを「設定」からインストールできます。",  // UpdateBalloonText
    L"バージョン",  // VersionLabel
    L"均等時のアイコン",  // TrayBalancedIcon
    L"ホットキー",  // HotkeysOnly
    L"次の出力デバイス",  // NextOutput
    L"出力デバイス",  // OutputDevice
    L"他の出力デバイスはありません",  // NoOtherOutput
    L"マウスホイール",  // WheelControl
    L"キーを押しながらホイールを回します。上でチャット寄り、下でゲーム寄りになり、ホイールをクリックすると均等になります。使うのはこの組み合わせだけなので、Ctrl や Ctrl + Alt とホイールでの拡大縮小はそのまま使えます。",  // WheelControlHint
    L"マイク",  // MicShort
    L"ノイズ抑制、コンプレッサー、イコライザー、プラグイン",  // MicSummary
    L"マイク音声を処理",  // MicProcessing
    L"処理済みのマイク音声は仮想ケーブルに出力されます。Discord、OBS、ゲームでは、CABLE Output などケーブルの反対側をマイクとして選んでください。",  // MicProcessingHint
    L"マイク",  // MicInput
    L"仮想ケーブル",  // MicOutput
    L"Windows の既定",  // MicDefaultInput
    L"自動（CABLE Input）",  // MicAutomaticCable
    L"マイク用の仮想ケーブルがありません。VB-Audio Virtual Cable をインストールするか、ケーブルを選択してください。",  // MicNoCable
    L"レベルを維持",  // MicKeepLevels
    L"Windows や通話アプリはマイクのレベルを勝手に下げることがあります。オンにすると、ケーブルの両端を 100% に、マイクを 100% または音量ホットキーで設定したレベルに保ちます。",  // MicKeepLevelsHint
    L"ノイズ抑制",  // NoiseSuppressionLabel
    L"標準",  // NoiseStandard
    L"強力",  // NoiseStrong
    L"「標準」はファン、キーボード、室内のノイズを取り除きます。「強力」は話していない間のマイクも無音にします。",  // NoiseHint
    L"コンプレッサー",  // CompressorLabel
    L"弱",  // CompressorLight
    L"中",  // CompressorMedium
    L"強",  // CompressorStrong
    L"小さい声を大きく、大きい声を小さくします。",  // CompressorHint
    L"イコライザー",  // MicEqualizer
    L"プラグイン",  // Plugins
    L"VST 2 と VST 3 のエフェクトは、内蔵の処理の後に上から順に実行されます。プラグインをクリックするとウィンドウが開きます。AI ノイズ抑制を使うには、GitHub の OpenChatMix リリースにある DeepFilterNet-OpenChatMix.dll を追加します。NVIDIA RTX カードがある場合は、NVIDIA の Audio Effects 再頒布可能パッケージの NVAudioEffects.dll も使えます。",  // PluginsHint
    L"プラグインを追加",  // AddPlugin
    L"プラグインの選択",  // PluginTitle
    L"プラグイン",  // PluginFilter
    L"読み込めませんでした",  // PluginNotLoaded
    L"出力デバイス",  // OutputDevices
    L"出力とマイクの優先順位、切り替え",  // DevicesSummary
    L"デバイスの切断時に切り替え",  // SwitchOnLoss
    L"下の一覧で接続中の最も上にあるデバイスに切り替わります。",  // SwitchOnLossHint
    L"再接続したデバイスに戻す",  // ReturnToPreferred
    L"一覧の一番上のデバイスが再び接続されると、音声の出力先をそのデバイスに戻します。",  // ReturnToPreferredHint
    L"優先順位",  // Priority
    L"切断中のデバイスと無効なデバイスはここに表示されません。管理するには、まず Windows のサウンド設定（システム → サウンド → すべてのサウンド デバイス）で有効にしてください。仮想ケーブルは除外されます。デバイスをクリックするとすぐに使えます。「次の出力デバイス」ホットキーはこの順序に従います。",  // PriorityHint
    L"遅延",  // AddsLatency
    L"言語、自動起動、バックアップ、ログ、終了",  // GeneralSummary
    L"処理の順序",  // ProcessingOrder
    L"項目をドラッグして、マイク音声を処理する順序を変更します。",  // ProcessingOrderHint
    L"マイクの音を聞く",  // MicMonitor
    L"設定やプラグインを試せるように、処理済みのマイク音声をヘッドホンで再生します。相手にはこれまでどおりケーブル経由の音声だけが聞こえます。",  // MicMonitorHint
    L"接続中のデバイスだけを表示し、仮想ケーブルは表示しません。無効なデバイスを使うには、Windows のサウンド設定で有効にしてください。",  // HiddenDevicesHint
    L"接続中のデバイスだけを表示します。無効なデバイスを使うには、Windows のサウンド設定で有効にしてください。",  // DisabledDevicesHint
    L"配色",  // TrayIconColors
    L"動きを付けずにすぐ切り替えます。スクロールの短い滑りだけは残ります。",  // ReduceMotionHint
    L"レベル",  // MicLevel
    L"話し声のピークは −12 dB 前後が適切です。0 dB を超えると音が割れるため、下回るようにしてください。",  // MicLevelHint
    L"コピー",  // CopySuffix
    L"切り替え対象外",  // NeverSwitchTo
    L"切断時の切り替えと「次の出力デバイス」ホットキーでは、これらのデバイスを飛ばします。クリックすれば使用できます。",  // NeverSwitchToHint
    L"接続中のデバイスはすべて「切り替え対象外」に入っています。",  // AllOutputsExcluded
    L"バランスが均等のとき、アイコンにヘッドセットのバッテリー残量を表示し、充電中は稲妻を付けます。残量を通知しないヘッドセットではバーのままです。",  // TrayBatteryHint
    L"OpenChatMix へようこそ",  // TourWelcomeTitle
    L"どのヘッドセットやスピーカーでも、1 つの操作でゲームとチャットのバランスを調整できます。",  // TourWelcomeText
    L"Ctrl + Alt + ← / → でバランスを動かし、Ctrl + Alt + ↓ で均等に戻します。「設定」→「ホットキー」で変更できます。",  // TourHotkeys
    L"ChatMix ダイヤル付きの SteelSeries ヘッドセットでは、ダイヤルも使えます。",  // TourDial
    L"通知領域のアイコンをクリックするとこのパネルが開きます。アイコンはバランスを示します。",  // TourTray
    L"アプリのグループ分け",  // TourGroupsTitle
    L"ChatMix はゲームかチャットのどちらか一方の音量を下げます。",  // TourGroupsText
    L"他のグループに入れない限り、アプリはゲームに従います。",  // TourGroupsGame
    L"Discord と Xbox のパーティーチャットは最初からチャットに入っています。",  // TourGroupsChat
    L"アプリを追加するには、「ミキサー」ページでグループを開きます。ごみ箱アイコンで取り除けます。",  // TourGroupsAdd
    L"必要なときだけ使う追加機能",  // TourExtrasTitle
    L"OpenChatMix は軽量です。追加機能は最初はオフで、オンにしたときだけメモリを使います。",  // TourExtrasText
    L"メディアグループとイコライザーはオフになっています。「設定」→「オーディオ」でオンにできます。",  // TourExtrasEq
    L"仮想デバイスモードでは、配信や録画用にゲームとチャットを別々のデバイスに分けられます。",  // TourExtrasRouting
    L"マイク処理では、ノイズ抑制、イコライザー、VST プラグインを使えます。",  // TourExtrasMic
    L"自分好みにカスタマイズ",  // TourYoursTitle
    L"見ておきたい設定をいくつか紹介します。",  // TourYoursText
    L"「設定」→「外観」: テーマ、色、均等時に通知領域のアイコンに表示する内容（バッテリーなど）。",  // TourYoursLook
    L"SteelSeries ヘッドセットでは「ヘッドセット」タブが表示され、イコライザーからマイクまで本体の設定を変更できます。",  // TourYoursHeadset
    L"OpenChatMix は Windows の起動時に開始します。この設定の変更やツアーの再表示は「設定」→「全般」で行えます。",  // TourYoursStart
    L"スキップ",  // TourSkip
    L"戻る",  // TourBack
    L"次へ",  // TourNext
    L"はじめる",  // TourDone
    L"ツアーを表示",  // TourShow
    L"OpenChatMix でできることを簡単に紹介します",  // TourShowHint
    L"戻る",  // TipBack
    L"パネルを開いたままにする",  // TipPin
    L"パネルを自動的に隠す",  // TipUnpin
    L"前のバンド",  // TipPreviousBand
    L"次のバンド",  // TipNextBand
    L"プラグインを削除",  // TipRemovePlugin
    L"グループから削除（アプリは再びゲームに従います）",  // TipRemoveFromGroup
    L"このデバイスに自動で切り替えない",  // TipNeverSwitch
    L"このデバイスへの切り替えを再開",  // TipSwitchAgain
    L"名前の変更",  // TipRename
    L"コピーを作成",  // TipCopy
    L"削除（ごみ箱へ移動）",  // TipDelete
    L"バー",  // TipMarkBars
    L"四角",  // TipMarkSquare
    L"リング",  // TipMarkRing
    L"等号",  // TipMarkEquals
    L"ヘッドセットのバッテリー",  // TipMarkBattery
    L"出力と同じ",  // SameAsOutput
    L"なし · メディアはゲームと一緒に再生",  // RoutingMediaNone
    L"仮想デバイス",  // RoutingDevice
    L"再生先",  // RoutingPlaysOn
    L"メディア用デバイス",  // RoutingMediaDevice
    L"チャット、メディア、AUX に入っていないアプリはこのデバイスに出力されます。モードの動作中は既定の出力になるため、タスクバーのスライダーと音量キーで、このデバイスと一緒に再生されるチャンネルを調整できます。",  // RoutingGameHint
    L"チャットグループのアプリはこのデバイスに出力されます。モードの動作中は既定の通信デバイスになるため、通話もここに入ります。ChatMix でゲームとのバランスを調整します。",  // RoutingChatHint
    L"メディアには専用の仮想ケーブル（3 本目の VB-Audio や Virtual Audio Cable など）を使います。選択は任意です。ChatMix では変わらず、Windows 側の音量で調整します。マイクの出力先のケーブルは選ばないでください。選択しない場合、メディアはゲームと一緒に再生されます。",  // RoutingMediaHint
    L"ライン出力",  // LineOut
    L"ライン出力の用途",  // LineOutMode
    L"スピーカー",  // OptSpeakers
    L"配信",  // OptStreaming
    L"配信: メイン音声",  // StreamMain
    L"配信: AUX 入力",  // StreamAux
    L"配信: マイク",  // StreamMic
    L"スクリーンセーバーのオン/オフ",  // StartScreensaver
    L"スクリーンセーバーなし",  // ScreensaverOffTitle
    L"「ヘッドセット」タブで選択してください",  // ScreensaverOffText
    L"ゲームをミュート",  // MuteGame
    L"ゲーム: ミュート中",  // GameMuted
    L"ゲーム: ミュート解除",  // GameUnmuted
    L"仮想オーディオケーブルだけを表示します。チャンネルはケーブルから再生され、ヘッドセットやスピーカーは選べません。無効なケーブルを使うには、Windows のサウンド設定で有効にしてください。",  // ChannelDevicesHint
    L"チャットのイコライザー",  // ProfileChatEq
    L"メディアのイコライザー",  // ProfileMediaEq
    L"ヘッドセットで試す",  // IdleTest
    L"数秒間表示します",  // IdleTestHint
    L"テスト",  // IdleTestButton
    L"メディアをミュート",  // MuteMedia
    L"メディア: ミュート中",  // MediaMuted
    L"メディア: ミュート解除",  // MediaUnmuted
    L"次の SteelSeries GG アプリが画面に表示している間は、そちらを優先します: ",  // IdleGgApps
    L"Bluetooth アイコン",  // IdleBluetoothIcon
    L"ベースステーションの Bluetooth がオンの間、スクリーンセーバーに表示します。デバイスの接続中は点灯、接続待ちの間はゆっくり点滅、ペアリング中は速く点滅します。",  // IdleBluetoothIconHint
    L"左上",  // CornerTopLeft
    L"右上",  // CornerTopRight
    L"左下",  // CornerBottomLeft
    L"右下",  // CornerBottomRight
    L"サードパーティ製アドオン",  // AddOns
    L"GG なしで GameSense プログラムをヘッドセットに表示",  // AddOnsSummary
    L"SteelSeries GG の終了中、SteelSeries GameSense 用のプログラムは OpenChatMix を通じてヘッドセットのディスプレイにメッセージなどを表示できます。OpenChatMix にこれらのプログラムは含まれていません。お持ちのプログラムのファイルを選ぶと、OpenChatMix が起動して送られた内容を表示します。",  // AddOnsHint
    L"SteelSeries GG が実行中のため、これらのプログラムは GG が表示します。通知領域のアイコンから GG を終了すると、アドオンが起動します。",  // AddOnsGgHint
    L"アドオンには、Arctis Nova Pro など画面付きのヘッドセットが必要です。",  // AddOnsNoDisplayHint
    L"ファイルが見つかりません",  // AddOnMissing
    L"実行中",  // AddOnRunning
    L"GG の終了を待っています",  // AddOnsWaitGg
    L"画面付きのヘッドセットが必要です",  // AddOnsNoDisplay
    L"停止中",  // AddOnNotRunning
    L"OpenChatMix と同時に起動",  // AddOnEnabled
    L"SteelSeries GG の終了中に動作し、GG が起動すると停止します。",  // AddOnEnabledHint
    L"プログラムが SteelSeries のディスプレイ用に定義した画面を表示します。",  // AddOnGenericHint
    L"アドオンを削除",  // AddOnRemove
    L"GameSense プログラムの選択",  // AddOnBrowseTitle
    L"マイクミュート中",  // CardMuted
    L"参加しました",  // CardSelfJoined
    L"退出しました",  // CardSelfLeft
    L"チャンネルに参加",  // CardJoins
    L"チャンネルから退出",  // CardLeaves
    L"イベント",  // AddOnEvents
    L"SteelSeries GG と同じように、Discord の各イベントでヘッドセットのディスプレイに表示する内容です。",  // AddOnEventsHint
    L"メッセージ",  // EventMessage
    L"他の人の発話",  // EventVoiceActivity
    L"自分の発話",  // EventYourVoice
    L"自分のマイクのミュート",  // EventMuted
    L"他の人がチャンネルに参加",  // EventUserJoined
    L"他の人がチャンネルから退出",  // EventUserLeft
    L"自分がチャンネルに参加",  // EventYouJoined
    L"自分がチャンネルから退出",  // EventYouLeft
    L"画面に表示",  // AddOnShowEvent
    L"繰り返し",  // AddOnRepeat
    L"1 回",  // RepeatOnce
    L"複数回",  // RepeatTimes
    L"継続中",  // RepeatWhileOn
    L"下の項目を順番に表示してから、通常の画面に戻ります。",  // RepeatHint
    L"イベントが続いている間、下の項目を順番に表示します。",  // RepeatWhileOnHint
    L"回数",  // AddOnTimes
    L"表示項目",  // AddOnDisplays
    L"それぞれの表示時間に従って順番に表示します。ドラッグして並べ替えられます。",  // AddOnDisplaysHint
    L"項目",  // AddOnDisplay
    L"項目を追加",  // AddOnAddDisplay
    L"ヘッドセットに表示",  // AddOnPreview
    L"アドオンの実行中に、サンプルの名前とテキストで表示します。",  // AddOnPreviewHint
    L"既定値に戻す",  // AddOnReset
    L"表示内容",  // AddOnDisplayKind
    L"テキスト",  // AddOnKindText
    L"画像",  // AddOnKindImage
    L"表示時間",  // AddOnLength
    L"アイコン",  // AddOnIcon
    L"文字",  // AddOnWords
    L"見出しはアイコンの横に太字で、本文はその下に表示されます。フィールドを追加すると、イベントの内容が入ります。",  // AddOnFieldsHint
    L"見出し",  // AddOnHeading
    L"本文",  // AddOnText
    L"タイトル",  // FieldTitle
    L"メッセージ",  // FieldMessage
    L"ユーザー",  // FieldUser
    L"チャンネル",  // FieldChannel
    L"画像ファイル",  // AddOnImageFile
    L"画像または GIF を白黒で画面全体に表示します。",  // AddOnImageHint
    L"項目を削除",  // AddOnRemoveDisplay
    L"Alex (#一般)",  // PreviewTitle
    L"メッセージはこのように表示されます。",  // PreviewMessage
    L"Alex",  // PreviewUser
    L"一般",  // PreviewChannel
    L"ビジュアライザー",  // Visualizer
    L"再生中に表示",  // VisualizerShow
    L"音に合わせて動くバーを、イコライザーのようにヘッドセットのディスプレイ全体に表示します。ノブを回すと通常の画面が少しの間表示されます。Discord のメッセージなど、アドオンの画面は手前に表示されます。",  // VisualizerHint
    L"表示する対象",  // VisualizerFor
    L"音楽と動画",  // VisualizerMedia
    L"すべての音",  // VisualizerSound
    L"音楽プレーヤーやブラウザーの YouTube など、Windows のメディアコントロールに再生中と表示されるアプリがある間に表示します。バーはそのアプリの音だけに反応し、Discord やゲームの音は含みません。",  // VisualizerMediaHint
    L"ゲームや通話も含め、ヘッドセットで音が鳴っている間はいつでも表示します。",  // VisualizerSoundHint
    L"2.4 GHz",  // Link24Ghz
    L"3.5 mm",  // LinkJack
    L"バッテリーの色",  // BatteryColor
    L"テーマ",  // BatteryByTheme
    L"残量",  // BatteryByCharge
    L"バッテリーをテーマのアクセントカラーで表示します。",  // BatteryThemeHint
    L"満充電の緑から残量なしの赤まで変化します。",  // BatteryChargeHint
    L"バックアップ",  // SettingsBackup
    L"エクスポート",  // SettingsExport
    L"インポート",  // SettingsImport
    L"設定、プリセット、プラグインを 1 つの ZIP ファイルにまとめます。インポートすると OpenChatMix が再起動し、現在の設定は Backups に保存されます。",  // SettingsTransferHint
    L"設定のエクスポート",  // SettingsExportTitle
    L"設定のインポート",  // SettingsImportTitle
    L"OpenChatMix の設定",  // SettingsFilter
    L"保存しました:",  // SettingsExported
    L"ファイルを保存できませんでした。",  // SettingsExportFailed
    L"このファイルに OpenChatMix の設定は含まれていません。",  // SettingsImportFailed
    L"次のマイク",  // NextMicrophone
    L"他のマイクはありません",  // NoOtherMicrophone
    L"マイク処理はオフです",  // MicProcessingOff
    L"このヘッドセットでは実験的な機能です。音が変わらない場合は、GitHub で報告してください。",  // EqExperimental
    L"ノイズ低減の上限",  // DeepFilterReduction
    L"値を下げると部屋の音が少し残り、より自然に聞こえます。「制限なし」では可能な限りノイズを取り除きます。DeepFilterNet により約 30 ms の遅延が加わります。",  // DeepFilterReductionHint
    L"制限なし",  // DeepFilterUnlimited
    L"ポストフィルター",  // DeepFilterPostFilter
    L"言葉の間に残るノイズをさらに少し取り除きます。声がわずかに細く聞こえることがあります。",  // DeepFilterPostFilterHint
    L"Windows の既定",  // WindowsDefaultOutput
    L"仮想ケーブルなしで、グループごとに別々のデバイスで再生できます。たとえば、ゲームとチャットはヘッドセット、メディアはスピーカーに設定できます。Windows がグループのアプリを各デバイスに送り、ゲームとチャットのバランスは引き続き ChatMix で調整します。",  // GroupOutputsHint
    L"VST 2 と VST 3 のエフェクトは、このチャンネルの音量調整の前に上から順に実行されます。プラグインをクリックするとウィンドウが開きます。",  // ChannelPluginsHint
    L"相手の声からノイズを取り除くには、GitHub の OpenChatMix リリースにある DeepFilterNet-OpenChatMix.dll を追加してください。",  // ChatPluginsHint
    L"プラグインの遅延",  // PluginsLatency
    L"値を下げると部屋の音が少し残り、より自然に聞こえます。「制限なし」では可能な限りノイズを取り除きます。チャンネルでは DeepFilterNet が左右をミックスした音を処理し、約 40 ms の遅延が加わります。",  // DeepFilterChannelHint
    L"サイドトーン（ブームマイク）",  // SidetoneBoomMic
    L"サイドトーン（内蔵マイク）",  // SidetoneOnEarMic
    L"ノイズコントロール",  // NoiseControl
    L"ノイズキャンセリングのレベル",  // NoiseCancellingLevel
    L"外音取り込みのレベル",  // TransparencyLevel
    L"ホーム画面",  // HomeScreen
    L"外音取り込み",  // OptTransparency
    L"ANC",  // OptNoiseCancelling
    L"詳細",  // OptDetailed
    L"シンプル",  // OptSimple
    L"このヘッドセットの設定は実験的な機能です。プロトコルの資料に基づいており、実機ではまだ確認されていません。適用されない設定があれば、GitHub で報告してください。",  // HeadsetExperimental
    L"モード",  // NoiseMode
    L"診断",  // LogSection
    L"ログを記録",  // LogEnabled
    L"GitHub での不具合報告用に、ヘッドセットからの情報とエラーを OpenChatMix.log に記録します。デバイス名やアプリ名が含まれることがあります。使い終わったらオフにしてください。",  // LogHint
    L"ログフォルダーを開く",  // LogFolder
    L"ノブの操作時（音量モード）",  // VolumePopup
    L"GameDAC またはベースステーションのノブを回すと、ヘッドセットの音量を表示します。",  // VolumePopupHint
    L"ヘッドセットの音量",  // HeadsetVolume
    L"予備",  // SpareBattery
    L"エフェクト",  // NvidiaAfxEffect
    L"ノイズ",  // NvidiaAfxNoise
    L"部屋の反響",  // NvidiaAfxEcho
    L"両方",  // NvidiaAfxBoth
    L"強さ",  // NvidiaAfxIntensity
    L"値を下げると元の音がより多く残ります。",  // NvidiaAfxIntensityHint
    L"グラフィックスカードにモデルを読み込み中…",  // NvidiaAfxLoading
    L"NVIDIA グラフィックスカードで動作しています。",  // NvidiaAfxReady
    L"モデルを読み込めなかったため、音声は未処理のまま出力されます。このグラフィックスカード用の NVIDIA Audio Effects 再頒布可能パッケージをインストールしてください。ログをオンにすると原因が記録されます。",  // NvidiaAfxFailed
    L"ポップアップを表示",  // ShowPopups
    L"バランス、音量、短いお知らせを画面の隅に表示します。",  // ShowPopupsHint
    L"表示する隅",  // PopupCorner
    L"ノブの操作時（ChatMix モード）",  // KnobPopup
    L"GameDAC またはベースステーションのノブを回すと、バランスを表示します。",  // KnobPopupHint
    L"ポップアップがオフのときも表示します。",  // BatteryAlertHint
    L"このゲーム用",  // PresetsForGame
    L"入力して検索…",  // MenuSearchHint
    L"見つかりません",  // MenuNoMatches
    L"保存まで",  // EqSavingIn
    L"完了",  // EqSaved
    L"ノイズキャンセリング: オン",  // NoiseCancellingOn
    L"外音取り込み: オン",  // TransparencyOn
    L"ノイズコントロール: オフ",  // NoiseControlOff
    L"ノイズコントロールの変更時",  // NoisePopup
    L"ヘッドセットのボタンでモードを変更したときに表示します。",  // NoisePopupHint
    L"ベースステーションにノイズコントロールを表示",  // NoiseScreen
    L"SteelSeries GG の終了中、ヘッドセットのボタンでモードを変更すると、ベースステーションの画面に新しいモードを少しの間表示します。",  // NoiseScreenHint
    L"スマートフォンなど、Bluetooth 経由の音声に適用されます。",  // BluetoothEqHint
    L"ヘッドセットのマイクの声を本体側で調整します。仮想ケーブルは不要で、遅延も増えません。",  // MicEqHint
    L"ChatMix の対象外にする（アプリの音量は変わりません）",  // TipLeaveOutOfChatMix
    L"ChatMix 対象外",  // OutOfChatMix
    L"AUX",  // Aux
    L"ここのアプリは ChatMix の影響を受けません。音量はミキサーの AUX スライダーで調整します。",  // GroupAuxHint
    L"AUX グループ",  // AuxGroupToggle
    L"SteelSeries Sonar の Aux と同じ、メディアに似た 2 つ目のグループです。アプリは ChatMix の影響を受けず、専用の音量を持ちます。仮想デバイスモードでは、AUX 専用の仮想デバイスが必要です。",  // AuxGroupHint
    L"なし · AUX はゲームと一緒に再生",  // RoutingAuxNone
    L"AUX 用デバイス",  // RoutingAuxDevice
    L"AUX には、メディアとは別の専用の仮想ケーブルを使います。選択は任意です。ChatMix では変わらず、Windows 側の音量で調整します。マイクの出力先のケーブルは選ばないでください。選択しない場合、AUX はゲームと一緒に再生されます。",  // RoutingAuxHint
    L"AUX のイコライザー",  // ProfileAuxEq
    L"AUX をミュート",  // MuteAux
    L"AUX: ミュート中",  // AuxMuted
    L"AUX: ミュート解除",  // AuxUnmuted
    L"設定をアプリと同じ場所に保存",  // PortableMode
    L"ポータブルモード: 設定、プリセット、プラグインの状態を %APPDATA% ではなく OpenChatMix.exe のフォルダーに保存し、一緒に持ち運べるようにします。切り替えるとデータを移動し、OpenChatMix を再起動します。",  // PortableModeHint
    L"設定を移動できませんでした。Program Files など、アプリのフォルダーが読み取り専用の可能性があります。OpenChatMix.exe を書き込み可能なフォルダーに移動してください。",  // PortableFailed
    L"ヘッドセット本体のデバイス",  // RoutingOwnDevice
    L"このヘッドセットにはゲーム用とチャット用のデバイスがあるため、仮想デバイスは必須ではありません。使わない場合、チャンネルはヘッドセットで直接再生され、イコライザーとプラグインは使えません。",  // RoutingOwnDeviceHint
    L"イコライザーは、仮想デバイスを設定したチャンネルと、処理済みのマイクで使えます。",  // EqNeedsDevice
    L"ライティング",  // Lighting
    L"イヤーカップのライト",  // EarcupLights
    L"左イヤーカップ",  // LeftEarcup
    L"右イヤーカップ",  // RightEarcup
    L"マイクオン時",  // MicUnmutedLed
    L"マイクミュート時",  // MicMutedLed
    L"保存対象",  // SoundDeviceLabel
    L"イコライザーとプラグインはヘッドセットやスピーカーごとに保存されます。初めて使うデバイスでは、どちらも未設定の状態で始まります。",  // OutputSoundHint
    L"ノイズ抑制、イコライザー、コンプレッサー、プラグインの設定はマイクごとに保存されます。",  // MicSoundHint
    L"デバイス",  // DevicesTitle
    L"マイク",  // MicrophonesTab
    L"マイクの切断時に切り替え",  // MicSwitchOnLoss
    L"下の一覧で接続中の最も上にあるマイクに切り替わります。",  // MicSwitchOnLossHint
    L"再接続したマイクに戻す",  // MicReturnToPreferred
    L"一覧の一番上のマイクが再び接続されると、そのマイクに戻します。",  // MicReturnToPreferredHint
    L"切断中のマイクと無効なマイクはここに表示されず、仮想ケーブルも除外されます。切り替えたマイクは Windows の既定になります（仮想ケーブルが既定の場合を除く）。マイク処理の入力に特定のマイクを選んでいる場合は、その入力も切り替わります。マイクをクリックするとすぐに使えます。「次のマイク」ホットキーはこの順序に従います。",  // MicPriorityHint
    L"切断時の切り替えと「次のマイク」ホットキーでは、これらのマイクを飛ばします。クリックすれば使用できます。",  // MicNeverSwitchToHint
    L"接続中のマイクはすべて「切り替え対象外」に入っています。",  // AllMicsExcluded
    L"マイクが見つかりません",  // NoMicrophones
    L"PC のスリープを許可",  // AllowSleep
    L"オーディオストリームが開いている間、Windows はスリープしません。仮想デバイスモードとマイク処理はストリームを開いたままにします。オンにすると、仮想デバイスで再生するアプリやケーブルを録音するアプリがなくなってから 1 分後にストリームを閉じ、必要になると再び開きます。その際、音の出だしがわずかに途切れることがあります。",  // AllowSleepHint
    L"一時停止中: 仮想デバイスで再生中のアプリはありません",  // RoutingPaused
    L"一時停止中: ケーブルを録音中のアプリはありません",  // MicPaused
    L"デバイス",  // ProfileDevice
    L"すべてのデバイス",  // AllDevices
    L"このプロファイルで個別の設定がない、すべてのヘッドセットとスピーカーに適用します。",  // ProfileAllDevicesHint
    L"下の設定を変更するまで、すべてのデバイスの設定を使います。",  // ProfileInheritsHint
    L"このデバイスの使用中に適用します。ゲーム中に別のデバイスへ切り替えると、そのデバイスのプリセットが適用されます。",  // ProfileOwnHint
    L"すべてのデバイスの設定を使う",  // ProfileUseAllDevices
    L"ミュートライト",  // MuteLightStyle
    L"点灯",  // OptSteady
    L"ゆっくり明滅",  // OptBreathing
    L"SteelSeries 自身の資料に基づく実験的な機能で、実機ではまだ試していません。小さい音量から始めてください。OpenChatMix の実行中だけ有効で、ヘッドセットの接続時や電源オン時に毎回設定し直します。",  // EqChipHint
    L"装着検出",  // InEarDetection
    L"サラウンドサウンド",  // SurroundSound
    L"ケース",  // CaseBattery
    L"イコライザープリセット",  // EqualizerPreset
    L"Windows の既定と同じ",  // SameAsWindowsDefault
    L"出力と同じデバイスで再生します。オフにすると、このチャンネル専用のデバイスを好きな順序で設定できます。",  // ChannelFollowHint
    L"Windows の既定のデバイスで再生します。オフにすると、このグループ専用のデバイスを好きな順序で設定できます。",  // GroupFollowHint
    L"接続中で電源が入っている最初のデバイスで再生し、切断されるかヘッドセットの電源が切れると次のデバイスに移ります。クリックすると先頭に移動し、ドラッグすると並べ替えられます。接続されていないデバイスは表示されません。",  // ChannelPriorityHint
    L"接続中のデバイスはすべて「再生対象外」に入っています。",  // AllChannelDevicesExcluded
    L"再生対象外",  // NeverPlaysOn
    L"これらのデバイスは飛ばします。一覧に他のデバイスが残っていない場合、チャンネルは出力で再生されます。",  // ChannelExcludedHint
    L"これらのデバイスは飛ばします。一覧に他のデバイスが残っていない場合、グループは Windows の既定のデバイスで再生されます。",  // GroupExcludedHint
    L"ここでは再生しない",  // TipNeverPlayHere
    L"再びここで再生する",  // TipPlayHereAgain
    L"ヘッドセットの電源オフ中にドングルのライトを点滅",  // DongleLightBlink
    L"独自の画面を持つアドオンの実行中は、アニメーションの代わりにその画面を表示します。",  // IdleAddOnHint
    L"読み込み中…",  // AddOnLoading
    L"検索中…",  // AddOnSearching
    L"アドオンが応答しませんでした。",  // AddOnNoAnswer
    L"音の再生中も表示",  // IdleWhileSound
    L"音が鳴っていてもスクリーンセーバーを表示します。ビジュアライザーがオンの場合、再生中はビジュアライザーを優先します。",  // IdleWhileSoundHint
    L"OLED の焼き付きを防ぐため、音の再生中もヘッドセットのディスプレイに表示します。ディスプレイ横のノブを操作するか OpenChatMix で変更を行うと通常の画面に戻り、設定した時間が過ぎると再び表示します。",  // IdleHintWhileSound
    L"ボタンを 1 回押したとき",  // NoiseButton
    L"ANC のオン/オフ",  // NoiseButtonHeadset
    L"外音取り込みのオン/オフ",  // NoiseButtonTransparency
    L"何もしない",  // NoiseButtonNothing
    L"OpenChatMix の実行中だけ働く実験的な機能です。ボタンを押して ANC がオンになると直後にモードを切り替えるため、ANC は一瞬だけオンになります。ANC がオンのときに押すと、これまでどおりオフになります。ヘッドセットからの通知がベースステーションのメニュー操作と区別できないためです。2 回押しとメニューの動作は変わりません。",  // NoiseButtonHint
    L"ゲームの音量を上げる",  // GameLouder
    L"ゲームの音量を下げる",  // GameQuieter
    L"チャットの音量を上げる",  // ChatLouder
    L"チャットの音量を下げる",  // ChatQuieter
    L"メディアの音量を上げる",  // MediaLouder
    L"メディアの音量を下げる",  // MediaQuieter
    L"AUX の音量を上げる",  // AuxLouder
    L"AUX の音量を下げる",  // AuxQuieter
    L"音量",  // VolumeHotkeys
    L"1 回押すごとに音量が 5% 変わります。メディアと AUX は、グループがオンのときに表示されます。",  // VolumeHotkeysHint
    L"マイクの音量を上げる",  // MicLouder
    L"マイクの音量を下げる",  // MicQuieter
    L"パネルのアイコン",  // PanelIcon
    L"通知領域のアイコンと同じ",  // PanelIconLikeTray
    L"バランスが均等のとき、パネル上部のアイコンを通知領域のアイコンと同じマークにします。別のマークを選ぶにはオフにしてください。",  // PanelIconLikeTrayHint
    L"Android",  // BatteryAndroid
    L"Android と同じく、充電中は緑、20% 以下では赤になります。",  // PanelBatteryAndroidHint
    L"上で選んだバッテリーの色で表示します。充電中はテーマに合わせた柔らかい緑、20% 以下では赤になります。",  // PanelBatteryThemeHint
    L"このヘッドセットでは ChatMix ダイヤルでバランスを調整します。チャットアプリはチャット用デバイスで、その他のアプリはゲームで再生されます。代わりに OpenChatMix で調整するには、「設定」→「オーディオ」でオンにしてください。",  // BalanceOnHeadset
    L"ウィンドウで開く",  // TipOpenWindow
    L"パネルに戻す",  // TipDockPanel
    L"最小化",  // TipMinimize
    L"最大化",  // TipMaximize
    L"元に戻す",  // TipRestore
    L"閉じる",  // TipClose
    L"パネルを開く",  // TrayOpenPanel
    L"通知領域から開く画面",  // OpenFromTray
    L"前回の画面",  // OpenLast
    L"パネル",  // OpenPanel
    L"ウィンドウ",  // OpenWindow
    L"通知領域のアイコンをクリックすると開く画面です。もう一方は、アイコンのメニューか画面上部のボタンから開けます。",  // OpenFromTrayHint
    L"OpenChatMix でバランスを調整",  // BalanceInApp
    L"OpenChatMix はこのヘッドセットの ChatMix ダイヤルを読み取れません。オンにすると、他のヘッドホンと同じようにスライダーとホットキーでゲームとチャットのバランスを調整できます。ダイヤルは中央のままにしてください。",  // BalanceInAppHint
    L"Ko-fi で支援",  // SupportKofi
    L"バンド",  // EqBands
    L"基本",  // SectionBasics
    L"ヘルプ",  // SectionHelp
    L"スタイル",  // SectionStyle
    L"操作",  // SectionActions
    L"ポップアップ",  // SectionPopups
    L"試聴",  // SectionListening
    L"処理",  // SectionProcessing
    L"アドオン",  // AddOnSection
    L"ここに表示する項目を選択",  // MixerCardsTip
    L"この列に表示する項目が選択されていません。",  // MixerCardsEmpty
    L"通知領域に表示",  // TrayIconShown
    L"アイコンを非表示にしても、ホットキーやポップアップを含めて OpenChatMix は動作し続けます。開くには、もう一度起動してください。",  // TrayIconShownHint
    L"クイック操作",  // QuickActions
    L"カード",  // MixerCardsSection
    L"オン",  // OptOn
    L"ミキサーにクイック操作を表示",  // MixerColumn
    L"幅の広いウィンドウで、ChatMix とグループの横に設定の切り替え、マイク、デバイスを表示します。",  // MixerColumnHint
    L"画面のタイムアウト",  // ScreenTimeout
    L"タイムアウト後",  // ScreenTimeoutMode
    L"暗くする",  // OptDim
    L"アプリの音",  // SectionAppSound
    L"アプリの音を追加",  // MicAppSound
    L"相手には、あなたの声と一緒にアプリの音が聞こえます。マイクのエフェクトはアプリの音にはかかりません。Discord のノイズ抑制は音楽をノイズと判断するため、オフにしてください。",  // MicAppSoundHint
    L"アプリ",  // MicAppSource
    L"相手に聞こえる音量",  // MicAppLevel
    L"話している間は音量を下げる",  // MicAppDuck
    L"マイクにアプリの音を追加",  // MicAppToggle
    L"この Windows では、アプリを個別に録音できません。Windows 10 バージョン 2004 以降が必要です。",  // MicAppUnavailable
    L"OLED の焼き付きを防ぐため、音が鳴っていない間、ヘッドセットのディスプレイに表示します。音が鳴るか OpenChatMix で変更を行うと通常の画面に戻りますが、ノブでは戻りません。",  // IdleHintSilentKnob
    L"OLED の焼き付きを防ぐため、音の再生中もヘッドセットのディスプレイに表示します。OpenChatMix で変更を行うかスクリーンセーバーのホットキーを押すと通常の画面に戻り、設定した時間が過ぎると再び表示します。ノブでは戻りません。",  // IdleHintWhileSoundSilentKnob
    L"「星」や動きの速い GIF のように画面が速く変わっている間、ベースステーションは本体のノブとボタンに反応しません。ヘッドセット側の操作は引き続き使えます。",  // IdleFastHint
    L"音に合わせて動くバーを、イコライザーのようにヘッドセットのディスプレイ全体に表示します。その間、ベースステーションは本体のノブとボタンに反応しませんが、ヘッドセット側の操作は使えます。Discord のメッセージなど、アドオンの画面は手前に表示されます。",  // VisualizerHintSilentKnob
    L"これはベースステーション自体のタイムアウトで、音の再生中も進みます。OpenChatMix のスクリーンセーバーの表示中は、ベースステーション側のものは始まりません。「開始までの時間」が「画面のタイムアウト」より長いと、先にベースステーション側が動作します。",  // ScreenTimeoutHint
    L"SteelSeries GG が Windows にインストールする DTS エフェクトと、ベースステーションのアイコンを一緒にオン/オフします。GG は閉じたままでかまいません。このエフェクトがない場合は、アイコンだけが変わります。",  // SurroundHint
    L"サラウンドプロファイル",  // SurroundProfile
    L"ステレオプロファイル",  // StereoProfile
    L"低音の強調",  // BassEnhancement
    L"セリフの強調",  // DialogueEnhancement
    L"スタジオ",  // OptStudio
    L"シネマ",  // OptCinema
    L"デフォルト",  // OptDefault
    L"狭い部屋",  // OptSmallRoom
    L"広い部屋",  // OptLargeRoom
    L"実験的な機能で、ヘッドセットではまだ試されていません。サラウンドプロファイルは 5.1 と 7.1 の音声、ステレオプロファイルは 2 チャンネルの音声に使われます。何も選択されていない項目では、GG での選択がそのまま使われます。OpenChatMix からは読み取れません。",  // DtsHint
};
static_assert(IsComplete(kJapanese), "every Text needs a translation");

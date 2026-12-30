#include "i18n_tables.h"

// Russian.
constexpr TextTable kRussian = {
    L"Нет гарнитуры",  // NoHeadset
    L"Нет гарнитуры · горячие клавиши",  // NoHeadsetStatus
    L"Регулятор: ChatMix",  // DialChatMix
    L"Регулятор: громкость",  // DialVolume
    L"Запущен SteelSeries GG — закройте его",  // GgRunning
    L"Игра",  // Game
    L"Чат",  // Chat
    L"Медиа",  // Media
    L"Добавить",  // Add
    L"Приложения появятся здесь, как только воспроизведут звук. Другие можно добавить вручную.",  // AppsEmpty
    L"не запущено",  // NotRunning
    L"Добавить приложение",  // AddApp
    L"Поиск приложений",  // SearchApps
    L"Добавить в",  // AddTo
    L"Выбрать .exe",  // BrowseExe
    L"Выберите приложение",  // BrowseTitle
    L"Приложения",  // BrowseFilter
    L"Нет запущенных приложений",  // NoRunningApps
    L"Ничего не найдено",  // NothingFound
    L"Настройки",  // Settings
    L"Горячие клавиши",  // Hotkeys
    L"Больше игры",  // MoreGame
    L"Больше чата",  // MoreChat
    L"Поровну",  // Balanced
    L"поровну",  // BalancedSuffix
    L"Не задано",  // NotAssigned
    L"Нажмите клавиши",  // PressKeys
    L"Щелкните сочетание, чтобы изменить его. Подойдет и одна клавиша, например регулятор громкости на клавиатуре; тогда другие приложения перестанут ее получать.",  // HotkeyHintIdle
    L"Esc — отменить · Backspace — очистить",  // HotkeyHintRecording
    L"Красные сочетания заняты другим приложением",  // HotkeyTaken
    L"Горячие клавиши — в настройках",  // HotkeysInSettings
    L"Общие",  // General
    L"Язык",  // LanguageLabel
    L"Запускать вместе с Windows",  // StartWithWindows
    L"Для горячих клавиш",  // ShowPopup
    L"Выйти из OpenChatMix",  // Quit
    L"Работает с любыми наушниками и колонками: баланс применяется к устройству вывода по умолчанию и регулируется горячими клавишами или колесом мыши. Регулятор ChatMix и настройки гарнитуры доступны для Arctis Nova Pro Wired и Wireless, Nova 7, 7X, 7 Gen 2, Nova Elite, Arctis 7+, Nova 5X и Arctis 7.",  // SupportFooter
    L"Открыть",  // TrayOpen
    L"Настройки",  // TraySettings
    L"Переподключить гарнитуру",  // TrayReconnect
    L"Выход",  // TrayExit
    L"Гарнитура",  // HeadsetPage
    L"Эквалайзер",  // Equalizer
    L"Свой",  // EqCustom
    L"Сбросить",  // EqReset
    L"Этот пресет хранится в гарнитуре. Чтобы изменить кривую, выберите «Свой».",  // EqPresetActive
    L"Микрофон",  // Microphone
    L"Громкость микрофона",  // MicVolume
    L"Самопрослушивание",  // Sidetone
    L"Яркость индикатора микрофона",  // MicLed
    L"Звук",  // Sound
    L"Усиление",  // Gain
    L"Ограничитель громкости",  // VolumeLimiter
    L"Дисплей",  // Display
    L"Яркость",  // Brightness
    L"Затемнять экран через",  // ScreenDim
    L"Питание",  // Power
    L"Автоотключение",  // AutoOff
    L"Беспроводная связь",  // Wireless
    L"Режим 2,4 ГГц",  // WirelessMode
    L"Bluetooth",  // Bluetooth
    L"Включать вместе с гарнитурой",  // BluetoothPowerOn
    L"Приглушать игру во время звонков",  // BluetoothAutoMute
    L"Выкл.",  // OptOff
    L"Низкий",  // OptLow
    L"Средний",  // OptMedium
    L"Высокий",  // OptHigh
    L"Никогда",  // OptNever
    L"Без звука",  // OptMute
    L"Скорость",  // OptSpeed
    L"Дальность",  // OptRange
    L"мин",  // MinutesShort
    L"мс",  // MillisecondsShort
    L"Батарея",  // Battery
    L"заряжается",  // Charging
    L"Гарнитура выключена",  // HeadsetOff
    L"Предупреждать о работе SteelSeries GG",  // WarnGg
    L"Запущен SteelSeries GG",  // GgBalloonTitle
    L"Пока GG работает, гарнитурой управляет он. Закройте GG, чтобы пользоваться OpenChatMix.",  // GgBalloonText
    L"Маршрутизация звука",  // Routing
    L"Режим виртуальных устройств",  // RoutingMode
    L"Смешивать игру и чат с двух виртуальных аудиоустройств вместо изменения громкости приложений.",  // RoutingModeHint
    L"Устройство для игры",  // RoutingGame
    L"Устройство для чата",  // RoutingChat
    L"Вывод",  // RoutingOutput
    L"Не выбрано",  // NotSelected
    L"Гарнитура (автоматически)",  // AutomaticHeadset
    L"Работает",  // RoutingRunning
    L"Выберите устройства для игры и чата, а также вывод",  // RoutingNeedsDevices
    L"Каждому каналу нужно свое устройство, и ни один канал не может выводить звук на устройство другого",  // RoutingSameDevice
    L"Выбранное устройство недоступно",  // RoutingDeviceMissing
    L"Скрыть",  // Dismiss
    L"Устройства воспроизведения не найдены",  // NoPlaybackDevices
    L"Сохранить",  // EqSave
    L"Импорт",  // EqImport
    L"Папка",  // EqFolder
    L"Мои пресеты",  // MyPresets
    L"Пресеты эквалайзера",  // PresetFilter
    L"Сохранить пресет эквалайзера",  // SavePresetTitle
    L"Импортировать пресет эквалайзера",  // ImportPresetTitle
    L"Мой пресет",  // DefaultPresetName
    L"Заставка",  // IdleScreen
    L"Анимация",  // IdleAnimation
    L"Звезды",  // IdleStars
    L"Часы",  // IdleClock
    L"Игра «Жизнь»",  // IdleLife
    L"Черный экран",  // IdleBlank
    L"Картинка или GIF",  // IdleImage
    L"Запускать через",  // IdleDelay
    L"с",  // SecondsShort
    L"Файл",  // IdleFile
    L"Выбрать",  // IdleChoose
    L"Выберите картинку или GIF",  // IdleImageTitle
    L"Изображения",  // ImageFilter
    L"Показывается на дисплее гарнитуры, пока нет звука, чтобы OLED не выгорал. Звук или регулятор возле дисплея возвращают обычный экран.",  // IdleHint
    L"Сейчас на экране",  // IdleShowing
    L"Включать устройства вместе с режимом",  // RoutingManage
    L"Включает устройства для игры и чата и делает их устройствами Windows по умолчанию, пока режим работает, и отключает, когда режим остановлен или OpenChatMix закрыт.",  // RoutingManageHint
    L"Выберите ниже любые два виртуальных аудиокабеля; распространенные выбираются автоматически.",  // RoutingNoCables
    L"Не удалось переключить устройства в Windows",  // RoutingManageFailed
    L"Микшер",  // Mixer
    L"Группы",  // Groups
    L"Приложений пока нет",  // GroupEmpty
    L"Громкостью этих приложений управляет сторона игры. Сюда же попадают приложения без группы; убранные остаются вне ChatMix, пока вы не добавите их снова.",  // GroupGameHint
    L"Громкостью этих приложений управляет сторона чата.",  // GroupChatHint
    L"Эти приложения не зависят от ChatMix; их громкость задает ползунок «Медиа» в микшере.",  // GroupMediaHint
    L"Воспроизведение на",  // PlaysOn
    L"Эквалайзер работает в режиме виртуальных устройств, где игра и чат проходят через OpenChatMix, а также на обработанном микрофоне.",  // EqNeedsRouting
    L"Настройки звука",  // OpenAudioSettings
    L"Пресеты",  // Presets
    L"Полоса",  // Band
    L"Пик",  // FilterPeak
    L"Полка НЧ",  // FilterLowShelf
    L"Полка ВЧ",  // FilterHighShelf
    L"Срез ВЧ",  // FilterLowPass
    L"Срез НЧ",  // FilterHighPass
    L"Режекция",  // FilterNotch
    L"Частота",  // Frequency
    L"Усиление",  // Level
    L"Предусиление",  // Preamp
    L"Тип",  // FilterType
    L"OpenChatMix",  // PresetsBuiltin
    L"Из SteelSeries GG",  // PresetsSonar
    L"Оформление",  // Appearance
    L"Тема, цвет, фон",  // AppearanceSummary
    L"Звук",  // AudioSection
    L"Группы, виртуальные устройства, приглушение",  // AudioSummary
    L"Уведомления",  // Notifications
    L"Всплывающие окна, батарея, SteelSeries GG",  // NotificationsSummary
    L"Профили приложений",  // Profiles
    L"Баланс и эквалайзеры, которые действуют, пока приложение запущено",  // ProfilesSummary
    L"Тема",  // Theme
    L"Авто",  // ThemeAuto
    L"Светлая",  // ThemeLight
    L"Темная",  // ThemeDark
    L"Контраст",  // Contrast
    L"Обычный",  // ContrastStandard
    L"Средний",  // ContrastMedium
    L"Высокий",  // ContrastHigh
    L"Цвет",  // Color
    L"Акцентный цвет Windows",  // WindowsColor
    L"Свой цвет",  // CustomColor
    L"Оттенок",  // Hue
    L"Насыщенность",  // Saturation
    L"Введите HEX-код, например #3B82F6",  // HexHint
    L"Цвет игры",  // GameColor
    L"Цвет чата",  // ChatColor
    L"Подобран к цвету игры",  // ChatColorAuto
    L"Цвета остаются мягкими, а у чата всегда свой оттенок рядом с игрой, поэтому обе стороны легко различить.",  // ColorsHint
    L"Фон",  // Background
    L"Акрил",  // Acrylic
    L"Mica",  // Mica
    L"Сплошной",  // Solid
    L"Меньше анимаций",  // ReduceMotion
    L"Значок в трее",  // TrayIcon
    L"Цветной",  // TrayColor
    L"Монохромный",  // TrayMono
    L"Группа «Медиа»",  // MediaGroupToggle
    L"Приложения из группы «Медиа» не зависят от ChatMix и имеют свою громкость. В режиме виртуальных устройств ей нужно отдельное виртуальное устройство.",  // MediaGroupHint
    L"Направлять приложения на их устройства",  // AutoRoute
    L"Приложения чата воспроизводятся на устройстве для чата, остальные — на устройстве для игры. Некоторые переключатся только после перезапуска.",  // AutoRouteHint
    L"Приглушать игру во время чата",  // Ducking
    L"Пока в чате есть звук, сторона игры становится тише.",  // DuckingHint
    L"Приглушать на",  // DuckingAmount
    L"Для регулятора на гарнитуре",  // DialPopup
    L"Показывает баланс, когда вы поворачиваете регулятор ChatMix на гарнитуре.",  // DialPopupHint
    L"Предупреждение о низком заряде",  // BatteryAlert
    L"Предупреждать при",  // BatteryThreshold
    L"Низкий заряд",  // BatteryLowTitle
    L"скоро зарядите",  // BatteryLowText
    L"Выключить звук чата",  // MuteChat
    L"Звук чата выключен",  // ChatMuted
    L"Звук чата включен",  // ChatUnmuted
    L"Добавить игру",  // AddGame
    L"Добавьте приложение или игру: баланс и эквалайзеры профиля действуют, пока приложение запущено, и отменяются, когда оно закрывается.",  // NoProfiles
    L"Баланс",  // ProfileBalance
    L"Эквалайзер игры",  // ProfileGameEq
    L"Эквалайзер гарнитуры",  // ProfileHeadsetEq
    L"Без изменений",  // Unchanged
    L"Удалить профиль",  // RemoveProfile
    L"Эквалайзер",  // Equalizers
    L"Эффекты",  // EqEffects
    L"Усиление басов",  // BassBoost
    L"Усиление верхов",  // TrebleBoost
    L"Четкость голоса",  // VoiceClarity
    L"Умная громкость",  // SmartVolume
    L"Выравнивает громкие и тихие моменты.",  // SmartVolumeHint
    L"Выкл.",  // EffectOff
    L"Тихо",  // SmartQuiet
    L"Умеренно",  // SmartBalanced
    L"Громко",  // SmartLoud
    L"Добавляет вкладку «Эквалайзер»: для игры, чата и медиа — в режиме виртуальных устройств, для микрофона — всегда.",  // EqFeatureHint
    L"Управление пресетами…",  // ManagePresets
    L"Игровые пресеты",  // GamePresets
    L"Пресет заменяет свою кривую; несохраненная кривая сначала попадет в «Мои пресеты».",  // GamePresetsHint
    L"Резервная копия своей кривой",  // CurveBackup
    L"Обновления",  // Updates
    L"Проверять обновления",  // CheckUpdates
    L"Раз в день, по релизам проекта на GitHub. Больше ничего не отправляется.",  // CheckUpdatesHint
    L"Проверить",  // UpdateCheckNow
    L"Проверка…",  // UpdateChecking
    L"Последняя версия",  // UpdateCurrent
    L"Новая версия",  // UpdateAvailable
    L"Установить",  // UpdateInstall
    L"Загрузка…",  // UpdateDownloading
    L"Не удалось обновить",  // UpdateFailed
    L"Не удалось проверить",  // UpdateCheckFailed
    L"Открыть страницу",  // UpdateOpenPage
    L"Новую версию можно установить в настройках.",  // UpdateBalloonText
    L"Версия",  // VersionLabel
    L"Значок при равном балансе",  // TrayBalancedIcon
    L"горячие клавиши",  // HotkeysOnly
    L"Следующее устройство вывода",  // NextOutput
    L"Устройство вывода",  // OutputDevice
    L"Других устройств вывода нет",  // NoOtherOutput
    L"Колесо мыши",  // WheelControl
    L"Удерживайте клавиши и крутите колесо: вверх — больше чата, вниз — больше игры. Нажатие на колесо выравнивает баланс. Перехватывается только это сочетание, поэтому масштабирование с Ctrl или Ctrl + Alt и колесом работает как раньше.",  // WheelControlHint
    L"Мик.",  // MicShort
    L"Шумоподавление, компрессор, эквалайзер, плагины",  // MicSummary
    L"Обрабатывать микрофон",  // MicProcessing
    L"Обработанный микрофон подается в виртуальный кабель. Другой его конец, например CABLE Output, выберите микрофоном в Discord, OBS или игре.",  // MicProcessingHint
    L"Микрофон",  // MicInput
    L"Виртуальный кабель",  // MicOutput
    L"По умолчанию в Windows",  // MicDefaultInput
    L"Автоматически (CABLE Input)",  // MicAutomaticCable
    L"Нет виртуального кабеля для микрофона. Установите VB-Audio Virtual Cable или выберите кабель.",  // MicNoCable
    L"Удерживать уровни",  // MicKeepLevels
    L"Windows и приложения для звонков сами снижают уровень микрофона. Этот параметр держит оба конца кабеля на 100%, а микрофон — на 100% или на уровне, заданном его горячими клавишами громкости.",  // MicKeepLevelsHint
    L"Шумоподавление",  // NoiseSuppressionLabel
    L"Обычное",  // NoiseStandard
    L"Сильное",  // NoiseStrong
    L"«Обычное» убирает шум вентиляторов, клавиатуры и комнаты; «Сильное» еще и приглушает микрофон, пока вы молчите.",  // NoiseHint
    L"Компрессор",  // CompressorLabel
    L"Легкий",  // CompressorLight
    L"Средний",  // CompressorMedium
    L"Сильный",  // CompressorStrong
    L"Делает тихую речь громче, а громкую — тише.",  // CompressorHint
    L"Эквалайзер",  // MicEqualizer
    L"Плагины",  // Plugins
    L"Эффекты VST 2 и VST 3 работают после встроенных шагов, сверху вниз; щелкните плагин, чтобы открыть его окно. Для шумоподавления на основе ИИ добавьте DeepFilterNet-OpenChatMix.dll из релизов OpenChatMix на GitHub или, с видеокартой NVIDIA RTX, NVAudioEffects.dll из пакета NVIDIA Audio Effects.",  // PluginsHint
    L"Добавить плагин",  // AddPlugin
    L"Выберите плагин",  // PluginTitle
    L"Плагины",  // PluginFilter
    L"не удалось загрузить",  // PluginNotLoaded
    L"Устройства вывода",  // OutputDevices
    L"Выводы и микрофоны: приоритет, переключение",  // DevicesSummary
    L"Переключать при отключении устройства",  // SwitchOnLoss
    L"Звук перейдет на первое подключенное устройство из списка ниже.",  // SwitchOnLossHint
    L"Возвращаться на устройство при подключении",  // ReturnToPreferred
    L"Когда первое устройство списка снова подключается, звук возвращается на него.",  // ReturnToPreferredHint
    L"Приоритет",  // Priority
    L"Неподключенные и отключенные в Windows устройства здесь не показаны. Чтобы управлять таким устройством, сначала включите его в параметрах звука Windows (Система → Звук → Все звуковые устройства). Виртуальные кабели скрыты. Щелкните устройство, чтобы сразу перейти на него; клавиша «Следующее устройство вывода» идет в этом порядке.",  // PriorityHint
    L"задержка",  // AddsLatency
    L"Язык, запуск с Windows, резервная копия, журнал, выход",  // GeneralSummary
    L"Порядок обработки",  // ProcessingOrder
    L"Перетаскивайте шаги, чтобы изменить порядок, в котором их проходит микрофон.",  // ProcessingOrderHint
    L"Слушать микрофон",  // MicMonitor
    L"Воспроизводит обработанный микрофон в наушниках, чтобы проверить настройки и плагины. Другие по-прежнему слышат его только через кабель.",  // MicMonitorHint
    L"Показаны только подключенные устройства; виртуальные кабели скрыты. Чтобы использовать отключенное устройство, включите его в параметрах звука Windows.",  // HiddenDevicesHint
    L"Показаны только подключенные устройства. Чтобы использовать отключенное устройство, включите его в параметрах звука Windows.",  // DisabledDevicesHint
    L"Цвета",  // TrayIconColors
    L"Изменения происходят сразу, без движения; прокрутка остается слегка плавной.",  // ReduceMotionHint
    L"Уровень",  // MicLevel
    L"Речь с пиками около −12 дБ звучит хорошо; держите пики ниже 0 дБ, иначе звук искажается.",  // MicLevelHint
    L"копия",  // CopySuffix
    L"Не переключаться на",  // NeverSwitchTo
    L"Переключение при отключении и клавиша «Следующее устройство вывода» пропускают эти устройства. Перейти на такое устройство можно щелчком по нему.",  // NeverSwitchToHint
    L"Все подключенные устройства в списке «Не переключаться на».",  // AllOutputsExcluded
    L"При равном балансе значок показывает заряд гарнитуры, а во время зарядки — еще и молнию. Если гарнитура не сообщает заряд, остаются столбики.",  // TrayBatteryHint
    L"Добро пожаловать в OpenChatMix",  // TourWelcomeTitle
    L"Баланс игры и чата одним движением — в любых наушниках или колонках.",  // TourWelcomeText
    L"Ctrl + Alt + ← / → меняют баланс, Ctrl + Alt + ↓ выравнивает его. Изменить их можно в разделе Настройки → Горячие клавиши.",  // TourHotkeys
    L"На гарнитурах SteelSeries с регулятором ChatMix работает и он.",  // TourDial
    L"Щелкните значок в трее, чтобы открыть эту панель; значок показывает баланс.",  // TourTray
    L"Приложения в группах",  // TourGroupsTitle
    L"ChatMix приглушает одну из сторон: игру или чат.",  // TourGroupsText
    L"Приложения относятся к игре, пока вы не перенесете их в другую группу.",  // TourGroupsGame
    L"Discord и групповой чат Xbox сразу попадают в «Чат».",  // TourGroupsChat
    L"Чтобы добавить приложение, откройте группу на вкладке «Микшер»; значок корзины убирает его из группы.",  // TourGroupsAdd
    L"Больше — когда нужно",  // TourExtrasTitle
    L"OpenChatMix остается легким: дополнительные функции выключены, пока вы их не включите, и только тогда занимают память.",  // TourExtrasText
    L"Группа «Медиа» и эквалайзер выключены. Включите их в разделе Настройки → Звук.",  // TourExtrasEq
    L"Режим виртуальных устройств дает игре и чату отдельные устройства — для стримов и записей.",  // TourExtrasRouting
    L"Обработка микрофона добавляет шумоподавление, эквалайзер и плагины VST.",  // TourExtrasMic
    L"Настройте под себя",  // TourYoursTitle
    L"Несколько мест, куда стоит заглянуть.",  // TourYoursText
    L"Настройки → Оформление: тема, цвета и то, что значок в трее показывает при равном балансе, например заряд батареи.",  // TourYoursLook
    L"У гарнитур SteelSeries есть вкладка «Гарнитура» с их собственными настройками — от эквалайзера до микрофона.",  // TourYoursHeadset
    L"OpenChatMix запускается вместе с Windows. Изменить это или снова открыть знакомство можно в разделе Настройки → Общие.",  // TourYoursStart
    L"Пропустить",  // TourSkip
    L"Назад",  // TourBack
    L"Далее",  // TourNext
    L"Начать",  // TourDone
    L"Показать знакомство",  // TourShow
    L"Коротко о том, что умеет OpenChatMix",  // TourShowHint
    L"Назад",  // TipBack
    L"Не скрывать панель",  // TipPin
    L"Снова скрывать панель",  // TipUnpin
    L"Предыдущая полоса",  // TipPreviousBand
    L"Следующая полоса",  // TipNextBand
    L"Убрать плагин",  // TipRemovePlugin
    L"Убрать из группы; приложение снова будет относиться к игре",  // TipRemoveFromGroup
    L"Не переключаться на это устройство автоматически",  // TipNeverSwitch
    L"Снова переключаться на это устройство",  // TipSwitchAgain
    L"Переименовать",  // TipRename
    L"Создать копию",  // TipCopy
    L"Удалить (в Корзину)",  // TipDelete
    L"Столбики",  // TipMarkBars
    L"Квадрат",  // TipMarkSquare
    L"Кольцо",  // TipMarkRing
    L"Знак равенства",  // TipMarkEquals
    L"Батарея гарнитуры",  // TipMarkBattery
    L"Как основной вывод",  // SameAsOutput
    L"Нет · «Медиа» играет вместе с игрой",  // RoutingMediaNone
    L"Виртуальное устройство",  // RoutingDevice
    L"Воспроизведение на",  // RoutingPlaysOn
    L"Устройство для медиа",  // RoutingMediaDevice
    L"Приложения не из групп «Чат», «Медиа» и «Aux» выводят звук на это устройство. Пока режим работает, оно служит выводом по умолчанию, поэтому ползунок на панели задач и клавиши громкости управляют им и каналами, которые играют вместе с ним.",  // RoutingGameHint
    L"Приложения из группы «Чат» выводят звук на это устройство. Пока режим работает, это устройство связи по умолчанию, поэтому звонки тоже идут сюда. ChatMix уравновешивает его с игрой.",  // RoutingChatHint
    L"«Медиа» получает свой виртуальный кабель, например третий VB-Audio или Virtual Audio Cable; какой именно — решаете вы. ChatMix не меняет его громкость: она задается только в Windows. Не выбирайте кабель, в который идет микрофон. Без кабеля «Медиа» играет вместе с игрой.",  // RoutingMediaHint
    L"Линейный выход",  // LineOut
    L"На линейном выходе",  // LineOutMode
    L"Колонки",  // OptSpeakers
    L"Стриминг",  // OptStreaming
    L"Стрим: основной звук",  // StreamMain
    L"Стрим: вход aux",  // StreamAux
    L"Стрим: микрофон",  // StreamMic
    L"Заставка вкл./выкл.",  // StartScreensaver
    L"Заставка не выбрана",  // ScreensaverOffTitle
    L"Выберите ее на вкладке «Гарнитура»",  // ScreensaverOffText
    L"Выключить звук игры",  // MuteGame
    L"Звук игры выключен",  // GameMuted
    L"Звук игры включен",  // GameUnmuted
    L"Здесь только виртуальные аудиокабели: канал получает звук из кабеля, а не из гарнитуры или колонок. Чтобы использовать отключенный кабель, включите его в параметрах звука Windows.",  // ChannelDevicesHint
    L"Эквалайзер чата",  // ProfileChatEq
    L"Эквалайзер медиа",  // ProfileMediaEq
    L"Проверить на гарнитуре",  // IdleTest
    L"Показывает ее несколько секунд",  // IdleTestHint
    L"Тест",  // IdleTestButton
    L"Выключить звук медиа",  // MuteMedia
    L"Звук медиа выключен",  // MediaMuted
    L"Звук медиа включен",  // MediaUnmuted
    L"Уступает место, пока эти приложения SteelSeries GG что-то показывают на экране: ",  // IdleGgApps
    L"Значок Bluetooth",  // IdleBluetoothIcon
    L"Виден на заставке, пока Bluetooth базовой станции включен: горит постоянно, когда устройство подключено, медленно мигает в ожидании подключения и быстро — при сопряжении.",  // IdleBluetoothIconHint
    L"Вверху слева",  // CornerTopLeft
    L"Вверху справа",  // CornerTopRight
    L"Внизу слева",  // CornerBottomLeft
    L"Внизу справа",  // CornerBottomRight
    L"Сторонние дополнения",  // AddOns
    L"Программы GameSense на дисплее гарнитуры без GG",  // AddOnsSummary
    L"Программы для SteelSeries GameSense могут показывать сообщения и другое на дисплее гарнитуры через OpenChatMix, пока SteelSeries GG закрыт. В OpenChatMix таких программ нет: вы добавляете уже имеющуюся, выбрав ее файл, а OpenChatMix запускает ее и показывает то, что она отправляет.",  // AddOnsHint
    L"SteelSeries GG запущен и сам показывает эти программы. Дополнения запустятся, когда вы закроете GG через его значок в трее.",  // AddOnsGgHint
    L"Дополнениям нужна гарнитура с экраном, например Arctis Nova Pro.",  // AddOnsNoDisplayHint
    L"Файл не найден",  // AddOnMissing
    L"Работает",  // AddOnRunning
    L"Ждет закрытия GG",  // AddOnsWaitGg
    L"Нужна гарнитура с экраном",  // AddOnsNoDisplay
    L"Не работает",  // AddOnNotRunning
    L"Запускать с OpenChatMix",  // AddOnEnabled
    L"Работает, пока SteelSeries GG закрыт, и останавливается при запуске GG.",  // AddOnEnabledHint
    L"Показывает экраны, которые программа описывает для дисплеев SteelSeries.",  // AddOnGenericHint
    L"Убрать дополнение",  // AddOnRemove
    L"Выберите программу GameSense",  // AddOnBrowseTitle
    L"Микрофон выключен",  // CardMuted
    L"Вы вошли",  // CardSelfJoined
    L"Вы вышли",  // CardSelfLeft
    L"Входит в канал",  // CardJoins
    L"Выходит из канала",  // CardLeaves
    L"События",  // AddOnEvents
    L"Что каждое событие Discord показывает на дисплее гарнитуры, как в SteelSeries GG.",  // AddOnEventsHint
    L"Сообщение",  // EventMessage
    L"Кто-то говорит",  // EventVoiceActivity
    L"Вы говорите",  // EventYourVoice
    L"Ваш микрофон выключен",  // EventMuted
    L"Кто-то входит в ваш канал",  // EventUserJoined
    L"Кто-то выходит из вашего канала",  // EventUserLeft
    L"Вы входите в канал",  // EventYouJoined
    L"Вы выходите из канала",  // EventYouLeft
    L"Показывать на экране",  // AddOnShowEvent
    L"Повтор",  // AddOnRepeat
    L"Один раз",  // RepeatOnce
    L"Несколько раз",  // RepeatTimes
    L"Пока длится",  // RepeatWhileOn
    L"Кадры ниже показываются по очереди, затем возвращается обычный экран.",  // RepeatHint
    L"Кадры ниже показываются по очереди, пока длится событие.",  // RepeatWhileOnHint
    L"Сколько раз",  // AddOnTimes
    L"Кадры",  // AddOnDisplays
    L"Показываются один за другим, каждый свое время. Перетащите кадр, чтобы переместить его.",  // AddOnDisplaysHint
    L"Кадр",  // AddOnDisplay
    L"Добавить кадр",  // AddOnAddDisplay
    L"Показать на гарнитуре",  // AddOnPreview
    L"Показывает, пока дополнения работают, с примерами имен и текста.",  // AddOnPreviewHint
    L"Вернуть по умолчанию",  // AddOnReset
    L"Показывает",  // AddOnDisplayKind
    L"Текст",  // AddOnKindText
    L"Картинка",  // AddOnKindImage
    L"Время",  // AddOnLength
    L"Значок",  // AddOnIcon
    L"Надписи",  // AddOnWords
    L"Заголовок выделен жирным рядом со значком, текст — под ним. Добавьте поле, и событие его заполнит.",  // AddOnFieldsHint
    L"Заголовок",  // AddOnHeading
    L"Текст",  // AddOnText
    L"Название",  // FieldTitle
    L"Сообщение",  // FieldMessage
    L"Пользователь",  // FieldUser
    L"Канал",  // FieldChannel
    L"Файл картинки",  // AddOnImageFile
    L"Картинка или GIF, черно-белая, на весь экран.",  // AddOnImageHint
    L"Убрать кадр",  // AddOnRemoveDisplay
    L"Алекс (#общий)",  // PreviewTitle
    L"Так сообщение выглядит на дисплее.",  // PreviewMessage
    L"Алекс",  // PreviewUser
    L"Общий",  // PreviewChannel
    L"Визуализатор",  // Visualizer
    L"Показывать при воспроизведении",  // VisualizerShow
    L"Столбики, реагирующие на звук, заполняют весь дисплей гарнитуры, как в эквалайзере. Поворот регулятора ненадолго возвращает обычный экран; экраны дополнений, например сообщения Discord, показываются поверх.",  // VisualizerHint
    L"Показывать для",  // VisualizerFor
    L"Музыки и видео",  // VisualizerMedia
    L"Любого звука",  // VisualizerSound
    L"Пока приложение сообщает Windows о воспроизведении, как это видно в элементах управления мультимедиа Windows: плееры, YouTube в браузере и т. п. Столбики реагируют только на это приложение, без Discord и игры.",  // VisualizerMediaHint
    L"Всегда, когда гарнитура воспроизводит звук, в том числе в играх и звонках.",  // VisualizerSoundHint
    L"2,4 ГГц",  // Link24Ghz
    L"3,5 мм",  // LinkJack
    L"Цвет батареи",  // BatteryColor
    L"Тема",  // BatteryByTheme
    L"Заряд",  // BatteryByCharge
    L"Батарея имеет акцентный цвет темы.",  // BatteryThemeHint
    L"От зеленого, когда полная, до красного, когда разряжена.",  // BatteryChargeHint
    L"Резервная копия",  // SettingsBackup
    L"Экспорт",  // SettingsExport
    L"Импорт",  // SettingsImport
    L"Настройки, пресеты и плагины в одном ZIP-файле. Импорт перезапускает OpenChatMix, а текущие настройки сохраняет в Backups.",  // SettingsTransferHint
    L"Экспорт настроек",  // SettingsExportTitle
    L"Импорт настроек",  // SettingsImportTitle
    L"Настройки OpenChatMix",  // SettingsFilter
    L"Сохранено:",  // SettingsExported
    L"Не удалось сохранить файл.",  // SettingsExportFailed
    L"В этом файле нет настроек OpenChatMix.",  // SettingsImportFailed
    L"Следующий микрофон",  // NextMicrophone
    L"Других микрофонов нет",  // NoOtherMicrophone
    L"Микрофон без обработки",  // MicProcessingOff
    L"Экспериментально для этой гарнитуры: если звук не меняется, сообщите об этом на GitHub.",  // EqExperimental
    L"Макс. подавление шума",  // DeepFilterReduction
    L"Меньшие значения оставляют немного звуков комнаты, и голос звучит естественнее; «Без ограничений» убирает весь шум, какой может. DeepFilterNet добавляет около 30 мс.",  // DeepFilterReductionHint
    L"Без ограничений",  // DeepFilterUnlimited
    L"Постфильтр",  // DeepFilterPostFilter
    L"Убирает еще немного шума, оставшегося между словами; голос может звучать чуть тоньше.",  // DeepFilterPostFilterHint
    L"По умолчанию в Windows",  // WindowsDefaultOutput
    L"Каждая группа может играть на своем устройстве без виртуальных кабелей, например игра и чат в гарнитуре, а медиа на колонках. Windows направляет туда приложения группы, а ChatMix по-прежнему уравновешивает игру и чат.",  // GroupOutputsHint
    L"Эффекты VST 2 и VST 3 работают на этом канале до его громкости, сверху вниз; щелкните плагин, чтобы открыть его окно.",  // ChannelPluginsHint
    L"Чтобы убрать шум из голосов собеседников, добавьте DeepFilterNet-OpenChatMix.dll из релизов OpenChatMix на GitHub.",  // ChatPluginsHint
    L"Задержка плагинов",  // PluginsLatency
    L"Меньшие значения оставляют немного звуков комнаты, и голос звучит естественнее; «Без ограничений» убирает весь шум, какой может. На канале DeepFilterNet обрабатывает общий звук обеих сторон и добавляет около 40 мс.",  // DeepFilterChannelHint
    L"Самопрослушивание, выносной микрофон",  // SidetoneBoomMic
    L"Самопрослушивание, встроенный мик.",  // SidetoneOnEarMic
    L"Управление шумом",  // NoiseControl
    L"Уровень шумоподавления",  // NoiseCancellingLevel
    L"Уровень прозрачности",  // TransparencyLevel
    L"Главный экран",  // HomeScreen
    L"Прозрачность",  // OptTransparency
    L"ANC",  // OptNoiseCancelling
    L"Подробный",  // OptDetailed
    L"Простой",  // OptSimple
    L"Настройки этой гарнитуры экспериментальные: они работают по описанию ее протокола и на ней еще не проверены. Если какая-то не применяется, сообщите об этом на GitHub.",  // HeadsetExperimental
    L"Режим",  // NoiseMode
    L"Диагностика",  // LogSection
    L"Вести журнал",  // LogEnabled
    L"OpenChatMix.log записывает, что сообщает гарнитура, и ошибки — для отчетов об ошибках на GitHub. В нем могут быть названия устройств и приложений; выключите его, когда закончите.",  // LogHint
    L"Открыть папку журнала",  // LogFolder
    L"Для регулятора в режиме громкости",  // VolumePopup
    L"Показывает громкость гарнитуры, когда вы поворачиваете регулятор на GameDAC или базовой станции.",  // VolumePopupHint
    L"Громкость гарнитуры",  // HeadsetVolume
    L"запасная",  // SpareBattery
    L"Эффект",  // NvidiaAfxEffect
    L"Шум",  // NvidiaAfxNoise
    L"Эхо комнаты",  // NvidiaAfxEcho
    L"Оба",  // NvidiaAfxBoth
    L"Сила",  // NvidiaAfxIntensity
    L"Меньшие значения оставляют больше исходного звука.",  // NvidiaAfxIntensityHint
    L"Модель загружается на видеокарту…",  // NvidiaAfxLoading
    L"Работает на видеокарте NVIDIA.",  // NvidiaAfxReady
    L"Модель не загрузилась, поэтому звук проходит без изменений. Установите пакет NVIDIA Audio Effects для этой видеокарты; если журнал включен, в нем указана причина.",  // NvidiaAfxFailed
    L"Показывать всплывающие окна",  // ShowPopups
    L"Баланс, громкость и короткие сообщения в углу экрана.",  // ShowPopupsHint
    L"Угол экрана",  // PopupCorner
    L"Для регулятора в режиме ChatMix",  // KnobPopup
    L"Показывает баланс, когда вы поворачиваете регулятор на GameDAC или базовой станции.",  // KnobPopupHint
    L"Появляется, даже если всплывающие окна выключены.",  // BatteryAlertHint
    L"Для этой игры",  // PresetsForGame
    L"Введите для поиска…",  // MenuSearchHint
    L"Ничего не найдено",  // MenuNoMatches
    L"Сохранение через",  // EqSavingIn
    L"Готово",  // EqSaved
    L"Шумоподавление включено",  // NoiseCancellingOn
    L"Прозрачность включена",  // TransparencyOn
    L"Управление шумом выключено",  // NoiseControlOff
    L"Для управления шумом",  // NoisePopup
    L"Показывает режим, когда его меняют кнопкой на гарнитуре.",  // NoisePopupHint
    L"Управление шумом на экране базовой станции",  // NoiseScreen
    L"Ненадолго показывает там новый режим, когда его меняют кнопкой на гарнитуре, пока SteelSeries GG закрыт.",  // NoiseScreenHint
    L"Для звука по Bluetooth, например с телефона.",  // BluetoothEqHint
    L"Ваш голос в микрофоне гарнитуры, настраивается в самой гарнитуре: без виртуального кабеля и дополнительной задержки.",  // MicEqHint
    L"Исключить из ChatMix: у приложения останется своя громкость",  // TipLeaveOutOfChatMix
    L"вне ChatMix",  // OutOfChatMix
    L"Aux",  // Aux
    L"Эти приложения не зависят от ChatMix; их громкость задает ползунок «Aux» в микшере.",  // GroupAuxHint
    L"Группа «Aux»",  // AuxGroupToggle
    L"Вторая группа наподобие «Медиа», как Aux в SteelSeries Sonar: ее приложения не зависят от ChatMix и имеют свою громкость. В режиме виртуальных устройств ей нужно отдельное виртуальное устройство.",  // AuxGroupHint
    L"Нет · «Aux» играет вместе с игрой",  // RoutingAuxNone
    L"Устройство для Aux",  // RoutingAuxDevice
    L"«Aux» получает свой виртуальный кабель, отдельный от кабеля «Медиа»; какой именно — решаете вы. ChatMix не меняет его громкость: она задается только в Windows. Не выбирайте кабель, в который идет микрофон. Без кабеля «Aux» играет вместе с игрой.",  // RoutingAuxHint
    L"Эквалайзер Aux",  // ProfileAuxEq
    L"Выключить звук Aux",  // MuteAux
    L"Звук Aux выключен",  // AuxMuted
    L"Звук Aux включен",  // AuxUnmuted
    L"Хранить настройки рядом с приложением",  // PortableMode
    L"Портативный режим: настройки, пресеты и состояния плагинов хранятся в папке OpenChatMix.exe, а не в %APPDATA%, поэтому переносятся вместе с ним. При переключении они перемещаются, а OpenChatMix перезапускается.",  // PortableModeHint
    L"Не удалось перенести настройки. Возможно, папка приложения доступна только для чтения, как Program Files; переместите OpenChatMix.exe в папку, куда можно записывать.",  // PortableFailed
    L"Свое устройство гарнитуры",  // RoutingOwnDevice
    L"У этой гарнитуры есть свои устройства для игры и чата, поэтому виртуальное устройство здесь необязательно. Без него канал играет прямо в гарнитуру, без эквалайзера и плагинов.",  // RoutingOwnDeviceHint
    L"Эквалайзер работает на каналах с виртуальным устройством, а также на обработанном микрофоне.",  // EqNeedsDevice
    L"Подсветка",  // Lighting
    L"Подсветка чашек",  // EarcupLights
    L"Левая чашка",  // LeftEarcup
    L"Правая чашка",  // RightEarcup
    L"Микрофон включен",  // MicUnmutedLed
    L"Микрофон выключен",  // MicMutedLed
    L"Сохранено для",  // SoundDeviceLabel
    L"У каждых наушников и колонок свои эквалайзеры и плагины; устройство, которое используется впервые, начинает без них.",  // OutputSoundHint
    L"У каждого микрофона своя обработка: шумоподавление, эквалайзер, компрессор и плагины.",  // MicSoundHint
    L"Устройства",  // DevicesTitle
    L"Микрофоны",  // MicrophonesTab
    L"Переключать при отключении микрофона",  // MicSwitchOnLoss
    L"Его заменит первый подключенный микрофон из списка ниже.",  // MicSwitchOnLossHint
    L"Возвращаться на микрофон при подключении",  // MicReturnToPreferred
    L"Когда первый микрофон списка снова подключается, он опять становится основным.",  // MicReturnToPreferredHint
    L"Неподключенные и отключенные в Windows микрофоны здесь не показаны; виртуальные кабели скрыты. Микрофон, на который вы переключаетесь, становится микрофоном Windows по умолчанию (если им не назначен виртуальный кабель), а также входом обработки микрофона, если он там выбран. Щелкните микрофон, чтобы сразу перейти на него; клавиша «Следующий микрофон» идет в этом порядке.",  // MicPriorityHint
    L"Переключение при отключении и клавиша «Следующий микрофон» пропускают эти микрофоны. Перейти на такой микрофон можно щелчком по нему.",  // MicNeverSwitchToHint
    L"Все подключенные микрофоны в списке «Не переключаться на».",  // AllMicsExcluded
    L"Микрофоны не найдены",  // NoMicrophones
    L"Разрешать компьютеру засыпать",  // AllowSleep
    L"Windows не переходит в сон, пока открыт аудиопоток, а режим виртуальных устройств и обработка микрофона держат свои потоки открытыми. Если это включено, они закрывают их через минуту после того, как ни одно приложение не играет на виртуальные устройства и не записывает кабель, и открывают снова, когда какое-нибудь начнет; самое начало звука тогда может обрезаться.",  // AllowSleepHint
    L"Пауза: ни одно приложение не играет на виртуальные устройства",  // RoutingPaused
    L"Пауза: ни одно приложение не записывает кабель",  // MicPaused
    L"Устройство",  // ProfileDevice
    L"Все устройства",  // AllDevices
    L"Для всех наушников и колонок, у которых в этом профиле нет своих настроек.",  // ProfileAllDevicesHint
    L"Пока вы ничего не измените ниже, действуют настройки для всех устройств.",  // ProfileInheritsHint
    L"Действуют, пока вы пользуетесь этим устройством: если во время игры перейти на другое, применятся его пресеты.",  // ProfileOwnHint
    L"Брать настройки для всех устройств",  // ProfileUseAllDevices
    L"Индикатор микрофона",  // MuteLightStyle
    L"Горит",  // OptSteady
    L"Пульсирует",  // OptBreathing
    L"Экспериментально, по описанию самой SteelSeries и еще без проверки на гарнитуре: начните с малой громкости. Действует, только пока работает OpenChatMix, который задает его снова при каждом подключении или включении гарнитуры.",  // EqChipHint
    L"Обнаружение в ушах",  // InEarDetection
    L"Объемный звук",  // SurroundSound
    L"футляр",  // CaseBattery
    L"Пресет эквалайзера",  // EqualizerPreset
    L"Как в Windows по умолчанию",  // SameAsWindowsDefault
    L"Играет там же, где основной вывод. Выключите, чтобы задать каналу свои устройства в нужном порядке.",  // ChannelFollowHint
    L"Играет на устройстве Windows по умолчанию. Выключите, чтобы задать группе свои устройства в нужном порядке.",  // GroupFollowHint
    L"Играет на первом устройстве списка, которое подключено и включено, а когда оно отключается или его гарнитура выключается, переходит на следующее. Щелкните устройство, чтобы поставить его первым, или перетащите на другое место. Неподключенные устройства не показаны.",  // ChannelPriorityHint
    L"Все подключенные устройства в списке «Не воспроизводить на».",  // AllChannelDevicesExcluded
    L"Не воспроизводить на",  // NeverPlaysOn
    L"Эти устройства пропускаются. Если других устройств в списке не осталось, канал играет на основном выводе.",  // ChannelExcludedHint
    L"Эти устройства пропускаются. Если других устройств в списке не осталось, группа играет на устройстве Windows по умолчанию.",  // GroupExcludedHint
    L"Не воспроизводить здесь",  // TipNeverPlayHere
    L"Снова воспроизводить здесь",  // TipPlayHereAgain
    L"Мигать индикатором адаптера, пока гарнитура выключена",  // DongleLightBlink
    L"Пока работает дополнение с собственным экраном, вместо анимации показывается его экран.",  // IdleAddOnHint
    L"Загрузка…",  // AddOnLoading
    L"Поиск…",  // AddOnSearching
    L"Дополнение не ответило.",  // AddOnNoAnswer
    L"Показывать и во время звука",  // IdleWhileSound
    L"Звук не задерживает заставку. Визуализатор, если он включен, по-прежнему показывается первым, пока что-то играет.",  // IdleWhileSoundHint
    L"Показывается на дисплее гарнитуры и во время звука, чтобы OLED не выгорал. Регулятор возле дисплея или изменение в OpenChatMix возвращают обычный экран, пока снова не пройдет задержка.",  // IdleHintWhileSound
    L"Одно нажатие кнопки",  // NoiseButton
    L"ANC вкл./выкл.",  // NoiseButtonHeadset
    L"Прозрачность вкл./выкл.",  // NoiseButtonTransparency
    L"Ничего",  // NoiseButtonNothing
    L"Экспериментально и только пока OpenChatMix работает: когда нажатие включает ANC, он сразу переключает режим, так что ANC все же ненадолго включается. Нажатие при включенном ANC по-прежнему его выключает: гарнитура сообщает об этом так же, как меню базовой станции. Двойное нажатие и меню работают как раньше.",  // NoiseButtonHint
    L"Игра громче",  // GameLouder
    L"Игра тише",  // GameQuieter
    L"Чат громче",  // ChatLouder
    L"Чат тише",  // ChatQuieter
    L"Медиа громче",  // MediaLouder
    L"Медиа тише",  // MediaQuieter
    L"Aux громче",  // AuxLouder
    L"Aux тише",  // AuxQuieter
    L"Громкость",  // VolumeHotkeys
    L"Каждое нажатие меняет громкость на 5%. «Медиа» и «Aux» видны, пока их группа включена.",  // VolumeHotkeysHint
    L"Микрофон громче",  // MicLouder
    L"Микрофон тише",  // MicQuieter
    L"Значок панели",  // PanelIcon
    L"Такой же, как в трее",  // PanelIconLikeTray
    L"При равном балансе значок вверху панели принимает вид значка в трее. Выключите, чтобы выбрать другой.",  // PanelIconLikeTrayHint
    L"Android",  // BatteryAndroid
    L"Как в Android: зеленая во время зарядки, красная при 20% и меньше.",  // PanelBatteryAndroidHint
    L"Цвет батареи, выбранный выше, а во время зарядки и при 20% и меньше — более мягкие зеленый и красный из темы.",  // PanelBatteryThemeHint
    L"На этой гарнитуре баланс задает регулятор ChatMix. Приложения чата играют на ее устройстве Chat, остальные — на Game. Чтобы регулировать баланс в OpenChatMix, включите это в разделе Настройки → Звук.",  // BalanceOnHeadset
    L"Открыть в окне",  // TipOpenWindow
    L"Вернуть в панель",  // TipDockPanel
    L"Свернуть",  // TipMinimize
    L"Развернуть",  // TipMaximize
    L"Восстановить",  // TipRestore
    L"Закрыть",  // TipClose
    L"Открыть панель",  // TrayOpenPanel
    L"Открывать из трея",  // OpenFromTray
    L"Последнее",  // OpenLast
    L"Панель",  // OpenPanel
    L"Окно",  // OpenWindow
    L"Щелчок по значку в трее открывает выбранное. Другой вид доступен в меню трея и по кнопке вверху.",  // OpenFromTrayHint
    L"Баланс в OpenChatMix",  // BalanceInApp
    L"OpenChatMix не может прочитать регулятор ChatMix этой гарнитуры. Если это включено, баланс игры и чата задают ползунок и горячие клавиши, как для других наушников; оставьте регулятор посередине.",  // BalanceInAppHint
    L"Поддержать на Ko-fi",  // SupportKofi
    L"Полосы",  // EqBands
    L"Основное",  // SectionBasics
    L"Справка",  // SectionHelp
    L"Стиль",  // SectionStyle
    L"Действия",  // SectionActions
    L"Всплывающие окна",  // SectionPopups
    L"Прослушивание",  // SectionListening
    L"Обработка",  // SectionProcessing
    L"Дополнение",  // AddOnSection
    L"Выбрать, что здесь показывать",  // MixerCardsTip
    L"Для этой колонки ничего не выбрано.",  // MixerCardsEmpty
    L"Показывать в трее",  // TrayIconShown
    L"Без значка OpenChatMix продолжает работать, вместе с горячими клавишами и всплывающими окнами: чтобы открыть его, запустите его еще раз.",  // TrayIconShownHint
    L"Быстрые действия",  // QuickActions
    L"Карточки",  // MixerCardsSection
    L"Вкл.",  // OptOn
    L"Быстрые действия в микшере",  // MixerColumn
    L"В широком окне: переключатели из настроек, микрофон и устройства рядом с ChatMix и группами.",  // MixerColumnHint
    L"Тайм-аут экрана",  // ScreenTimeout
    L"После тайм-аута",  // ScreenTimeoutMode
    L"Затемнить",  // OptDim
    L"Звук приложения",  // SectionAppSound
    L"Добавлять звук приложения",  // MicAppSound
    L"Собеседники слышат приложение вместе с вашим голосом; эффекты микрофона на него не действуют. Выключите шумоподавление в Discord, иначе оно примет музыку за шум.",  // MicAppSoundHint
    L"Приложение",  // MicAppSource
    L"Громкость для других",  // MicAppLevel
    L"Тише, когда я говорю",  // MicAppDuck
    L"Звук приложения в микрофон",  // MicAppToggle
    L"Windows не может записывать здесь отдельное приложение: для этого нужна Windows 10 версии 2004 или новее.",  // MicAppUnavailable
    L"Показывается на дисплее гарнитуры, пока нет звука, чтобы OLED не выгорал. Звук или изменение в OpenChatMix возвращают обычный экран, а регулятор — нет.",  // IdleHintSilentKnob
    L"Показывается на дисплее гарнитуры и во время звука, чтобы OLED не выгорал. Изменение в OpenChatMix или горячая клавиша заставки возвращают обычный экран, пока снова не пройдет задержка, а регулятор — нет.",  // IdleHintWhileSoundSilentKnob
    L"Пока изображение меняется быстро, как в «Звездах» или быстром GIF, базовая станция не реагирует на собственные регулятор и кнопки. Те, что на гарнитуре, работают.",  // IdleFastHint
    L"Столбики, реагирующие на звук, заполняют весь дисплей гарнитуры, как в эквалайзере. В это время базовая станция не реагирует на собственные регулятор и кнопки, а те, что на гарнитуре, работают. Экраны дополнений, например сообщения Discord, показываются поверх.",  // VisualizerHintSilentKnob
    L"Это собственный тайм-аут базовой станции, и звук его не сдерживает. Пока показывается заставка OpenChatMix, свою станция не включает. Если «Запускать через» дольше, чем «Тайм-аут экрана», первой сработает станция.",  // ScreenTimeoutHint
    L"Включает и выключает эффект DTS, который SteelSeries GG устанавливает в Windows, а вместе с ним значок на базовой станции. GG может быть закрыт. Без этого эффекта меняется только значок.",  // SurroundHint
    L"Профиль объемного звука",  // SurroundProfile
    L"Профиль стерео",  // StereoProfile
    L"Усиление басов",  // BassEnhancement
    L"Усиление диалогов",  // DialogueEnhancement
    L"Студия",  // OptStudio
    L"Кино",  // OptCinema
    L"Стандартный",  // OptDefault
    L"Малая комната",  // OptSmallRoom
    L"Большая комната",  // OptLargeRoom
    L"Экспериментально, на гарнитуре еще не проверено. Профиль объемного звука действует на звук 5.1 и 7.1, профиль стерео — на двухканальный. Где ничего не выбрано, действует выбор, сделанный в GG: OpenChatMix не может его прочитать.",  // DtsHint
};
static_assert(IsComplete(kRussian), "every Text needs a translation");

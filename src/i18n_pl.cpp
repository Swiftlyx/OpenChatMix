#include "i18n_tables.h"

// Polish.
constexpr TextTable kPolish = {
    L"Brak słuchawek",  // NoHeadset
    L"Brak słuchawek · tylko skróty",  // NoHeadsetStatus
    L"Pokrętło: ChatMix",  // DialChatMix
    L"Pokrętło: głośność",  // DialVolume
    L"SteelSeries GG działa — zamknij go",  // GgRunning
    L"Gra",  // Game
    L"Czat",  // Chat
    L"Media",  // Media
    L"Dodaj",  // Add
    L"Aplikacje pojawią się tutaj, gdy tylko odtworzą dźwięk. Inne możesz dodać ręcznie.",  // AppsEmpty
    L"zamknięta",  // NotRunning
    L"Dodaj aplikację",  // AddApp
    L"Szukaj aplikacji",  // SearchApps
    L"Dodaj do",  // AddTo
    L"Wybierz .exe",  // BrowseExe
    L"Wybierz aplikację",  // BrowseTitle
    L"Aplikacje",  // BrowseFilter
    L"Brak uruchomionych aplikacji",  // NoRunningApps
    L"Nic nie znaleziono",  // NothingFound
    L"Ustawienia",  // Settings
    L"Skróty klawiszowe",  // Hotkeys
    L"Więcej gry",  // MoreGame
    L"Więcej czatu",  // MoreChat
    L"Po równo",  // Balanced
    L"po równo",  // BalancedSuffix
    L"Nie ustawiono",  // NotAssigned
    L"Naciśnij klawisze",  // PressKeys
    L"Kliknij skrót, aby go zmienić. Może to być też pojedynczy klawisz, na przykład pokrętło głośności na klawiaturze; inne aplikacje przestaną go wtedy otrzymywać.",  // HotkeyHintIdle
    L"Esc — anuluj · Backspace — wyczyść",  // HotkeyHintRecording
    L"Skróty na czerwono są zajęte przez inną aplikację",  // HotkeyTaken
    L"Skróty ustawisz w Ustawieniach",  // HotkeysInSettings
    L"Ogólne",  // General
    L"Język",  // LanguageLabel
    L"Uruchamiaj z systemem Windows",  // StartWithWindows
    L"Dla skrótów klawiszowych",  // ShowPopup
    L"Zamknij OpenChatMix",  // Quit
    L"Działa z dowolnymi słuchawkami lub głośnikami: balans dotyczy domyślnego wyjścia, a sterujesz nim skrótami klawiszowymi lub kółkiem myszy. Pokrętło ChatMix i ustawienia słuchawek działają w Arctis Nova Pro Wired i Wireless, Nova 7, 7X, 7 Gen 2, Nova Elite, Arctis 7+, Nova 5X i Arctis 7.",  // SupportFooter
    L"Otwórz",  // TrayOpen
    L"Ustawienia",  // TraySettings
    L"Połącz słuchawki ponownie",  // TrayReconnect
    L"Zakończ",  // TrayExit
    L"Słuchawki",  // HeadsetPage
    L"Korektor",  // Equalizer
    L"Własny",  // EqCustom
    L"Resetuj",  // EqReset
    L"Ten preset jest zapisany w słuchawkach. Aby edytować krzywą, wybierz „Własny”.",  // EqPresetActive
    L"Mikrofon",  // Microphone
    L"Głośność mikrofonu",  // MicVolume
    L"Odsłuch głosu",  // Sidetone
    L"Jasność diody wyciszenia",  // MicLed
    L"Dźwięk",  // Sound
    L"Wzmocnienie",  // Gain
    L"Ogranicznik głośności",  // VolumeLimiter
    L"Wyświetlacz",  // Display
    L"Jasność",  // Brightness
    L"Przyciemnij ekran po",  // ScreenDim
    L"Zasilanie",  // Power
    L"Autowyłączanie",  // AutoOff
    L"Łączność",  // Wireless
    L"Tryb 2,4 GHz",  // WirelessMode
    L"Bluetooth",  // Bluetooth
    L"Włączaj razem ze słuchawkami",  // BluetoothPowerOn
    L"Ściszaj grę podczas rozmów",  // BluetoothAutoMute
    L"Wył.",  // OptOff
    L"Niski",  // OptLow
    L"Średni",  // OptMedium
    L"Wysoki",  // OptHigh
    L"Nigdy",  // OptNever
    L"Wycisz",  // OptMute
    L"Szybkość",  // OptSpeed
    L"Zasięg",  // OptRange
    L"min",  // MinutesShort
    L"ms",  // MillisecondsShort
    L"Bateria",  // Battery
    L"ładowanie",  // Charging
    L"Słuchawki są wyłączone",  // HeadsetOff
    L"Ostrzegaj, gdy działa SteelSeries GG",  // WarnGg
    L"SteelSeries GG działa",  // GgBalloonTitle
    L"Uruchomiony GG przejmuje kontrolę nad słuchawkami. Zamknij go, aby korzystać z OpenChatMix.",  // GgBalloonText
    L"Routing dźwięku",  // Routing
    L"Tryb urządzeń wirtualnych",  // RoutingMode
    L"Miksuj grę i czat z dwóch wirtualnych urządzeń audio zamiast zmieniać głośność aplikacji.",  // RoutingModeHint
    L"Urządzenie gry",  // RoutingGame
    L"Urządzenie czatu",  // RoutingChat
    L"Wyjście",  // RoutingOutput
    L"Nie wybrano",  // NotSelected
    L"Słuchawki (automatycznie)",  // AutomaticHeadset
    L"Działa",  // RoutingRunning
    L"Wybierz urządzenia gry i czatu oraz wyjście",  // RoutingNeedsDevices
    L"Każdy kanał potrzebuje osobnego urządzenia i żaden nie może odtwarzać na urządzeniu innego",  // RoutingSameDevice
    L"Wybrane urządzenie jest niedostępne",  // RoutingDeviceMissing
    L"Ukryj",  // Dismiss
    L"Nie znaleziono urządzeń odtwarzania",  // NoPlaybackDevices
    L"Zapisz",  // EqSave
    L"Importuj",  // EqImport
    L"Folder",  // EqFolder
    L"Moje presety",  // MyPresets
    L"Presety korektora",  // PresetFilter
    L"Zapisz preset korektora",  // SavePresetTitle
    L"Importuj preset korektora",  // ImportPresetTitle
    L"Mój preset",  // DefaultPresetName
    L"Wygaszacz",  // IdleScreen
    L"Animacja",  // IdleAnimation
    L"Gwiazdy",  // IdleStars
    L"Zegar",  // IdleClock
    L"Gra w życie",  // IdleLife
    L"Ekran wyłączony",  // IdleBlank
    L"Obraz lub GIF",  // IdleImage
    L"Uruchom po",  // IdleDelay
    L"s",  // SecondsShort
    L"Plik",  // IdleFile
    L"Wybierz",  // IdleChoose
    L"Wybierz obraz lub GIF",  // IdleImageTitle
    L"Obrazy",  // ImageFilter
    L"Działa na wyświetlaczu słuchawek, gdy nie słychać dźwięku, aby OLED się nie wypalał. Dźwięk lub pokrętło obok wyświetlacza przywraca zwykły ekran.",  // IdleHint
    L"Teraz na ekranie",  // IdleShowing
    L"Przełączaj urządzenia razem z trybem",  // RoutingManage
    L"Włącza urządzenia gry i czatu i ustawia je jako domyślne w Windows na czas działania trybu, a wyłącza, gdy tryb się zatrzyma lub zamkniesz OpenChatMix.",  // RoutingManageHint
    L"Wybierz poniżej dowolne dwa wirtualne kable audio; popularne są wybierane automatycznie.",  // RoutingNoCables
    L"System Windows nie przełączył urządzeń",  // RoutingManageFailed
    L"Mikser",  // Mixer
    L"Grupy",  // Groups
    L"Brak aplikacji",  // GroupEmpty
    L"Głośnością tych aplikacji steruje strona gry. Trafiają tu też aplikacje bez grupy; usunięte pozostają poza ChatMix, dopóki nie dodasz ich ponownie.",  // GroupGameHint
    L"Głośnością tych aplikacji steruje strona czatu.",  // GroupChatHint
    L"Te aplikacje nie zależą od ChatMix; ich głośność ustawia suwak Media w mikserze.",  // GroupMediaHint
    L"Odtwarzanie na",  // PlaysOn
    L"Korektor działa w trybie urządzeń wirtualnych, w którym gra i czat przechodzą przez OpenChatMix, oraz na przetwarzanym mikrofonie.",  // EqNeedsRouting
    L"Ustawienia dźwięku",  // OpenAudioSettings
    L"Presety",  // Presets
    L"Pasmo",  // Band
    L"Szczytowy",  // FilterPeak
    L"Dolna półka",  // FilterLowShelf
    L"Górna półka",  // FilterHighShelf
    L"Dolnoprzepustowy",  // FilterLowPass
    L"Górnoprzepustowy",  // FilterHighPass
    L"Wycinający",  // FilterNotch
    L"Częstotliwość",  // Frequency
    L"Wzmocnienie",  // Level
    L"Przedwzmocnienie",  // Preamp
    L"Typ",  // FilterType
    L"OpenChatMix",  // PresetsBuiltin
    L"Z SteelSeries GG",  // PresetsSonar
    L"Wygląd",  // Appearance
    L"Motyw, kolor, tło",  // AppearanceSummary
    L"Dźwięk",  // AudioSection
    L"Grupy, urządzenia wirtualne, ściszanie",  // AudioSummary
    L"Powiadomienia",  // Notifications
    L"Okienka, bateria, SteelSeries GG",  // NotificationsSummary
    L"Profile aplikacji",  // Profiles
    L"Balans i korektory stosowane, gdy aplikacja jest uruchomiona",  // ProfilesSummary
    L"Motyw",  // Theme
    L"Auto",  // ThemeAuto
    L"Jasny",  // ThemeLight
    L"Ciemny",  // ThemeDark
    L"Kontrast",  // Contrast
    L"Standardowy",  // ContrastStandard
    L"Średni",  // ContrastMedium
    L"Wysoki",  // ContrastHigh
    L"Kolor",  // Color
    L"Kolor akcentu Windows",  // WindowsColor
    L"Własny kolor",  // CustomColor
    L"Odcień",  // Hue
    L"Nasycenie",  // Saturation
    L"Wpisz kod HEX, np. #3B82F6",  // HexHint
    L"Kolor gry",  // GameColor
    L"Kolor czatu",  // ChatColor
    L"Dobrany do koloru gry",  // ChatColorAuto
    L"Kolory pozostają stonowane, a czat zawsze ma inny odcień niż gra, więc obie strony łatwo odróżnić.",  // ColorsHint
    L"Tło",  // Background
    L"Akryl",  // Acrylic
    L"Mica",  // Mica
    L"Jednolite",  // Solid
    L"Ogranicz animacje",  // ReduceMotion
    L"Ikona w zasobniku",  // TrayIcon
    L"Kolorowa",  // TrayColor
    L"Monochromatyczna",  // TrayMono
    L"Grupa Media",  // MediaGroupToggle
    L"Aplikacje z grupy Media nie zależą od ChatMix i mają własną głośność. W trybie urządzeń wirtualnych Media wymagają osobnego urządzenia wirtualnego.",  // MediaGroupHint
    L"Kieruj aplikacje na ich urządzenia",  // AutoRoute
    L"Aplikacje czatu odtwarzają na urządzeniu czatu, wszystkie inne na urządzeniu gry. Niektóre przełączą się dopiero po ponownym uruchomieniu.",  // AutoRouteHint
    L"Ściszaj grę podczas czatu",  // Ducking
    L"Gdy na czacie słychać dźwięk, strona gry robi się cichsza.",  // DuckingHint
    L"Ściszaj o",  // DuckingAmount
    L"Dla pokrętła na słuchawkach",  // DialPopup
    L"Pokazuje balans, gdy obracasz pokrętło ChatMix na słuchawkach.",  // DialPopupHint
    L"Ostrzegaj o słabej baterii",  // BatteryAlert
    L"Ostrzegaj przy",  // BatteryThreshold
    L"Słaba bateria",  // BatteryLowTitle
    L"wkrótce naładuj",  // BatteryLowText
    L"Wycisz czat",  // MuteChat
    L"Czat wyciszony",  // ChatMuted
    L"Dźwięk czatu włączony",  // ChatUnmuted
    L"Dodaj grę",  // AddGame
    L"Dodaj aplikację lub grę: jej balans i korektory działają, gdy jest uruchomiona, i są cofane po jej zamknięciu.",  // NoProfiles
    L"Balans",  // ProfileBalance
    L"Korektor gry",  // ProfileGameEq
    L"Korektor słuchawek",  // ProfileHeadsetEq
    L"Bez zmian",  // Unchanged
    L"Usuń profil",  // RemoveProfile
    L"Korektor",  // Equalizers
    L"Efekty",  // EqEffects
    L"Wzmocnienie basów",  // BassBoost
    L"Wzmocnienie sopranów",  // TrebleBoost
    L"Wyrazistość głosu",  // VoiceClarity
    L"Inteligentna głośność",  // SmartVolume
    L"Wyrównuje głośne i ciche momenty.",  // SmartVolumeHint
    L"Wył.",  // EffectOff
    L"Cicho",  // SmartQuiet
    L"Średnio",  // SmartBalanced
    L"Głośno",  // SmartLoud
    L"Dodaje kartę Korektor: grę, czat i media można korygować w trybie urządzeń wirtualnych, a mikrofon zawsze.",  // EqFeatureHint
    L"Zarządzaj presetami…",  // ManagePresets
    L"Presety do gier",  // GamePresets
    L"Preset zastępuje własną krzywą; niezapisana krzywa trafi najpierw do Moich presetów.",  // GamePresetsHint
    L"Kopia zapasowa własnej krzywej",  // CurveBackup
    L"Aktualizacje",  // Updates
    L"Sprawdzaj aktualizacje",  // CheckUpdates
    L"Raz dziennie, z wydań projektu na GitHubie. Nic więcej nie jest wysyłane.",  // CheckUpdatesHint
    L"Sprawdź teraz",  // UpdateCheckNow
    L"Sprawdzanie…",  // UpdateChecking
    L"Aktualna wersja",  // UpdateCurrent
    L"Nowa wersja",  // UpdateAvailable
    L"Zainstaluj",  // UpdateInstall
    L"Pobieranie…",  // UpdateDownloading
    L"Nie udało się zaktualizować",  // UpdateFailed
    L"Nie udało się sprawdzić",  // UpdateCheckFailed
    L"Otwórz stronę",  // UpdateOpenPage
    L"Nową wersję możesz zainstalować w Ustawieniach.",  // UpdateBalloonText
    L"Wersja",  // VersionLabel
    L"Ikona przy równym balansie",  // TrayBalancedIcon
    L"skróty klawiszowe",  // HotkeysOnly
    L"Następne urządzenie wyjściowe",  // NextOutput
    L"Urządzenie wyjściowe",  // OutputDevice
    L"Brak innego wyjścia",  // NoOtherOutput
    L"Kółko myszy",  // WheelControl
    L"Przytrzymaj klawisze i obracaj kółko: w górę — więcej czatu, w dół — więcej gry. Kliknij kółko, aby wyrównać balans. Przechwytywana jest tylko ta kombinacja, więc powiększanie za pomocą Ctrl lub Ctrl + Alt i kółka nadal działa.",  // WheelControlHint
    L"Mik.",  // MicShort
    L"Tłumienie szumów, kompresor, korektor, wtyczki",  // MicSummary
    L"Przetwarzaj mikrofon",  // MicProcessing
    L"Przetworzony mikrofon trafia do wirtualnego kabla. Jego drugi koniec, na przykład CABLE Output, wybierz jako mikrofon w Discordzie, OBS lub grze.",  // MicProcessingHint
    L"Mikrofon",  // MicInput
    L"Wirtualny kabel",  // MicOutput
    L"Domyślny w Windows",  // MicDefaultInput
    L"Automatycznie (CABLE Input)",  // MicAutomaticCable
    L"Brak wirtualnego kabla dla mikrofonu. Zainstaluj VB-Audio Virtual Cable lub wybierz kabel.",  // MicNoCable
    L"Utrzymuj poziomy",  // MicKeepLevels
    L"Windows i aplikacje do rozmów same obniżają poziom mikrofonu. Ta opcja utrzymuje oba końce kabla na 100%, a mikrofon na 100% lub na poziomie ustawionym jego skrótami głośności.",  // MicKeepLevelsHint
    L"Tłumienie szumów",  // NoiseSuppressionLabel
    L"Standardowe",  // NoiseStandard
    L"Silne",  // NoiseStrong
    L"Standardowe usuwa szum wentylatorów, klawiatury i pokoju; Silne dodatkowo wycisza mikrofon, gdy nie mówisz.",  // NoiseHint
    L"Kompresor",  // CompressorLabel
    L"Lekki",  // CompressorLight
    L"Średni",  // CompressorMedium
    L"Mocny",  // CompressorStrong
    L"Cichą mowę podgłaśnia, a głośną ścisza.",  // CompressorHint
    L"Korektor",  // MicEqualizer
    L"Wtyczki",  // Plugins
    L"Efekty VST 2 i VST 3 działają po wbudowanych krokach, od góry do dołu; kliknij wtyczkę, aby otworzyć jej okno. Aby tłumić szumy za pomocą AI, dodaj DeepFilterNet-OpenChatMix.dll z wydań OpenChatMix na GitHubie lub, jeśli masz kartę NVIDIA RTX, NVAudioEffects.dll z pakietu NVIDIA Audio Effects.",  // PluginsHint
    L"Dodaj wtyczkę",  // AddPlugin
    L"Wybierz wtyczkę",  // PluginTitle
    L"Wtyczki",  // PluginFilter
    L"nie udało się załadować",  // PluginNotLoaded
    L"Urządzenia wyjściowe",  // OutputDevices
    L"Wyjścia i mikrofony: priorytet, przełączanie",  // DevicesSummary
    L"Przełączaj, gdy urządzenie się odłączy",  // SwitchOnLoss
    L"Dźwięk przechodzi na najwyższe urządzenie z listy poniżej, które jest nadal podłączone.",  // SwitchOnLossHint
    L"Wracaj na urządzenie po jego podłączeniu",  // ReturnToPreferred
    L"Gdy pierwsze urządzenie z listy znów się podłączy, dźwięk na nie wróci.",  // ReturnToPreferredHint
    L"Priorytet",  // Priority
    L"Odłączone i wyłączone urządzenia nie są tu widoczne. Aby takim zarządzać, najpierw włącz je w ustawieniach dźwięku Windows (System → Dźwięk → Wszystkie urządzenia dźwiękowe). Wirtualne kable są pominięte. Kliknij urządzenie, aby od razu go użyć; skrót „Następne urządzenie wyjściowe” działa w tej kolejności.",  // PriorityHint
    L"opóźnienie",  // AddsLatency
    L"Język, start z Windows, kopia zapasowa, dziennik, zamykanie",  // GeneralSummary
    L"Kolejność przetwarzania",  // ProcessingOrder
    L"Przeciągaj kroki, aby zmienić kolejność, w jakiej przechodzi przez nie mikrofon.",  // ProcessingOrderHint
    L"Słuchaj mikrofonu",  // MicMonitor
    L"Odtwarza przetworzony mikrofon w słuchawkach, aby wypróbować ustawienia i wtyczki. Inni nadal słyszą go tylko przez kabel.",  // MicMonitorHint
    L"Widoczne są tylko podłączone urządzenia; wirtualne kable są ukryte. Aby użyć wyłączonego urządzenia, włącz je w ustawieniach dźwięku Windows.",  // HiddenDevicesHint
    L"Widoczne są tylko podłączone urządzenia. Aby użyć wyłączonego urządzenia, włącz je w ustawieniach dźwięku Windows.",  // DisabledDevicesHint
    L"Kolory",  // TrayIconColors
    L"Zmiany następują od razu, bez ruchu; przewijanie pozostaje lekko płynne.",  // ReduceMotionHint
    L"Poziom",  // MicLevel
    L"Mowa ze szczytami około −12 dB brzmi dobrze; utrzymuj szczyty poniżej 0 dB, inaczej dźwięk będzie zniekształcony.",  // MicLevelHint
    L"kopia",  // CopySuffix
    L"Nigdy nie przełączaj na",  // NeverSwitchTo
    L"Przełączanie po odłączeniu i skrót „Następne urządzenie wyjściowe” pomijają te urządzenia. Nadal możesz użyć takiego urządzenia, klikając je.",  // NeverSwitchToHint
    L"Wszystkie podłączone urządzenia są na liście „Nigdy nie przełączaj na”.",  // AllOutputsExcluded
    L"Przy równym balansie ikona pokazuje stan baterii słuchawek, a podczas ładowania także błyskawicę. Przy słuchawkach, które nie podają stanu baterii, zostają słupki.",  // TrayBatteryHint
    L"Witaj w OpenChatMix",  // TourWelcomeTitle
    L"Balans gry i czatu jednym ruchem, na dowolnych słuchawkach lub głośnikach.",  // TourWelcomeText
    L"Ctrl + Alt + ← / → zmienia balans, Ctrl + Alt + ↓ go wyrównuje. Zmienisz je w Ustawienia → Skróty klawiszowe.",  // TourHotkeys
    L"W słuchawkach SteelSeries balans ustawisz też pokrętłem ChatMix.",  // TourDial
    L"Kliknij ikonę w zasobniku, aby otworzyć ten panel; ikona pokazuje balans.",  // TourTray
    L"Aplikacje w grupach",  // TourGroupsTitle
    L"ChatMix ścisza jedną ze stron: grę lub czat.",  // TourGroupsText
    L"Aplikacje należą do gry, chyba że przeniesiesz je do innej grupy.",  // TourGroupsGame
    L"Discord i czat grupowy Xbox od razu trafiają do czatu.",  // TourGroupsChat
    L"Aby dodać aplikację, otwórz grupę na stronie Mikser; ikona kosza usuwa ją z grupy.",  // TourGroupsAdd
    L"Dodatki, gdy ich potrzebujesz",  // TourExtrasTitle
    L"OpenChatMix pozostaje lekki: dodatkowe funkcje są wyłączone, dopóki ich nie włączysz, i dopiero wtedy zajmują pamięć.",  // TourExtrasText
    L"Grupa Media i korektor są wyłączone. Włącz je w Ustawienia → Dźwięk.",  // TourExtrasEq
    L"Tryb urządzeń wirtualnych daje grze i czatowi osobne urządzenia, do streamów i nagrań.",  // TourExtrasRouting
    L"Przetwarzanie mikrofonu dodaje tłumienie szumów, korektor i wtyczki VST.",  // TourExtrasMic
    L"Dopasuj do siebie",  // TourYoursTitle
    L"Kilka miejsc, do których warto zajrzeć.",  // TourYoursText
    L"Ustawienia → Wygląd: motyw, kolory i to, co ikona w zasobniku pokazuje przy równym balansie, na przykład baterię.",  // TourYoursLook
    L"Dla słuchawek SteelSeries pojawia się karta Słuchawki z ich ustawieniami, od korektora po mikrofon.",  // TourYoursHeadset
    L"OpenChatMix uruchamia się z systemem Windows. Zmienisz to i ponownie otworzysz ten przewodnik w Ustawienia → Ogólne.",  // TourYoursStart
    L"Pomiń",  // TourSkip
    L"Wstecz",  // TourBack
    L"Dalej",  // TourNext
    L"Zaczynamy",  // TourDone
    L"Pokaż przewodnik",  // TourShow
    L"Krótko o tym, co potrafi OpenChatMix",  // TourShowHint
    L"Wstecz",  // TipBack
    L"Nie ukrywaj panelu",  // TipPin
    L"Pozwól znów ukrywać panel",  // TipUnpin
    L"Poprzednie pasmo",  // TipPreviousBand
    L"Następne pasmo",  // TipNextBand
    L"Usuń wtyczkę",  // TipRemovePlugin
    L"Usuń z grupy; aplikacja znów będzie należeć do gry",  // TipRemoveFromGroup
    L"Nigdy nie przełączaj automatycznie na to urządzenie",  // TipNeverSwitch
    L"Znów przełączaj na to urządzenie",  // TipSwitchAgain
    L"Zmień nazwę",  // TipRename
    L"Utwórz kopię",  // TipCopy
    L"Usuń (do Kosza)",  // TipDelete
    L"Słupki",  // TipMarkBars
    L"Kwadrat",  // TipMarkSquare
    L"Pierścień",  // TipMarkRing
    L"Znak równości",  // TipMarkEquals
    L"Bateria słuchawek",  // TipMarkBattery
    L"Jak główne wyjście",  // SameAsOutput
    L"Brak · Media odtwarzane razem z grą",  // RoutingMediaNone
    L"Urządzenie wirtualne",  // RoutingDevice
    L"Odtwarzanie na",  // RoutingPlaysOn
    L"Urządzenie mediów",  // RoutingMediaDevice
    L"Aplikacje spoza grup Czat, Media i Aux odtwarzają na tym urządzeniu. Gdy tryb działa, jest ono domyślnym wyjściem, więc suwak na pasku zadań i klawisze głośności sterują nim i kanałami, które odtwarzają razem z nim.",  // RoutingGameHint
    L"Aplikacje z grupy Czat odtwarzają na tym urządzeniu. Gdy tryb działa, jest ono domyślnym urządzeniem komunikacyjnym, więc trafiają tu też rozmowy. ChatMix równoważy je z grą.",  // RoutingChatHint
    L"Media dostają własny wirtualny kabel, na przykład trzeci VB-Audio lub Virtual Audio Cable; który, wybierasz samodzielnie. ChatMix nie zmienia jego głośności: ustawia się ją tylko w Windows. Nie wybieraj kabla, do którego trafia mikrofon. Bez kabla Media są odtwarzane razem z grą.",  // RoutingMediaHint
    L"Wyjście liniowe",  // LineOut
    L"Na wyjściu liniowym",  // LineOutMode
    L"Głośniki",  // OptSpeakers
    L"Streaming",  // OptStreaming
    L"Stream: główny dźwięk",  // StreamMain
    L"Stream: wejście aux",  // StreamAux
    L"Stream: mikrofon",  // StreamMic
    L"Wygaszacz wł./wył.",  // StartScreensaver
    L"Brak wygaszacza",  // ScreensaverOffTitle
    L"Wybierz go na karcie Słuchawki",  // ScreensaverOffText
    L"Wycisz grę",  // MuteGame
    L"Gra wyciszona",  // GameMuted
    L"Dźwięk gry włączony",  // GameUnmuted
    L"Lista zawiera tylko wirtualne kable audio: kanał pobiera dźwięk z kabla, nigdy ze słuchawek ani głośników. Aby użyć wyłączonego kabla, włącz go w ustawieniach dźwięku Windows.",  // ChannelDevicesHint
    L"Korektor czatu",  // ProfileChatEq
    L"Korektor mediów",  // ProfileMediaEq
    L"Wypróbuj na słuchawkach",  // IdleTest
    L"Pokazuje go przez kilka sekund",  // IdleTestHint
    L"Testuj",  // IdleTestButton
    L"Wycisz media",  // MuteMedia
    L"Media wyciszone",  // MediaMuted
    L"Dźwięk mediów włączony",  // MediaUnmuted
    L"Ustępuje, gdy te aplikacje SteelSeries GG pokazują coś na ekranie: ",  // IdleGgApps
    L"Ikona Bluetooth",  // IdleBluetoothIcon
    L"Widoczna na wygaszaczu, gdy Bluetooth stacji bazowej jest włączony: świeci stale, gdy urządzenie jest połączone, miga powoli, gdy na nie czeka, i szybko podczas parowania.",  // IdleBluetoothIconHint
    L"U góry po lewej",  // CornerTopLeft
    L"U góry po prawej",  // CornerTopRight
    L"U dołu po lewej",  // CornerBottomLeft
    L"U dołu po prawej",  // CornerBottomRight
    L"Dodatki innych firm",  // AddOns
    L"Programy GameSense na wyświetlaczu słuchawek bez GG",  // AddOnsSummary
    L"Programy dla SteelSeries GameSense mogą pokazywać wiadomości i nie tylko na wyświetlaczu słuchawek przez OpenChatMix, gdy SteelSeries GG jest zamknięty. OpenChatMix nie zawiera takich programów: dodajesz ten, który już masz, wybierając jego plik, a OpenChatMix uruchamia go i pokazuje to, co wysyła.",  // AddOnsHint
    L"SteelSeries GG działa, więc sam pokazuje te programy. Dodatki uruchomią się, gdy zamkniesz GG przez jego ikonę w zasobniku.",  // AddOnsGgHint
    L"Dodatki wymagają słuchawek z ekranem, takich jak Arctis Nova Pro.",  // AddOnsNoDisplayHint
    L"Nie znaleziono pliku",  // AddOnMissing
    L"Działa",  // AddOnRunning
    L"Czeka na zamknięcie GG",  // AddOnsWaitGg
    L"Wymaga słuchawek z ekranem",  // AddOnsNoDisplay
    L"Nie działa",  // AddOnNotRunning
    L"Uruchamiaj z OpenChatMix",  // AddOnEnabled
    L"Działa, gdy SteelSeries GG jest zamknięty, i zatrzymuje się po uruchomieniu GG.",  // AddOnEnabledHint
    L"Pokazuje ekrany, które program opisuje dla wyświetlaczy SteelSeries.",  // AddOnGenericHint
    L"Usuń dodatek",  // AddOnRemove
    L"Wybierz program GameSense",  // AddOnBrowseTitle
    L"Mik. wyciszony",  // CardMuted
    L"Dołączasz",  // CardSelfJoined
    L"Wychodzisz",  // CardSelfLeft
    L"Dołącza do kanału",  // CardJoins
    L"Opuszcza kanał",  // CardLeaves
    L"Zdarzenia",  // AddOnEvents
    L"Co każde zdarzenie Discorda pokazuje na wyświetlaczu słuchawek, tak jak w SteelSeries GG.",  // AddOnEventsHint
    L"Wiadomość",  // EventMessage
    L"Ktoś mówi",  // EventVoiceActivity
    L"Ty mówisz",  // EventYourVoice
    L"Twój mikrofon wyciszony",  // EventMuted
    L"Ktoś dołącza do twojego kanału",  // EventUserJoined
    L"Ktoś opuszcza twój kanał",  // EventUserLeft
    L"Dołączasz do kanału",  // EventYouJoined
    L"Opuszczasz kanał",  // EventYouLeft
    L"Pokazuj na ekranie",  // AddOnShowEvent
    L"Powtarzanie",  // AddOnRepeat
    L"Raz",  // RepeatOnce
    L"Kilka razy",  // RepeatTimes
    L"Dopóki trwa",  // RepeatWhileOn
    L"Poniższe plansze są odtwarzane po kolei, potem wraca zwykły ekran.",  // RepeatHint
    L"Poniższe plansze są odtwarzane po kolei, dopóki trwa zdarzenie.",  // RepeatWhileOnHint
    L"Ile razy",  // AddOnTimes
    L"Plansze",  // AddOnDisplays
    L"Wyświetlane jedna po drugiej, każda przez swój czas. Przeciągnij planszę, aby ją przesunąć.",  // AddOnDisplaysHint
    L"Plansza",  // AddOnDisplay
    L"Dodaj planszę",  // AddOnAddDisplay
    L"Pokaż na słuchawkach",  // AddOnPreview
    L"Pokazuje, gdy dodatki działają, z przykładowymi imionami i tekstem.",  // AddOnPreviewHint
    L"Przywróć domyślne",  // AddOnReset
    L"Pokazuje",  // AddOnDisplayKind
    L"Tekst",  // AddOnKindText
    L"Obraz",  // AddOnKindImage
    L"Czas",  // AddOnLength
    L"Ikona",  // AddOnIcon
    L"Treść",  // AddOnWords
    L"Nagłówek jest pogrubiony obok ikony, a tekst pod nim. Dodaj pole, a zdarzenie je wypełni.",  // AddOnFieldsHint
    L"Nagłówek",  // AddOnHeading
    L"Tekst",  // AddOnText
    L"Tytuł",  // FieldTitle
    L"Wiadomość",  // FieldMessage
    L"Użytkownik",  // FieldUser
    L"Kanał",  // FieldChannel
    L"Plik obrazu",  // AddOnImageFile
    L"Obraz lub GIF, czarno-biały, na cały ekran.",  // AddOnImageHint
    L"Usuń planszę",  // AddOnRemoveDisplay
    L"Alex (#ogólny)",  // PreviewTitle
    L"Tak wygląda wiadomość na wyświetlaczu.",  // PreviewMessage
    L"Alex",  // PreviewUser
    L"Ogólny",  // PreviewChannel
    L"Wizualizator",  // Visualizer
    L"Pokazuj, gdy coś gra",  // VisualizerShow
    L"Słupki reagujące na dźwięk wypełniają cały wyświetlacz słuchawek, jak w korektorze. Obrót pokrętła na chwilę przywraca zwykły ekran; ekrany dodatków, takie jak wiadomości z Discorda, pojawiają się na wierzchu.",  // VisualizerHint
    L"Pokazuj dla",  // VisualizerFor
    L"Muzyki i wideo",  // VisualizerMedia
    L"Każdego dźwięku",  // VisualizerSound
    L"Gdy aplikacja zgłasza systemowi Windows odtwarzanie, tak jak w sterowaniu multimediami Windows: odtwarzacze, YouTube w przeglądarce itp. Słupki reagują tylko na tę aplikację, bez Discorda i gry.",  // VisualizerMediaHint
    L"Zawsze, gdy słuchawki odtwarzają dźwięk, także w grach i rozmowach.",  // VisualizerSoundHint
    L"2,4 GHz",  // Link24Ghz
    L"3,5 mm",  // LinkJack
    L"Kolor baterii",  // BatteryColor
    L"Motyw",  // BatteryByTheme
    L"Naładowanie",  // BatteryByCharge
    L"Bateria ma kolor akcentu motywu.",  // BatteryThemeHint
    L"Od zielonego, gdy pełna, do czerwonego, gdy pusta.",  // BatteryChargeHint
    L"Kopia zapasowa",  // SettingsBackup
    L"Eksportuj",  // SettingsExport
    L"Importuj",  // SettingsImport
    L"Ustawienia, presety i wtyczki w jednym pliku ZIP. Import uruchamia OpenChatMix ponownie, a obecne ustawienia zachowuje w Backups.",  // SettingsTransferHint
    L"Eksport ustawień",  // SettingsExportTitle
    L"Import ustawień",  // SettingsImportTitle
    L"Ustawienia OpenChatMix",  // SettingsFilter
    L"Zapisano:",  // SettingsExported
    L"Nie udało się zapisać pliku.",  // SettingsExportFailed
    L"Ten plik nie zawiera ustawień OpenChatMix.",  // SettingsImportFailed
    L"Następny mikrofon",  // NextMicrophone
    L"Brak innego mikrofonu",  // NoOtherMicrophone
    L"Mikrofon bez przetwarzania",  // MicProcessingOff
    L"Funkcja eksperymentalna na tych słuchawkach: jeśli dźwięk się nie zmienia, zgłoś to na GitHubie.",  // EqExperimental
    L"Maks. tłumienie szumów",  // DeepFilterReduction
    L"Niższe wartości zostawiają trochę odgłosów pokoju, co brzmi naturalniej; „Bez limitu” usuwa cały szum, jaki się da. DeepFilterNet dodaje około 30 ms.",  // DeepFilterReductionHint
    L"Bez limitu",  // DeepFilterUnlimited
    L"Postfiltr",  // DeepFilterPostFilter
    L"Usuwa trochę więcej szumu pozostałego między słowami; głos może brzmieć nieco cieniej.",  // DeepFilterPostFilterHint
    L"Domyślne w Windows",  // WindowsDefaultOutput
    L"Każda grupa może grać na osobnym urządzeniu bez wirtualnych kabli, na przykład gra i czat na słuchawkach, a media na głośnikach. Windows kieruje tam aplikacje grupy, a ChatMix nadal równoważy grę i czat.",  // GroupOutputsHint
    L"Efekty VST 2 i VST 3 działają na tym kanale przed jego głośnością, od góry do dołu; kliknij wtyczkę, aby otworzyć jej okno.",  // ChannelPluginsHint
    L"Aby usunąć szum z głosów innych osób, dodaj DeepFilterNet-OpenChatMix.dll z wydań OpenChatMix na GitHubie.",  // ChatPluginsHint
    L"Opóźnienie wtyczek",  // PluginsLatency
    L"Niższe wartości zostawiają trochę odgłosów pokoju, co brzmi naturalniej; „Bez limitu” usuwa cały szum, jaki się da. Na kanale DeepFilterNet filtruje miks obu stron i dodaje około 40 ms.",  // DeepFilterChannelHint
    L"Odsłuch głosu, mikrofon na wysięgniku",  // SidetoneBoomMic
    L"Odsłuch głosu, mikrofon wbudowany",  // SidetoneOnEarMic
    L"Kontrola hałasu",  // NoiseControl
    L"Poziom redukcji hałasu",  // NoiseCancellingLevel
    L"Poziom transparentności",  // TransparencyLevel
    L"Ekran główny",  // HomeScreen
    L"Transparentność",  // OptTransparency
    L"ANC",  // OptNoiseCancelling
    L"Szczegółowy",  // OptDetailed
    L"Prosty",  // OptSimple
    L"Ustawienia tych słuchawek są eksperymentalne: opierają się na opisie ich protokołu i nie zostały jeszcze na nich potwierdzone. Jeśli któreś nie działa, zgłoś to na GitHubie.",  // HeadsetExperimental
    L"Tryb",  // NoiseMode
    L"Diagnostyka",  // LogSection
    L"Zapisuj dziennik",  // LogEnabled
    L"OpenChatMix.log zapisuje to, co zgłaszają słuchawki, oraz błędy, na potrzeby zgłoszeń na GitHubie. Może zawierać nazwy urządzeń i aplikacji; wyłącz go, gdy skończysz.",  // LogHint
    L"Otwórz folder dziennika",  // LogFolder
    L"Dla pokrętła w trybie głośności",  // VolumePopup
    L"Pokazuje głośność słuchawek, gdy obracasz pokrętło na GameDAC lub stacji bazowej.",  // VolumePopupHint
    L"Głośność słuchawek",  // HeadsetVolume
    L"zapasowa",  // SpareBattery
    L"Efekt",  // NvidiaAfxEffect
    L"Szum",  // NvidiaAfxNoise
    L"Pogłos pokoju",  // NvidiaAfxEcho
    L"Oba",  // NvidiaAfxBoth
    L"Siła",  // NvidiaAfxIntensity
    L"Niższe wartości zostawiają więcej oryginalnego dźwięku.",  // NvidiaAfxIntensityHint
    L"Ładowanie modelu na kartę graficzną…",  // NvidiaAfxLoading
    L"Działa na karcie graficznej NVIDIA.",  // NvidiaAfxReady
    L"Model się nie załadował, więc dźwięk przechodzi bez zmian. Zainstaluj pakiet NVIDIA Audio Effects dla tej karty graficznej; włączony dziennik poda przyczynę.",  // NvidiaAfxFailed
    L"Pokazuj okienka",  // ShowPopups
    L"Balans, głośność i krótkie komunikaty w rogu ekranu.",  // ShowPopupsHint
    L"Róg ekranu",  // PopupCorner
    L"Dla pokrętła w trybie ChatMix",  // KnobPopup
    L"Pokazuje balans, gdy obracasz pokrętło na GameDAC lub stacji bazowej.",  // KnobPopupHint
    L"Pojawia się nawet przy wyłączonych okienkach.",  // BatteryAlertHint
    L"Dla tej gry",  // PresetsForGame
    L"Pisz, aby wyszukać…",  // MenuSearchHint
    L"Nic nie znaleziono",  // MenuNoMatches
    L"Zapis za",  // EqSavingIn
    L"Gotowe",  // EqSaved
    L"Redukcja hałasu włączona",  // NoiseCancellingOn
    L"Transparentność włączona",  // TransparencyOn
    L"Kontrola hałasu wyłączona",  // NoiseControlOff
    L"Dla kontroli hałasu",  // NoisePopup
    L"Pokazuje tryb, gdy zmienisz go przyciskiem na słuchawkach.",  // NoisePopupHint
    L"Kontrola hałasu na ekranie stacji bazowej",  // NoiseScreen
    L"Pokazuje tam przez chwilę nowy tryb, gdy zmienisz go przyciskiem na słuchawkach, a SteelSeries GG jest zamknięty.",  // NoiseScreenHint
    L"Dla dźwięku przez Bluetooth, na przykład z telefonu.",  // BluetoothEqHint
    L"Twój głos w mikrofonie słuchawek, ustawiany w samych słuchawkach: bez wirtualnego kabla i bez dodatkowego opóźnienia.",  // MicEqHint
    L"Wyklucz z ChatMix: aplikacja zachowa własną głośność",  // TipLeaveOutOfChatMix
    L"poza ChatMix",  // OutOfChatMix
    L"Aux",  // Aux
    L"Te aplikacje nie zależą od ChatMix; ich głośność ustawia suwak Aux w mikserze.",  // GroupAuxHint
    L"Grupa Aux",  // AuxGroupToggle
    L"Druga grupa podobna do Media, jak Aux w SteelSeries Sonar: jej aplikacje nie zależą od ChatMix i mają własną głośność. W trybie urządzeń wirtualnych Aux wymaga osobnego urządzenia wirtualnego.",  // AuxGroupHint
    L"Brak · Aux odtwarzany razem z grą",  // RoutingAuxNone
    L"Urządzenie Aux",  // RoutingAuxDevice
    L"Aux dostaje własny wirtualny kabel, inny niż Media; który, wybierasz samodzielnie. ChatMix nie zmienia jego głośności: ustawia się ją tylko w Windows. Nie wybieraj kabla, do którego trafia mikrofon. Bez kabla Aux jest odtwarzany razem z grą.",  // RoutingAuxHint
    L"Korektor Aux",  // ProfileAuxEq
    L"Wycisz Aux",  // MuteAux
    L"Aux wyciszony",  // AuxMuted
    L"Dźwięk Aux włączony",  // AuxUnmuted
    L"Trzymaj ustawienia obok aplikacji",  // PortableMode
    L"Tryb przenośny: ustawienia, presety i stany wtyczek są w folderze OpenChatMix.exe zamiast w %APPDATA%, więc przenoszą się razem z nim. Przełączenie przenosi je i ponownie uruchamia OpenChatMix.",  // PortableModeHint
    L"Nie udało się przenieść ustawień. Folder aplikacji może być tylko do odczytu, jak Program Files; przenieś OpenChatMix.exe do folderu, w którym możesz zapisywać.",  // PortableFailed
    L"Własne urządzenie słuchawek",  // RoutingOwnDevice
    L"Te słuchawki mają własne urządzenia gry i czatu, więc urządzenie wirtualne jest tu opcjonalne. Bez niego kanał gra bezpośrednio na słuchawkach, bez korektora i wtyczek.",  // RoutingOwnDeviceHint
    L"Korektor działa na kanałach z urządzeniem wirtualnym oraz na przetwarzanym mikrofonie.",  // EqNeedsDevice
    L"Podświetlenie",  // Lighting
    L"Podświetlenie nauszników",  // EarcupLights
    L"Lewy nausznik",  // LeftEarcup
    L"Prawy nausznik",  // RightEarcup
    L"Mikrofon włączony",  // MicUnmutedLed
    L"Mikrofon wyciszony",  // MicMutedLed
    L"Zapisano dla",  // SoundDeviceLabel
    L"Każde słuchawki i głośniki mają własne korektory i wtyczki; urządzenie użyte po raz pierwszy zaczyna bez nich.",  // OutputSoundHint
    L"Każdy mikrofon ma własne przetwarzanie: tłumienie szumów, korektor, kompresor i wtyczki.",  // MicSoundHint
    L"Urządzenia",  // DevicesTitle
    L"Mikrofony",  // MicrophonesTab
    L"Przełączaj, gdy mikrofon się odłączy",  // MicSwitchOnLoss
    L"Zastąpi go najwyższy mikrofon z listy poniżej, który jest nadal podłączony.",  // MicSwitchOnLossHint
    L"Wracaj na mikrofon po jego podłączeniu",  // MicReturnToPreferred
    L"Gdy pierwszy mikrofon z listy znów się podłączy, ponownie przejmie swoją rolę.",  // MicReturnToPreferredHint
    L"Odłączone i wyłączone mikrofony nie są tu widoczne; wirtualne kable są pominięte. Mikrofon, na który przełączasz, staje się domyślnym w Windows (chyba że domyślny jest wirtualny kabel) oraz wejściem przetwarzania mikrofonu, jeśli jakieś tam wybrano. Kliknij mikrofon, aby od razu go użyć; skrót „Następny mikrofon” działa w tej kolejności.",  // MicPriorityHint
    L"Przełączanie po odłączeniu i skrót „Następny mikrofon” pomijają te mikrofony. Nadal możesz użyć takiego mikrofonu, klikając go.",  // MicNeverSwitchToHint
    L"Wszystkie podłączone mikrofony są na liście „Nigdy nie przełączaj na”.",  // AllMicsExcluded
    L"Nie znaleziono mikrofonów",  // NoMicrophones
    L"Pozwalaj na uśpienie komputera",  // AllowSleep
    L"Windows nie usypia komputera, gdy otwarty jest strumień audio, a tryb urządzeń wirtualnych i przetwarzanie mikrofonu trzymają swoje otwarte. Z tą opcją zamykają je minutę po tym, jak żadna aplikacja nie odtwarza na urządzeniach wirtualnych ani nie nagrywa kabla, i otwierają ponownie, gdy któraś zacznie; sam początek dźwięku może wtedy zostać ucięty.",  // AllowSleepHint
    L"Wstrzymano: żadna aplikacja nie odtwarza na urządzeniach wirtualnych",  // RoutingPaused
    L"Wstrzymano: żadna aplikacja nie nagrywa kabla",  // MicPaused
    L"Urządzenie",  // ProfileDevice
    L"Wszystkie urządzenia",  // AllDevices
    L"Dla wszystkich słuchawek i głośników, które nie mają w tym profilu własnych ustawień.",  // ProfileAllDevicesHint
    L"Używa ustawień dla wszystkich urządzeń, dopóki nie zmienisz czegoś poniżej.",  // ProfileInheritsHint
    L"Działają, gdy używasz tego urządzenia: jeśli podczas gry przełączysz się na inne, zastosowane zostaną jego presety.",  // ProfileOwnHint
    L"Użyj ustawień dla wszystkich urządzeń",  // ProfileUseAllDevices
    L"Kontrolka wyciszenia",  // MuteLightStyle
    L"Świeci",  // OptSteady
    L"Pulsuje",  // OptBreathing
    L"Funkcja eksperymentalna, według opisu samego SteelSeries, jeszcze niesprawdzona na słuchawkach: zacznij od niskiej głośności. Działa tylko, gdy działa OpenChatMix, który ustawia ją ponownie za każdym razem, gdy słuchawki się połączą lub włączą.",  // EqChipHint
    L"Wykrywanie noszenia",  // InEarDetection
    L"Dźwięk przestrzenny",  // SurroundSound
    L"etui",  // CaseBattery
    L"Preset korektora",  // EqualizerPreset
    L"Jak domyślne w Windows",  // SameAsWindowsDefault
    L"Odtwarza tam, gdzie główne wyjście. Wyłącz, aby przypisać kanałowi własne urządzenia w wybranej kolejności.",  // ChannelFollowHint
    L"Odtwarza na domyślnym urządzeniu Windows. Wyłącz, aby przypisać grupie własne urządzenia w wybranej kolejności.",  // GroupFollowHint
    L"Odtwarza na pierwszym urządzeniu z listy, które jest podłączone i włączone, a gdy się ono odłączy lub jego słuchawki się wyłączą, przechodzi na następne. Kliknij urządzenie, aby ustawić je jako pierwsze, lub przeciągnij je w inne miejsce. Niepodłączone urządzenia nie są widoczne.",  // ChannelPriorityHint
    L"Wszystkie podłączone urządzenia są na liście „Nigdy nie odtwarzaj na”.",  // AllChannelDevicesExcluded
    L"Nigdy nie odtwarzaj na",  // NeverPlaysOn
    L"Te urządzenia są pomijane. Gdy na liście nie ma już innego urządzenia, kanał gra na głównym wyjściu.",  // ChannelExcludedHint
    L"Te urządzenia są pomijane. Gdy na liście nie ma już innego urządzenia, grupa gra na domyślnym urządzeniu Windows.",  // GroupExcludedHint
    L"Nigdy nie odtwarzaj tutaj",  // TipNeverPlayHere
    L"Znów odtwarzaj tutaj",  // TipPlayHereAgain
    L"Migaj diodą adaptera, gdy słuchawki są wyłączone",  // DongleLightBlink
    L"Gdy działa dodatek z własnym ekranem, zamiast animacji widać jego ekran.",  // IdleAddOnHint
    L"Ładowanie…",  // AddOnLoading
    L"Wyszukiwanie…",  // AddOnSearching
    L"Dodatek nie odpowiedział.",  // AddOnNoAnswer
    L"Pokazuj także podczas dźwięku",  // IdleWhileSound
    L"Dźwięk nie wstrzymuje wygaszacza. Włączony wizualizator nadal ma pierwszeństwo, gdy coś gra.",  // IdleWhileSoundHint
    L"Działa na wyświetlaczu słuchawek także podczas odtwarzania dźwięku, aby OLED się nie wypalał. Pokrętło obok wyświetlacza lub zmiana w OpenChatMix przywraca zwykły ekran do ponownego upływu opóźnienia.",  // IdleHintWhileSound
    L"Jedno naciśnięcie",  // NoiseButton
    L"ANC wł./wył.",  // NoiseButtonHeadset
    L"Transparentność wł./wył.",  // NoiseButtonTransparency
    L"Nic",  // NoiseButtonNothing
    L"Funkcja eksperymentalna, tylko gdy działa OpenChatMix: gdy naciśnięcie włączy ANC, aplikacja zaraz potem przełącza tryb, więc ANC i tak włącza się na chwilę. Naciśnięcie przy włączonym ANC nadal go wyłącza, bo słuchawki zgłaszają to tak samo jak menu stacji bazowej. Dwukrotne naciśnięcie i menu działają jak dotąd.",  // NoiseButtonHint
    L"Gra głośniej",  // GameLouder
    L"Gra ciszej",  // GameQuieter
    L"Czat głośniej",  // ChatLouder
    L"Czat ciszej",  // ChatQuieter
    L"Media głośniej",  // MediaLouder
    L"Media ciszej",  // MediaQuieter
    L"Aux głośniej",  // AuxLouder
    L"Aux ciszej",  // AuxQuieter
    L"Głośność",  // VolumeHotkeys
    L"Każde naciśnięcie zmienia głośność o 5%. Media i Aux są widoczne, gdy ich grupa jest włączona.",  // VolumeHotkeysHint
    L"Mikrofon głośniej",  // MicLouder
    L"Mikrofon ciszej",  // MicQuieter
    L"Ikona panelu",  // PanelIcon
    L"Taka jak w zasobniku",  // PanelIconLikeTray
    L"Przy równym balansie ikona u góry panelu przyjmuje znak ikony z zasobnika. Wyłącz, aby wybrać inny.",  // PanelIconLikeTrayHint
    L"Android",  // BatteryAndroid
    L"Jak w Androidzie: zielona podczas ładowania, czerwona przy 20% lub mniej.",  // PanelBatteryAndroidHint
    L"W kolorze baterii wybranym powyżej, a podczas ładowania i przy 20% lub mniej w łagodniejszej zieleni i czerwieni motywu.",  // PanelBatteryThemeHint
    L"Na tych słuchawkach balans ustawia pokrętło ChatMix. Aplikacje czatu grają na urządzeniu Chat, pozostałe na Game. Aby ustawiać balans w OpenChatMix, włącz to w Ustawienia → Dźwięk.",  // BalanceOnHeadset
    L"Otwórz w oknie",  // TipOpenWindow
    L"Wróć do panelu",  // TipDockPanel
    L"Minimalizuj",  // TipMinimize
    L"Maksymalizuj",  // TipMaximize
    L"Przywróć",  // TipRestore
    L"Zamknij",  // TipClose
    L"Otwórz panel",  // TrayOpenPanel
    L"Otwieraj z zasobnika",  // OpenFromTray
    L"Ostatnie",  // OpenLast
    L"Panel",  // OpenPanel
    L"Okno",  // OpenWindow
    L"Otwiera się po kliknięciu ikony w zasobniku. Drugi widok otworzysz z menu zasobnika i przyciskiem u góry.",  // OpenFromTrayHint
    L"Balans w OpenChatMix",  // BalanceInApp
    L"OpenChatMix nie może odczytać pokrętła ChatMix tych słuchawek. Po włączeniu balans gry i czatu ustawiają suwak i skróty klawiszowe, jak przy innych słuchawkach; pokrętło zostaw pośrodku.",  // BalanceInAppHint
    L"Wesprzyj na Ko-fi",  // SupportKofi
    L"Pasma",  // EqBands
    L"Podstawowe",  // SectionBasics
    L"Pomoc",  // SectionHelp
    L"Styl",  // SectionStyle
    L"Akcje",  // SectionActions
    L"Okienka",  // SectionPopups
    L"Odsłuch",  // SectionListening
    L"Przetwarzanie",  // SectionProcessing
    L"Dodatek",  // AddOnSection
    L"Wybierz, co tu pokazywać",  // MixerCardsTip
    L"Nic nie wybrano dla tej kolumny.",  // MixerCardsEmpty
    L"Pokazuj w zasobniku",  // TrayIconShown
    L"Bez ikony OpenChatMix działa dalej, razem ze skrótami klawiszowymi i okienkami: aby go otworzyć, uruchom go jeszcze raz.",  // TrayIconShownHint
    L"Szybkie akcje",  // QuickActions
    L"Karty",  // MixerCardsSection
    L"Wł.",  // OptOn
    L"Szybkie akcje w Mikserze",  // MixerColumn
    L"W szerokim oknie: przełączniki z ustawień, mikrofon i urządzenia obok ChatMix i grup.",  // MixerColumnHint
    L"Limit czasu ekranu",  // ScreenTimeout
    L"Po upływie limitu",  // ScreenTimeoutMode
    L"Przyciemnij",  // OptDim
    L"Dźwięk aplikacji",  // SectionAppSound
    L"Dodaj dźwięk aplikacji",  // MicAppSound
    L"Inni słyszą aplikację razem z twoim głosem; efekty mikrofonu na nią nie działają. Wyłącz tłumienie szumów w Discordzie, bo uzna muzykę za szum.",  // MicAppSoundHint
    L"Aplikacja",  // MicAppSource
    L"Głośność dla innych",  // MicAppLevel
    L"Ciszej, gdy mówię",  // MicAppDuck
    L"Dźwięk aplikacji w mikrofonie",  // MicAppToggle
    L"Windows nie może tu nagrywać pojedynczej aplikacji: wymaga to systemu Windows 10 w wersji 2004 lub nowszej.",  // MicAppUnavailable
    L"Działa na wyświetlaczu słuchawek, gdy nie słychać dźwięku, aby OLED się nie wypalał. Dźwięk lub zmiana w OpenChatMix przywraca zwykły ekran, a pokrętło nie.",  // IdleHintSilentKnob
    L"Działa na wyświetlaczu słuchawek także podczas odtwarzania dźwięku, aby OLED się nie wypalał. Zmiana w OpenChatMix lub skrót wygaszacza przywraca zwykły ekran do ponownego upływu opóźnienia, a pokrętło nie.",  // IdleHintWhileSoundSilentKnob
    L"Gdy obraz zmienia się szybko, jak przy „Gwiazdach” lub szybkim GIF-ie, stacja bazowa nie reaguje na własne pokrętło i przyciski. Te na słuchawkach działają nadal.",  // IdleFastHint
    L"Słupki reagujące na dźwięk wypełniają cały wyświetlacz słuchawek, jak w korektorze. W tym czasie stacja bazowa nie reaguje na własne pokrętło i przyciski; te na słuchawkach działają nadal. Ekrany dodatków, takie jak wiadomości z Discorda, pojawiają się na wierzchu.",  // VisualizerHintSilentKnob
    L"To własny limit czasu stacji bazowej, a dźwięk go nie wstrzymuje. Gdy działa wygaszacz OpenChatMix, stacja bazowa nie włącza swojego. Jeśli „Uruchom po” jest dłuższe niż „Limit czasu ekranu”, najpierw zadziała stacja bazowa.",  // ScreenTimeoutHint
    L"Włącza i wyłącza efekt DTS, który SteelSeries GG instaluje w Windows, a wraz z nim ikonę na stacji bazowej. GG może być zamknięty. Bez tego efektu zmienia się tylko ikona.",  // SurroundHint
    L"Profil przestrzenny",  // SurroundProfile
    L"Profil stereo",  // StereoProfile
    L"Wzmocnienie basów",  // BassEnhancement
    L"Wzmocnienie dialogów",  // DialogueEnhancement
    L"Studio",  // OptStudio
    L"Kino",  // OptCinema
    L"Domyślny",  // OptDefault
    L"Mały pokój",  // OptSmallRoom
    L"Duży pokój",  // OptLargeRoom
    L"Eksperymentalne, jeszcze niewypróbowane na słuchawkach. Profil przestrzenny dotyczy dźwięku 5.1 i 7.1, a profil stereo – dwukanałowego. Tam, gdzie nic nie jest zaznaczone, pozostaje wybór z GG: OpenChatMix nie może go odczytać.",  // DtsHint
};
static_assert(IsComplete(kPolish), "every Text needs a translation");

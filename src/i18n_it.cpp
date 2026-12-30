#include "i18n_tables.h"

// Italian.
constexpr TextTable kItalian = {
    L"Nessuna cuffia",  // NoHeadset
    L"Nessuna cuffia · solo scorciatoie",  // NoHeadsetStatus
    L"Manopola: ChatMix",  // DialChatMix
    L"Manopola: volume",  // DialVolume
    L"SteelSeries GG è in esecuzione: chiudilo",  // GgRunning
    L"Gioco",  // Game
    L"Chat",  // Chat
    L"Media",  // Media
    L"Aggiungi",  // Add
    L"Le app compaiono qui appena riproducono un suono. Puoi aggiungere le altre manualmente.",  // AppsEmpty
    L"non avviata",  // NotRunning
    L"Aggiungi app",  // AddApp
    L"Cerca app",  // SearchApps
    L"Aggiungi a",  // AddTo
    L"Sfoglia .exe",  // BrowseExe
    L"Scegli un'app",  // BrowseTitle
    L"Applicazioni",  // BrowseFilter
    L"Nessuna app in esecuzione",  // NoRunningApps
    L"Nessun risultato",  // NothingFound
    L"Impostazioni",  // Settings
    L"Scorciatoie",  // Hotkeys
    L"Più gioco",  // MoreGame
    L"Più chat",  // MoreChat
    L"Bilanciato",  // Balanced
    L"bilanciato",  // BalancedSuffix
    L"Non impostata",  // NotAssigned
    L"Premi i tasti",  // PressKeys
    L"Fai clic su una scorciatoia per modificarla. Va bene anche un solo tasto, come la manopola del volume di una tastiera; in tal caso non funziona più nelle altre app.",  // HotkeyHintIdle
    L"Esc per annullare · Backspace per cancellare",  // HotkeyHintRecording
    L"Le scorciatoie in rosso sono usate da un'altra app",  // HotkeyTaken
    L"Imposta le scorciatoie in Impostazioni",  // HotkeysInSettings
    L"Generale",  // General
    L"Lingua",  // LanguageLabel
    L"Avvia con Windows",  // StartWithWindows
    L"Per le scorciatoie",  // ShowPopup
    L"Esci da OpenChatMix",  // Quit
    L"Funziona con qualsiasi cuffia o altoparlante: il bilanciamento si applica all'output predefinito e si regola con le scorciatoie o la rotellina del mouse. La manopola ChatMix e le impostazioni native funzionano su Arctis Nova Pro Wired e Wireless, Nova 7, 7X, 7 Gen 2, Nova Elite, Arctis 7+, Nova 5X e Arctis 7.",  // SupportFooter
    L"Apri",  // TrayOpen
    L"Impostazioni",  // TraySettings
    L"Ricollega le cuffie",  // TrayReconnect
    L"Esci",  // TrayExit
    L"Cuffie",  // HeadsetPage
    L"Equalizzatore",  // Equalizer
    L"Personalizzato",  // EqCustom
    L"Reimposta",  // EqReset
    L"Questo preset è salvato nelle cuffie. Scegli Personalizzato per modificare la curva.",  // EqPresetActive
    L"Microfono",  // Microphone
    L"Volume microfono",  // MicVolume
    L"Sidetone",  // Sidetone
    L"Luminosità LED microfono muto",  // MicLed
    L"Audio",  // Sound
    L"Guadagno",  // Gain
    L"Limitatore di volume",  // VolumeLimiter
    L"Schermo",  // Display
    L"Luminosità",  // Brightness
    L"Attenua lo schermo dopo",  // ScreenDim
    L"Alimentazione",  // Power
    L"Spegnimento automatico",  // AutoOff
    L"Wireless",  // Wireless
    L"Modalità 2,4 GHz",  // WirelessMode
    L"Bluetooth",  // Bluetooth
    L"Attiva con le cuffie",  // BluetoothPowerOn
    L"Abbassa il gioco durante le chiamate",  // BluetoothAutoMute
    L"Off",  // OptOff
    L"Basso",  // OptLow
    L"Medio",  // OptMedium
    L"Alto",  // OptHigh
    L"Mai",  // OptNever
    L"Muto",  // OptMute
    L"Velocità",  // OptSpeed
    L"Portata",  // OptRange
    L"min",  // MinutesShort
    L"ms",  // MillisecondsShort
    L"Batteria",  // Battery
    L"in carica",  // Charging
    L"Le cuffie sono spente",  // HeadsetOff
    L"Avvisa se SteelSeries GG è in esecuzione",  // WarnGg
    L"SteelSeries GG è in esecuzione",  // GgBalloonTitle
    L"Finché è in esecuzione, GG prende il controllo delle cuffie. Esci da GG per usare OpenChatMix.",  // GgBalloonText
    L"Routing audio",  // Routing
    L"Modalità dispositivi virtuali",  // RoutingMode
    L"Miscela Gioco e Chat da due dispositivi audio virtuali invece di modificare il volume delle app.",  // RoutingModeHint
    L"Dispositivo Gioco",  // RoutingGame
    L"Dispositivo Chat",  // RoutingChat
    L"Output",  // RoutingOutput
    L"Non selezionato",  // NotSelected
    L"Cuffie (automatico)",  // AutomaticHeadset
    L"Attiva",  // RoutingRunning
    L"Scegli un dispositivo per Gioco e uno per Chat, e un output",  // RoutingNeedsDevices
    L"Ogni canale richiede un dispositivo proprio e nessun canale può essere riprodotto su quello di un altro",  // RoutingSameDevice
    L"Un dispositivo selezionato non è disponibile",  // RoutingDeviceMissing
    L"Nascondi",  // Dismiss
    L"Nessun dispositivo di riproduzione trovato",  // NoPlaybackDevices
    L"Salva",  // EqSave
    L"Importa",  // EqImport
    L"Cartella",  // EqFolder
    L"I miei preset",  // MyPresets
    L"Preset dell'equalizzatore",  // PresetFilter
    L"Salva il preset dell'equalizzatore",  // SavePresetTitle
    L"Importa un preset dell'equalizzatore",  // ImportPresetTitle
    L"Il mio preset",  // DefaultPresetName
    L"Screen saver",  // IdleScreen
    L"Animazione",  // IdleAnimation
    L"Stelle",  // IdleStars
    L"Orologio",  // IdleClock
    L"Gioco della vita",  // IdleLife
    L"Schermo spento",  // IdleBlank
    L"Immagine o GIF",  // IdleImage
    L"Avvia dopo",  // IdleDelay
    L"s",  // SecondsShort
    L"File",  // IdleFile
    L"Scegli",  // IdleChoose
    L"Scegli un'immagine o una GIF",  // IdleImageTitle
    L"Immagini",  // ImageFilter
    L"Appare sullo schermo delle cuffie quando non c'è audio in riproduzione, per evitare il burn-in dell'OLED. Un suono o la manopola accanto allo schermo fanno tornare la schermata abituale.",  // IdleHint
    L"Ora sullo schermo",  // IdleShowing
    L"Gestisci i dispositivi con la modalità",  // RoutingManage
    L"Attiva i dispositivi Gioco e Chat e li rende predefiniti in Windows finché la modalità è attiva, poi li disattiva quando si ferma o quando esci da OpenChatMix.",  // RoutingManageHint
    L"Scegli qui sotto due cavi audio virtuali qualsiasi; i più comuni vengono selezionati automaticamente.",  // RoutingNoCables
    L"Windows non ha cambiato i dispositivi",  // RoutingManageFailed
    L"Mixer",  // Mixer
    L"Gruppi",  // Groups
    L"Ancora nessuna app",  // GroupEmpty
    L"Queste app seguono il lato Gioco. Qui arrivano anche le app che non sono in nessun gruppo; quelle rimosse restano fuori da ChatMix finché non le aggiungi di nuovo.",  // GroupGameHint
    L"Queste app seguono il lato Chat del bilanciamento.",  // GroupChatHint
    L"Queste app ignorano ChatMix; il loro volume si regola con il cursore Media del mixer.",  // GroupMediaHint
    L"Riproduzione su",  // PlaysOn
    L"L'equalizzatore funziona in modalità dispositivi virtuali, dove Gioco e Chat passano da OpenChatMix, e sul microfono elaborato.",  // EqNeedsRouting
    L"Impostazioni audio",  // OpenAudioSettings
    L"Preset",  // Presets
    L"Banda",  // Band
    L"Picco",  // FilterPeak
    L"Shelf basso",  // FilterLowShelf
    L"Shelf alto",  // FilterHighShelf
    L"Passa-basso",  // FilterLowPass
    L"Passa-alto",  // FilterHighPass
    L"Notch",  // FilterNotch
    L"Frequenza",  // Frequency
    L"Guadagno",  // Level
    L"Preamp",  // Preamp
    L"Tipo",  // FilterType
    L"OpenChatMix",  // PresetsBuiltin
    L"Da SteelSeries GG",  // PresetsSonar
    L"Aspetto",  // Appearance
    L"Tema, colore, sfondo",  // AppearanceSummary
    L"Audio",  // AudioSection
    L"Gruppi, dispositivi virtuali, attenuazione",  // AudioSummary
    L"Notifiche",  // Notifications
    L"Popup, batteria, SteelSeries GG",  // NotificationsSummary
    L"Profili delle app",  // Profiles
    L"Bilanciamento ed equalizzatori applicati mentre un'app è in esecuzione",  // ProfilesSummary
    L"Tema",  // Theme
    L"Auto",  // ThemeAuto
    L"Chiaro",  // ThemeLight
    L"Scuro",  // ThemeDark
    L"Contrasto",  // Contrast
    L"Standard",  // ContrastStandard
    L"Medio",  // ContrastMedium
    L"Alto",  // ContrastHigh
    L"Colore",  // Color
    L"Colore principale di Windows",  // WindowsColor
    L"Colore personalizzato",  // CustomColor
    L"Tonalità",  // Hue
    L"Saturazione",  // Saturation
    L"Digita un codice HEX, ad es. #3B82F6",  // HexHint
    L"Colore Gioco",  // GameColor
    L"Colore Chat",  // ChatColor
    L"Abbinato al colore Gioco",  // ChatColorAuto
    L"I colori restano tenui e Chat mantiene sempre una tonalità diversa da Gioco, così i due lati si distinguono facilmente.",  // ColorsHint
    L"Sfondo",  // Background
    L"Acrilico",  // Acrylic
    L"Mica",  // Mica
    L"Tinta unita",  // Solid
    L"Riduci le animazioni",  // ReduceMotion
    L"Icona di notifica",  // TrayIcon
    L"Colore",  // TrayColor
    L"Monocromatica",  // TrayMono
    L"Gruppo Media",  // MediaGroupToggle
    L"Le app in Media ignorano ChatMix e hanno un volume proprio. In modalità dispositivi virtuali Media richiede un proprio dispositivo virtuale.",  // MediaGroupHint
    L"Invia le app al loro dispositivo",  // AutoRoute
    L"Le app di chat vengono riprodotte sul dispositivo Chat, tutte le altre sul dispositivo Gioco. Alcune cambiano solo dopo un riavvio.",  // AutoRouteHint
    L"Abbassa il gioco durante la chat",  // Ducking
    L"Finché c'è audio in chat, il lato Gioco è più basso.",  // DuckingHint
    L"Abbassa del",  // DuckingAmount
    L"Per la manopola delle cuffie",  // DialPopup
    L"Mostra il bilanciamento quando giri la manopola ChatMix sulle cuffie.",  // DialPopupHint
    L"Avviso di batteria scarica",  // BatteryAlert
    L"Avvisa al",  // BatteryThreshold
    L"Batteria scarica",  // BatteryLowTitle
    L"da ricaricare presto",  // BatteryLowText
    L"Silenzia chat",  // MuteChat
    L"Chat silenziata",  // ChatMuted
    L"Chat riattivata",  // ChatUnmuted
    L"Aggiungi gioco",  // AddGame
    L"Aggiungi un'app o un gioco: il suo bilanciamento e i suoi equalizzatori si applicano mentre è in esecuzione e vengono annullati alla chiusura.",  // NoProfiles
    L"Bilanciamento",  // ProfileBalance
    L"Equalizzatore Gioco",  // ProfileGameEq
    L"Equalizzatore cuffie",  // ProfileHeadsetEq
    L"Invariato",  // Unchanged
    L"Rimuovi profilo",  // RemoveProfile
    L"Equalizzatore",  // Equalizers
    L"Effetti",  // EqEffects
    L"Potenzia bassi",  // BassBoost
    L"Potenzia alti",  // TrebleBoost
    L"Chiarezza voce",  // VoiceClarity
    L"Volume intelligente",  // SmartVolume
    L"Uniforma i momenti forti e quelli deboli.",  // SmartVolumeHint
    L"Off",  // EffectOff
    L"Basso",  // SmartQuiet
    L"Bilanciato",  // SmartBalanced
    L"Alto",  // SmartLoud
    L"Aggiunge la scheda Equalizzatore: Gioco, Chat e Media si possono equalizzare in modalità dispositivi virtuali, il microfono sempre.",  // EqFeatureHint
    L"Gestisci preset…",  // ManagePresets
    L"Preset per i giochi",  // GamePresets
    L"Applicati come curva personalizzata. Una curva personalizzata non salvata viene prima conservata in \"I miei preset\".",  // GamePresetsHint
    L"Backup della curva personalizzata",  // CurveBackup
    L"Aggiornamenti",  // Updates
    L"Verifica aggiornamenti",  // CheckUpdates
    L"Una volta al giorno, dalle versioni del progetto su GitHub. Non viene inviato nient'altro.",  // CheckUpdatesHint
    L"Verifica ora",  // UpdateCheckNow
    L"Verifica…",  // UpdateChecking
    L"Aggiornato",  // UpdateCurrent
    L"Nuova versione",  // UpdateAvailable
    L"Installa",  // UpdateInstall
    L"Download…",  // UpdateDownloading
    L"Aggiornamento non riuscito",  // UpdateFailed
    L"Verifica non riuscita",  // UpdateCheckFailed
    L"Apri pagina",  // UpdateOpenPage
    L"Una nuova versione è pronta per l'installazione in Impostazioni.",  // UpdateBalloonText
    L"Versione",  // VersionLabel
    L"Icona quando è bilanciato",  // TrayBalancedIcon
    L"scorciatoie",  // HotkeysOnly
    L"Output successivo",  // NextOutput
    L"Dispositivo di output",  // OutputDevice
    L"Nessun altro output",  // NoOtherOutput
    L"Rotellina del mouse",  // WheelControl
    L"Tieni premuti i tasti e gira la rotellina: su per più chat, giù per più gioco. Fai clic con la rotellina per bilanciare. Viene usata solo questa combinazione esatta, quindi lo zoom con Ctrl o Ctrl + Alt e la rotellina continua a funzionare.",  // WheelControlHint
    L"Microfono",  // MicShort
    L"Soppressione del rumore, compressore, equalizzatore, plugin",  // MicSummary
    L"Elabora il microfono",  // MicProcessing
    L"Il microfono elaborato viene inviato a un cavo virtuale. Scegli l'altra estremità, ad esempio CABLE Output, come microfono in Discord, OBS o nel gioco.",  // MicProcessingHint
    L"Microfono",  // MicInput
    L"Cavo virtuale",  // MicOutput
    L"Predefinito di Windows",  // MicDefaultInput
    L"Automatico (CABLE Input)",  // MicAutomaticCable
    L"Nessun cavo virtuale per il microfono. Installa VB-Audio Virtual Cable o scegli un cavo.",  // MicNoCable
    L"Mantieni i livelli",  // MicKeepLevels
    L"Windows e le app di chiamata abbassano da soli il livello del microfono. Questa opzione mantiene entrambe le estremità del cavo al 100% e il microfono al 100%, o al livello impostato con le sue scorciatoie di volume.",  // MicKeepLevelsHint
    L"Soppressione del rumore",  // NoiseSuppressionLabel
    L"Standard",  // NoiseStandard
    L"Forte",  // NoiseStrong
    L"Standard elimina il rumore di ventole, tastiera e ambiente; Forte silenzia anche il microfono quando non parli.",  // NoiseHint
    L"Compressore",  // CompressorLabel
    L"Leggero",  // CompressorLight
    L"Medio",  // CompressorMedium
    L"Forte",  // CompressorStrong
    L"Alza la voce quando è bassa e la abbassa quando è alta.",  // CompressorHint
    L"Equalizzatore",  // MicEqualizer
    L"Plugin",  // Plugins
    L"Gli effetti VST 2 e VST 3 agiscono dopo i passaggi integrati, dall'alto in basso; fai clic su un plugin per aprirne la finestra. Per la soppressione del rumore con IA, aggiungi DeepFilterNet-OpenChatMix.dll dalle versioni di OpenChatMix su GitHub oppure, con una scheda NVIDIA RTX, NVAudioEffects.dll dal pacchetto ridistribuibile Audio Effects di NVIDIA.",  // PluginsHint
    L"Aggiungi plugin",  // AddPlugin
    L"Scegli un plugin",  // PluginTitle
    L"Plugin",  // PluginFilter
    L"impossibile caricarlo",  // PluginNotLoaded
    L"Dispositivi di output",  // OutputDevices
    L"Output e microfoni: priorità, cambio",  // DevicesSummary
    L"Cambia quando un dispositivo si scollega",  // SwitchOnLoss
    L"L'audio passa al dispositivo più in alto nell'elenco qui sotto che è ancora collegato.",  // SwitchOnLossHint
    L"Torna a un dispositivo che si ricollega",  // ReturnToPreferred
    L"Quando il primo dispositivo dell'elenco si ricollega, l'audio torna su di esso.",  // ReturnToPreferredHint
    L"Priorità",  // Priority
    L"I dispositivi scollegati e disattivati non sono mostrati qui. Per gestirne uno, attivalo prima nelle impostazioni audio di Windows (Sistema → Audio → Tutti i dispositivi audio). I cavi virtuali sono esclusi. Fai clic su un dispositivo per usarlo subito; la scorciatoia Output successivo segue questo ordine.",  // PriorityHint
    L"aggiunge",  // AddsLatency
    L"Lingua, avvio con Windows, backup, log, uscita",  // GeneralSummary
    L"Ordine di elaborazione",  // ProcessingOrder
    L"Trascina i passaggi per cambiare l'ordine in cui il microfono li attraversa.",  // ProcessingOrderHint
    L"Ascolta il microfono",  // MicMonitor
    L"Riproduce il microfono elaborato nelle tue cuffie, per provare impostazioni e plugin. Gli altri continuano a sentirlo solo tramite il cavo.",  // MicMonitorHint
    L"Sono mostrati solo i dispositivi collegati; i cavi virtuali sono nascosti. Per usare un dispositivo disattivato, attivalo nelle impostazioni audio di Windows.",  // HiddenDevicesHint
    L"Sono mostrati solo i dispositivi collegati. Per usare un dispositivo disattivato, attivalo nelle impostazioni audio di Windows.",  // DisabledDevicesHint
    L"Colori",  // TrayIconColors
    L"I cambiamenti sono immediati, senza movimento; lo scorrimento mantiene una breve transizione.",  // ReduceMotionHint
    L"Livello",  // MicLevel
    L"Una voce con picchi intorno a −12 dB va bene; tieni i picchi sotto 0 dB, altrimenti distorce.",  // MicLevelHint
    L"copia",  // CopySuffix
    L"Non passare mai a",  // NeverSwitchTo
    L"Il cambio dopo uno scollegamento e la scorciatoia Output successivo saltano questi dispositivi. Puoi comunque usarne uno facendo clic su di esso.",  // NeverSwitchToHint
    L"Tutti i dispositivi collegati sono in \"Non passare mai a\".",  // AllOutputsExcluded
    L"Con il bilanciamento al centro l'icona mostra la carica delle cuffie, con un fulmine durante la ricarica. Se le cuffie non comunicano la batteria, restano le barre.",  // TrayBatteryHint
    L"Ti presentiamo OpenChatMix",  // TourWelcomeTitle
    L"Bilancia gioco e chat con un solo controllo, su qualsiasi cuffia o altoparlante.",  // TourWelcomeText
    L"Ctrl + Alt + ← / → sposta il bilanciamento, Ctrl + Alt + ↓ lo riporta al centro. Puoi cambiarle in Impostazioni → Scorciatoie.",  // TourHotkeys
    L"Con cuffie SteelSeries dotate di manopola ChatMix, funziona anche la manopola.",  // TourDial
    L"Fai clic sull'icona nell'area di notifica per aprire questo pannello; l'icona mostra il bilanciamento.",  // TourTray
    L"App in gruppi",  // TourGroupsTitle
    L"ChatMix abbassa un solo lato: Gioco o Chat.",  // TourGroupsText
    L"Le app seguono Gioco, a meno che tu non le metta in un altro gruppo.",  // TourGroupsGame
    L"Discord e la chat party di Xbox partono in Chat.",  // TourGroupsChat
    L"Apri un gruppo nella pagina Mixer per aggiungere un'app; l'icona del cestino la rimuove.",  // TourGroupsAdd
    L"Extra quando ti servono",  // TourExtrasTitle
    L"OpenChatMix resta leggero: gli extra sono disattivati finché non li attivi, e solo allora usano memoria.",  // TourExtrasText
    L"Il gruppo Media e l'equalizzatore sono disattivati. Attivali in Impostazioni → Audio.",  // TourExtrasEq
    L"La modalità dispositivi virtuali dà a Gioco e Chat dispositivi propri, per streaming e registrazioni.",  // TourExtrasRouting
    L"La catena del microfono aggiunge soppressione del rumore, un equalizzatore e plugin VST.",  // TourExtrasMic
    L"Personalizzalo",  // TourYoursTitle
    L"Alcuni posti da scoprire.",  // TourYoursText
    L"Impostazioni → Aspetto: tema, colori e cosa mostra l'icona di notifica con il bilanciamento al centro, ad esempio la batteria.",  // TourYoursLook
    L"Le cuffie SteelSeries hanno una scheda Cuffie con le proprie impostazioni, dall'equalizzatore al microfono.",  // TourYoursHeadset
    L"OpenChatMix si avvia con Windows. Puoi cambiarlo, o rivedere questa presentazione, in Impostazioni → Generale.",  // TourYoursStart
    L"Salta",  // TourSkip
    L"Indietro",  // TourBack
    L"Avanti",  // TourNext
    L"Inizia",  // TourDone
    L"Mostra la presentazione",  // TourShow
    L"Una breve panoramica di cosa sa fare OpenChatMix",  // TourShowHint
    L"Indietro",  // TipBack
    L"Tieni aperto il pannello",  // TipPin
    L"Lascia che il pannello si nasconda",  // TipUnpin
    L"Banda precedente",  // TipPreviousBand
    L"Banda successiva",  // TipNextBand
    L"Rimuovi il plugin",  // TipRemovePlugin
    L"Rimuovi dal gruppo; l'app torna a seguire Gioco",  // TipRemoveFromGroup
    L"Non passare mai automaticamente a questo dispositivo",  // TipNeverSwitch
    L"Torna a passare a questo dispositivo",  // TipSwitchAgain
    L"Rinomina",  // TipRename
    L"Crea una copia",  // TipCopy
    L"Elimina (nel Cestino)",  // TipDelete
    L"Barre",  // TipMarkBars
    L"Quadrato",  // TipMarkSquare
    L"Anello",  // TipMarkRing
    L"Segno di uguale",  // TipMarkEquals
    L"Batteria delle cuffie",  // TipMarkBattery
    L"Come l'output",  // SameAsOutput
    L"Nessuno · Media insieme a Gioco",  // RoutingMediaNone
    L"Dispositivo virtuale",  // RoutingDevice
    L"Riproduzione su",  // RoutingPlaysOn
    L"Dispositivo Media",  // RoutingMediaDevice
    L"Le app che non sono in Chat, Media o Aux vengono riprodotte su questo dispositivo. Finché la modalità è attiva è l'output predefinito, quindi il cursore della barra delle applicazioni e i tasti del volume regolano questo dispositivo e i canali riprodotti insieme a esso.",  // RoutingGameHint
    L"Le app del gruppo Chat vengono riprodotte su questo dispositivo. Finché la modalità è attiva è il dispositivo di comunicazione predefinito, quindi qui arrivano anche le chiamate. ChatMix lo bilancia con Gioco.",  // RoutingChatHint
    L"Media ha un cavo virtuale proprio, ad esempio un terzo cavo VB-Audio o Virtual Audio Cable; sta a te decidere se sceglierne uno. ChatMix non lo modifica mai: lo regola solo il suo volume in Windows. Non scegliere il cavo a cui è inviato il microfono. Senza un cavo, Media viene riprodotto insieme a Gioco.",  // RoutingMediaHint
    L"Uscita di linea",  // LineOut
    L"Modalità uscita di linea",  // LineOutMode
    L"Altoparlanti",  // OptSpeakers
    L"Streaming",  // OptStreaming
    L"Stream: audio principale",  // StreamMain
    L"Stream: ingresso aux",  // StreamAux
    L"Stream: microfono",  // StreamMic
    L"Screen saver on/off",  // StartScreensaver
    L"Nessuno screen saver",  // ScreensaverOffTitle
    L"Scegline uno nella scheda Cuffie",  // ScreensaverOffText
    L"Silenzia gioco",  // MuteGame
    L"Gioco silenziato",  // GameMuted
    L"Gioco riattivato",  // GameUnmuted
    L"Sono elencati solo i cavi audio virtuali: un canale viene riprodotto da un cavo, mai da cuffie o altoparlanti. Per usare un cavo disattivato, attivalo nelle impostazioni audio di Windows.",  // ChannelDevicesHint
    L"Equalizzatore Chat",  // ProfileChatEq
    L"Equalizzatore Media",  // ProfileMediaEq
    L"Prova sulle cuffie",  // IdleTest
    L"Lo mostra per qualche secondo",  // IdleTestHint
    L"Prova",  // IdleTestButton
    L"Silenzia media",  // MuteMedia
    L"Media silenziati",  // MediaMuted
    L"Media riattivati",  // MediaUnmuted
    L"Lascia il posto quando queste app di SteelSeries GG mostrano qualcosa sullo schermo: ",  // IdleGgApps
    L"Icona Bluetooth",  // IdleBluetoothIcon
    L"Appare sullo screen saver quando il Bluetooth della stazione base è attivo: fissa con un dispositivo connesso, lampeggia lentamente mentre ne attende uno e velocemente durante l'associazione.",  // IdleBluetoothIconHint
    L"In alto a sinistra",  // CornerTopLeft
    L"In alto a destra",  // CornerTopRight
    L"In basso a sinistra",  // CornerBottomLeft
    L"In basso a destra",  // CornerBottomRight
    L"Add-on di terze parti",  // AddOns
    L"Programmi GameSense sullo schermo delle cuffie senza GG",  // AddOnsSummary
    L"I programmi creati per SteelSeries GameSense possono mostrare messaggi e altro sullo schermo delle cuffie tramite OpenChatMix mentre SteelSeries GG è chiuso. OpenChatMix non include programmi di questo tipo: aggiungi uno che hai già scegliendone il file, e OpenChatMix lo avvia e mostra ciò che invia.",  // AddOnsHint
    L"SteelSeries GG è in esecuzione, quindi mostra lui stesso questi programmi. Gli add-on si avviano quando chiudi GG dalla sua icona di notifica.",  // AddOnsGgHint
    L"Gli add-on richiedono cuffie con uno schermo, come le Arctis Nova Pro.",  // AddOnsNoDisplayHint
    L"File non trovato",  // AddOnMissing
    L"In esecuzione",  // AddOnRunning
    L"Attende la chiusura di GG",  // AddOnsWaitGg
    L"Richiede cuffie con schermo",  // AddOnsNoDisplay
    L"Non in esecuzione",  // AddOnNotRunning
    L"Avvia con OpenChatMix",  // AddOnEnabled
    L"È in esecuzione mentre SteelSeries GG è chiuso e si ferma quando GG si avvia.",  // AddOnEnabledHint
    L"Mostra le schermate che il programma descrive per i dispositivi SteelSeries.",  // AddOnGenericHint
    L"Rimuovi add-on",  // AddOnRemove
    L"Scegli un programma GameSense",  // AddOnBrowseTitle
    L"Microfono muto",  // CardMuted
    L"Sei nel canale",  // CardSelfJoined
    L"Hai lasciato",  // CardSelfLeft
    L"Entra nel canale",  // CardJoins
    L"Esce dal canale",  // CardLeaves
    L"Eventi",  // AddOnEvents
    L"Cosa mostra ogni evento di Discord sullo schermo delle cuffie, come in SteelSeries GG.",  // AddOnEventsHint
    L"Messaggio",  // EventMessage
    L"Qualcuno parla",  // EventVoiceActivity
    L"Tu parli",  // EventYourVoice
    L"Il tuo microfono è muto",  // EventMuted
    L"Qualcuno entra nel tuo canale",  // EventUserJoined
    L"Qualcuno esce dal tuo canale",  // EventUserLeft
    L"Entri in un canale",  // EventYouJoined
    L"Esci dal canale",  // EventYouLeft
    L"Mostra sullo schermo",  // AddOnShowEvent
    L"Ripetizione",  // AddOnRepeat
    L"Una volta",  // RepeatOnce
    L"Più volte",  // RepeatTimes
    L"Finché dura",  // RepeatWhileOn
    L"Le schermate qui sotto si alternano, poi torna quella abituale.",  // RepeatHint
    L"Le schermate qui sotto si alternano per tutta la durata dell'evento.",  // RepeatWhileOnHint
    L"Numero di volte",  // AddOnTimes
    L"Schermate",  // AddOnDisplays
    L"Mostrate una dopo l'altra, ciascuna per la sua durata. Trascinane una per spostarla.",  // AddOnDisplaysHint
    L"Schermata",  // AddOnDisplay
    L"Aggiungi una schermata",  // AddOnAddDisplay
    L"Mostra sulle cuffie",  // AddOnPreview
    L"Funziona mentre gli add-on sono in esecuzione, con nomi e testo di esempio.",  // AddOnPreviewHint
    L"Ripristina predefiniti",  // AddOnReset
    L"Contenuto",  // AddOnDisplayKind
    L"Testo",  // AddOnKindText
    L"Immagine",  // AddOnKindImage
    L"Durata",  // AddOnLength
    L"Icona",  // AddOnIcon
    L"Testi",  // AddOnWords
    L"L'intestazione è in grassetto accanto all'icona, il testo sotto. Aggiungi un campo e l'evento lo compila.",  // AddOnFieldsHint
    L"Intestazione",  // AddOnHeading
    L"Testo",  // AddOnText
    L"Titolo",  // FieldTitle
    L"Messaggio",  // FieldMessage
    L"Utente",  // FieldUser
    L"Canale",  // FieldChannel
    L"File immagine",  // AddOnImageFile
    L"Un'immagine o una GIF, in bianco e nero a tutto schermo.",  // AddOnImageHint
    L"Rimuovi schermata",  // AddOnRemoveDisplay
    L"Alex (#generale)",  // PreviewTitle
    L"Ecco come appare un messaggio sullo schermo.",  // PreviewMessage
    L"Alex",  // PreviewUser
    L"Generale",  // PreviewChannel
    L"Visualizzatore",  // Visualizer
    L"Mostra durante la riproduzione",  // VisualizerShow
    L"Barre che seguono l'audio riempiono tutto lo schermo delle cuffie, come un equalizzatore. Girando la manopola torna per un attimo la schermata abituale; le schermate degli add-on, come i messaggi di Discord, appaiono in primo piano.",  // VisualizerHint
    L"Mostra per",  // VisualizerFor
    L"Musica e video",  // VisualizerMedia
    L"Qualsiasi suono",  // VisualizerSound
    L"Quando un'app comunica a Windows che è in riproduzione, come mostrano i controlli multimediali di Windows: lettori, YouTube nel browser e simili. Le barre seguono solo quell'app, senza Discord o il gioco.",  // VisualizerMediaHint
    L"Ogni volta che le cuffie riproducono audio, anche giochi e chiamate.",  // VisualizerSoundHint
    L"2,4 GHz",  // Link24Ghz
    L"3,5 mm",  // LinkJack
    L"Colore della batteria",  // BatteryColor
    L"Tema",  // BatteryByTheme
    L"Carica",  // BatteryByCharge
    L"La batteria prende il colore principale del tema.",  // BatteryThemeHint
    L"Dal verde quando è piena al rosso quando è vuota.",  // BatteryChargeHint
    L"Backup",  // SettingsBackup
    L"Esporta",  // SettingsExport
    L"Importa",  // SettingsImport
    L"Impostazioni, preset e plugin in un unico file ZIP. L'importazione riavvia OpenChatMix e conserva le impostazioni attuali in Backups.",  // SettingsTransferHint
    L"Esporta impostazioni",  // SettingsExportTitle
    L"Importa impostazioni",  // SettingsImportTitle
    L"Impostazioni di OpenChatMix",  // SettingsFilter
    L"Salvato:",  // SettingsExported
    L"Impossibile salvare il file.",  // SettingsExportFailed
    L"Questo file non contiene impostazioni di OpenChatMix.",  // SettingsImportFailed
    L"Microfono successivo",  // NextMicrophone
    L"Nessun altro microfono",  // NoOtherMicrophone
    L"Microfono non elaborato",  // MicProcessingOff
    L"Sperimentale su queste cuffie: se il suono non cambia, segnalalo su GitHub.",  // EqExperimental
    L"Riduzione max del rumore",  // DeepFilterReduction
    L"Valori più bassi lasciano un po' di ambiente, con un suono più naturale; Illimitata elimina tutto il rumore possibile. DeepFilterNet aggiunge circa 30 ms.",  // DeepFilterReductionHint
    L"Illimitata",  // DeepFilterUnlimited
    L"Post-filtro",  // DeepFilterPostFilter
    L"Elimina un po' di più del rumore rimasto tra le parole; la voce può risultare leggermente più sottile.",  // DeepFilterPostFilterHint
    L"Predefinito di Windows",  // WindowsDefaultOutput
    L"Ogni gruppo può essere riprodotto su un dispositivo proprio senza cavi virtuali, ad esempio Gioco e Chat sulle cuffie e Media sugli altoparlanti. Windows vi invia le app del gruppo e ChatMix continua a bilanciare Gioco e Chat.",  // GroupOutputsHint
    L"Gli effetti VST 2 e VST 3 agiscono su questo canale prima del suo volume, dall'alto in basso; fai clic su un plugin per aprirne la finestra.",  // ChannelPluginsHint
    L"Per eliminare il rumore dalle voci degli altri, aggiungi DeepFilterNet-OpenChatMix.dll dalle versioni di OpenChatMix su GitHub.",  // ChatPluginsHint
    L"Latenza dei plugin",  // PluginsLatency
    L"Valori più bassi lasciano un po' di ambiente, con un suono più naturale; Illimitata elimina tutto il rumore possibile. Su un canale DeepFilterNet filtra il mix di entrambi i lati e aggiunge circa 40 ms.",  // DeepFilterChannelHint
    L"Sidetone, microfono ad asta",  // SidetoneBoomMic
    L"Sidetone, microfono integrato",  // SidetoneOnEarMic
    L"Controllo del rumore",  // NoiseControl
    L"Livello cancellazione rumore",  // NoiseCancellingLevel
    L"Livello trasparenza",  // TransparencyLevel
    L"Schermata iniziale",  // HomeScreen
    L"Trasparenza",  // OptTransparency
    L"ANC",  // OptNoiseCancelling
    L"Dettagliata",  // OptDetailed
    L"Semplice",  // OptSimple
    L"Le impostazioni di queste cuffie sono sperimentali: seguono una descrizione del loro protocollo e non sono ancora confermate su questo modello. Se una non viene applicata, segnalalo su GitHub.",  // HeadsetExperimental
    L"Modalità",  // NoiseMode
    L"Diagnostica",  // LogSection
    L"Registra un log",  // LogEnabled
    L"OpenChatMix.log registra ciò che comunicano le cuffie e gli eventuali errori, per le segnalazioni di bug su GitHub. Può contenere nomi di dispositivi e app; disattivalo quando hai finito.",  // LogHint
    L"Apri la cartella del log",  // LogFolder
    L"Per la manopola in modalità volume",  // VolumePopup
    L"Mostra il volume delle cuffie quando giri la manopola del GameDAC o della stazione base.",  // VolumePopupHint
    L"Volume delle cuffie",  // HeadsetVolume
    L"riserva",  // SpareBattery
    L"Effetto",  // NvidiaAfxEffect
    L"Rumore",  // NvidiaAfxNoise
    L"Eco ambientale",  // NvidiaAfxEcho
    L"Entrambi",  // NvidiaAfxBoth
    L"Intensità",  // NvidiaAfxIntensity
    L"Valori più bassi lasciano più suono originale.",  // NvidiaAfxIntensityHint
    L"Caricamento del modello sulla scheda grafica…",  // NvidiaAfxLoading
    L"In esecuzione sulla scheda grafica NVIDIA.",  // NvidiaAfxReady
    L"Il modello non è stato caricato, quindi l'audio passa invariato. Installa il pacchetto ridistribuibile Audio Effects di NVIDIA per questa scheda grafica; se il log è attivo, ne indica il motivo.",  // NvidiaAfxFailed
    L"Mostra i popup",  // ShowPopups
    L"Il bilanciamento, il volume e brevi avvisi in un angolo dello schermo.",  // ShowPopupsHint
    L"Angolo dello schermo",  // PopupCorner
    L"Per la manopola in modalità ChatMix",  // KnobPopup
    L"Mostra il bilanciamento quando giri la manopola del GameDAC o della stazione base.",  // KnobPopupHint
    L"Appare anche quando i popup sono disattivati.",  // BatteryAlertHint
    L"Per questo gioco",  // PresetsForGame
    L"Digita per cercare…",  // MenuSearchHint
    L"Nessun risultato",  // MenuNoMatches
    L"Salvataggio tra",  // EqSavingIn
    L"Fatto",  // EqSaved
    L"Cancellazione del rumore attiva",  // NoiseCancellingOn
    L"Trasparenza attiva",  // TransparencyOn
    L"Controllo del rumore disattivato",  // NoiseControlOff
    L"Per il controllo del rumore",  // NoisePopup
    L"Mostra la modalità quando la cambi con il pulsante delle cuffie.",  // NoisePopupHint
    L"Controllo del rumore sullo schermo della stazione base",  // NoiseScreen
    L"Vi mostra per un attimo la nuova modalità quando la cambi con il pulsante delle cuffie, mentre SteelSeries GG è chiuso.",  // NoiseScreenHint
    L"Per l'audio via Bluetooth, ad esempio da un telefono.",  // BluetoothEqHint
    L"La tua voce nel microfono delle cuffie, regolata nelle cuffie stesse: nessun cavo virtuale e nessuna latenza in più.",  // MicEqHint
    L"Escludi da ChatMix: l'app mantiene il proprio volume",  // TipLeaveOutOfChatMix
    L"fuori da ChatMix",  // OutOfChatMix
    L"Aux",  // Aux
    L"Queste app ignorano ChatMix; il loro volume si regola con il cursore Aux del mixer.",  // GroupAuxHint
    L"Gruppo Aux",  // AuxGroupToggle
    L"Un secondo gruppo come Media, simile ad Aux in SteelSeries Sonar: le sue app ignorano ChatMix e hanno un volume proprio. In modalità dispositivi virtuali Aux richiede un proprio dispositivo virtuale.",  // AuxGroupHint
    L"Nessuno · Aux insieme a Gioco",  // RoutingAuxNone
    L"Dispositivo Aux",  // RoutingAuxDevice
    L"Aux ha un cavo virtuale proprio, diverso da quello di Media; sta a te decidere se sceglierne uno. ChatMix non lo modifica mai: lo regola solo il suo volume in Windows. Non scegliere il cavo a cui è inviato il microfono. Senza un cavo, Aux viene riprodotto insieme a Gioco.",  // RoutingAuxHint
    L"Equalizzatore Aux",  // ProfileAuxEq
    L"Silenzia Aux",  // MuteAux
    L"Aux silenziato",  // AuxMuted
    L"Aux riattivato",  // AuxUnmuted
    L"Tieni le impostazioni accanto all'app",  // PortableMode
    L"Modalità portatile: impostazioni, preset e stato dei plugin si trovano nella cartella di OpenChatMix.exe invece che in %APPDATA%, quindi si spostano con l'app. Il cambio li trasferisce e riavvia OpenChatMix.",  // PortableModeHint
    L"Impossibile spostare le impostazioni. La cartella dell'app potrebbe essere di sola lettura, come Program Files; sposta OpenChatMix.exe in una cartella in cui puoi scrivere.",  // PortableFailed
    L"Dispositivo delle cuffie",  // RoutingOwnDevice
    L"Queste cuffie hanno già dispositivi Gioco e Chat propri, quindi qui un dispositivo virtuale è facoltativo. Senza, il canale viene riprodotto direttamente sulle cuffie, senza equalizzatore né plugin.",  // RoutingOwnDeviceHint
    L"L'equalizzatore funziona sui canali che hanno un dispositivo virtuale e sul microfono elaborato.",  // EqNeedsDevice
    L"Illuminazione",  // Lighting
    L"Luci dei padiglioni",  // EarcupLights
    L"Padiglione sinistro",  // LeftEarcup
    L"Padiglione destro",  // RightEarcup
    L"Microfono attivo",  // MicUnmutedLed
    L"Microfono muto",  // MicMutedLed
    L"Salvato per",  // SoundDeviceLabel
    L"Ogni cuffia e ogni coppia di altoparlanti mantiene i propri equalizzatori e plugin; un dispositivo usato per la prima volta parte senza.",  // OutputSoundHint
    L"Ogni microfono mantiene la propria elaborazione: soppressione del rumore, equalizzatore, compressore e plugin.",  // MicSoundHint
    L"Dispositivi",  // DevicesTitle
    L"Microfoni",  // MicrophonesTab
    L"Cambia quando un microfono si scollega",  // MicSwitchOnLoss
    L"Subentra il microfono più in alto nell'elenco qui sotto che è ancora collegato.",  // MicSwitchOnLossHint
    L"Torna a un microfono che si ricollega",  // MicReturnToPreferred
    L"Quando il primo microfono dell'elenco si ricollega, torna in uso.",  // MicReturnToPreferredHint
    L"I microfoni scollegati e disattivati non sono mostrati qui; i cavi virtuali sono esclusi. Il microfono a cui passi diventa quello predefinito di Windows, a meno che il predefinito non sia un cavo virtuale, e l'ingresso dell'elaborazione del microfono quando lì ne è stato scelto uno. Fai clic su un microfono per usarlo subito; la scorciatoia Microfono successivo segue questo ordine.",  // MicPriorityHint
    L"Il cambio dopo uno scollegamento e la scorciatoia Microfono successivo saltano questi microfoni. Puoi comunque usarne uno facendo clic su di esso.",  // MicNeverSwitchToHint
    L"Tutti i microfoni collegati sono in \"Non passare mai a\".",  // AllMicsExcluded
    L"Nessun microfono trovato",  // NoMicrophones
    L"Consenti la sospensione del computer",  // AllowSleep
    L"Windows non va in sospensione finché un flusso audio è aperto, e la modalità dispositivi virtuali e l'elaborazione del microfono tengono aperti i loro. Con questa opzione li chiudono quando da un minuto nessuna app riproduce audio sui dispositivi virtuali o registra il cavo, e li riaprono appena una lo fa; in quel caso l'inizio di un suono può risultare tagliato.",  // AllowSleepHint
    L"In pausa: nessuna app riproduce audio sui dispositivi virtuali",  // RoutingPaused
    L"In pausa: nessuna app registra il cavo",  // MicPaused
    L"Dispositivo",  // ProfileDevice
    L"Tutti i dispositivi",  // AllDevices
    L"Per ogni cuffia e coppia di altoparlanti che non ha impostazioni proprie in questo profilo.",  // ProfileAllDevicesHint
    L"Usa le impostazioni per tutti i dispositivi finché non modifichi qualcosa qui sotto.",  // ProfileInheritsHint
    L"Si applicano mentre usi questo dispositivo: se passi a un altro durante il gioco, valgono i suoi preset.",  // ProfileOwnHint
    L"Usa le impostazioni per tutti i dispositivi",  // ProfileUseAllDevices
    L"LED microfono muto",  // MuteLightStyle
    L"Fisso",  // OptSteady
    L"Respiro",  // OptBreathing
    L"Sperimentale: segue la descrizione di SteelSeries e non è ancora stato provato su cuffie. Inizia con un volume basso. L'equalizzatore agisce solo mentre OpenChatMix è in esecuzione; l'app lo reimposta ogni volta che le cuffie si collegano o si accendono.",  // EqChipHint
    L"Rilevamento in-ear",  // InEarDetection
    L"Audio surround",  // SurroundSound
    L"custodia",  // CaseBattery
    L"Preset equalizzatore",  // EqualizerPreset
    L"Come l'output predefinito di Windows",  // SameAsWindowsDefault
    L"Segue sempre l'output. Disattiva questa opzione per dare al canale dispositivi propri, nell'ordine che preferisci.",  // ChannelFollowHint
    L"Riproduce sul dispositivo predefinito di Windows. Disattiva questa opzione per dare al gruppo dispositivi propri, nell'ordine che preferisci.",  // GroupFollowHint
    L"Riproduce sul primo dispositivo dell'elenco che è collegato e acceso, e passa al successivo quando quel dispositivo si scollega o le sue cuffie si spengono. Fai clic su un dispositivo per metterlo al primo posto, oppure trascinalo altrove. I dispositivi non collegati non sono mostrati.",  // ChannelPriorityHint
    L"Tutti i dispositivi collegati sono in \"Non riprodurre mai su\".",  // AllChannelDevicesExcluded
    L"Non riprodurre mai su",  // NeverPlaysOn
    L"Questi dispositivi vengono saltati. Se nell'elenco non ne resta nessun altro, il canale viene riprodotto sull'output.",  // ChannelExcludedHint
    L"Questi dispositivi vengono saltati. Se nell'elenco non ne resta nessun altro, il gruppo viene riprodotto sul dispositivo predefinito di Windows.",  // GroupExcludedHint
    L"Non riprodurre mai qui",  // TipNeverPlayHere
    L"Riproduci di nuovo qui",  // TipPlayHereAgain
    L"Fai lampeggiare la luce del dongle quando le cuffie sono spente",  // DongleLightBlink
    L"Mentre è in esecuzione un add-on con una schermata propria, questa appare al posto dell'animazione.",  // IdleAddOnHint
    L"Caricamento…",  // AddOnLoading
    L"Ricerca…",  // AddOnSearching
    L"L'add-on non ha risposto.",  // AddOnNoAnswer
    L"Mantieni attivo durante la riproduzione",  // IdleWhileSound
    L"L'audio non blocca lo screen saver. Il visualizzatore, se è attivo, ha comunque la precedenza durante la riproduzione.",  // IdleWhileSoundHint
    L"Appare sullo schermo delle cuffie anche durante la riproduzione, per evitare il burn-in dell'OLED. La manopola accanto allo schermo o una modifica in OpenChatMix fanno tornare la schermata abituale finché l'attesa non trascorre di nuovo.",  // IdleHintWhileSound
    L"Pulsante, pressione singola",  // NoiseButton
    L"ANC on/off",  // NoiseButtonHeadset
    L"Trasparenza on/off",  // NoiseButtonTransparency
    L"Niente",  // NoiseButtonNothing
    L"Sperimentale, e solo mentre OpenChatMix è in esecuzione: quando una pressione attiva l'ANC, l'app cambia modalità subito dopo, quindi l'ANC si attiva comunque per un attimo. Una pressione con l'ANC attivo continua a disattivarlo, perché le cuffie lo segnalano proprio come il menu della stazione base. La doppia pressione e il menu funzionano come prima.",  // NoiseButtonHint
    L"Alza gioco",  // GameLouder
    L"Abbassa gioco",  // GameQuieter
    L"Alza chat",  // ChatLouder
    L"Abbassa chat",  // ChatQuieter
    L"Alza media",  // MediaLouder
    L"Abbassa media",  // MediaQuieter
    L"Alza Aux",  // AuxLouder
    L"Abbassa Aux",  // AuxQuieter
    L"Volume",  // VolumeHotkeys
    L"Ogni pressione cambia il volume del 5%. Media e Aux compaiono quando il loro gruppo è attivo.",  // VolumeHotkeysHint
    L"Alza microfono",  // MicLouder
    L"Abbassa microfono",  // MicQuieter
    L"Icona del pannello",  // PanelIcon
    L"Come l'icona di notifica",  // PanelIconLikeTray
    L"Con il bilanciamento al centro, l'icona in cima al pannello prende il simbolo dell'icona di notifica. Disattiva questa opzione per sceglierne un altro.",  // PanelIconLikeTrayHint
    L"Android",  // BatteryAndroid
    L"Come in Android: verde durante la ricarica, rossa al 20% o meno.",  // PanelBatteryAndroidHint
    L"Nel colore della batteria scelto sopra, con il verde più tenue del tema durante la ricarica e in rosso al 20% o meno.",  // PanelBatteryThemeHint
    L"Su queste cuffie il bilanciamento si regola con la manopola ChatMix. Le app di chat vengono riprodotte sul loro dispositivo Chat, le altre su Gioco. Per bilanciare invece in OpenChatMix, attiva l'opzione in Impostazioni → Audio.",  // BalanceOnHeadset
    L"Apri in una finestra",  // TipOpenWindow
    L"Torna al pannello",  // TipDockPanel
    L"Riduci a icona",  // TipMinimize
    L"Ingrandisci",  // TipMaximize
    L"Ripristina",  // TipRestore
    L"Chiudi",  // TipClose
    L"Apri il pannello",  // TrayOpenPanel
    L"Apri dall'icona di notifica",  // OpenFromTray
    L"Ultimo usato",  // OpenLast
    L"Pannello",  // OpenPanel
    L"Finestra",  // OpenWindow
    L"Ciò che si apre con un clic sull'icona di notifica. L'altra vista è nel menu dell'icona e in un pulsante in alto.",  // OpenFromTrayHint
    L"Bilancia in OpenChatMix",  // BalanceInApp
    L"OpenChatMix non può leggere la manopola ChatMix di queste cuffie. Con questa opzione, il suo cursore e le scorciatoie bilanciano Gioco e Chat come sulle altre cuffie; lascia la manopola al centro.",  // BalanceInAppHint
    L"Sostieni su Ko-fi",  // SupportKofi
    L"Bande",  // EqBands
    L"Di base",  // SectionBasics
    L"Aiuto",  // SectionHelp
    L"Stile",  // SectionStyle
    L"Azioni",  // SectionActions
    L"Popup",  // SectionPopups
    L"Ascolto",  // SectionListening
    L"Elaborazione",  // SectionProcessing
    L"Add-on",  // AddOnSection
    L"Scegli cosa mostrare qui",  // MixerCardsTip
    L"Non è stato scelto nulla per questa colonna.",  // MixerCardsEmpty
    L"Mostra nell'area di notifica",  // TrayIconShown
    L"Senza l'icona OpenChatMix continua a funzionare, scorciatoie e popup compresi: avvialo di nuovo per aprirlo.",  // TrayIconShownHint
    L"Azioni rapide",  // QuickActions
    L"Schede",  // MixerCardsSection
    L"On",  // OptOn
    L"Azioni rapide nel mixer",  // MixerColumn
    L"In una finestra larga: opzioni delle impostazioni, il microfono e i dispositivi accanto a ChatMix e ai gruppi.",  // MixerColumnHint
    L"Timeout dello schermo",  // ScreenTimeout
    L"Dopo il timeout",  // ScreenTimeoutMode
    L"Attenua",  // OptDim
    L"Audio dell'app",  // SectionAppSound
    L"Aggiungi l'audio di un'app",  // MicAppSound
    L"Gli altri sentono l'app insieme alla tua voce; gli effetti del microfono non la modificano. Disattiva la soppressione del rumore in Discord, altrimenti scambia la musica per rumore.",  // MicAppSoundHint
    L"App",  // MicAppSource
    L"Volume per gli altri",  // MicAppLevel
    L"Più basso mentre parlo",  // MicAppDuck
    L"Audio dell'app nel microfono",  // MicAppToggle
    L"Qui Windows non può registrare una singola app: serve Windows 10 versione 2004 o successiva.",  // MicAppUnavailable
    L"Appare sullo schermo delle cuffie quando non c'è audio in riproduzione, per evitare il burn-in dell'OLED. Un suono o una modifica in OpenChatMix fanno tornare la schermata abituale, la manopola no.",  // IdleHintSilentKnob
    L"Appare sullo schermo delle cuffie anche durante la riproduzione, per evitare il burn-in dell'OLED. Una modifica in OpenChatMix o la scorciatoia dello screen saver fanno tornare la schermata abituale finché l'attesa non trascorre di nuovo, la manopola no.",  // IdleHintWhileSoundSilentKnob
    L"Finché l'immagine cambia in fretta, come con \"Stelle\" o una GIF veloce, la stazione base ignora la propria manopola e i propri pulsanti. Quelli delle cuffie continuano a funzionare.",  // IdleFastHint
    L"Barre che seguono l'audio riempiono tutto lo schermo delle cuffie, come un equalizzatore. Nel frattempo la stazione base ignora la propria manopola e i propri pulsanti; quelli delle cuffie continuano a funzionare. Le schermate degli add-on, come i messaggi di Discord, appaiono in primo piano.",  // VisualizerHintSilentKnob
    L"È il timeout della stazione base stessa e l'audio non lo ferma. Mentre è attivo lo screen saver di OpenChatMix, la stazione base non avvia il proprio. Se \"Avvia dopo\" è più lungo di \"Timeout dello schermo\", interviene prima la stazione base.",  // ScreenTimeoutHint
    L"Attiva e disattiva l'effetto DTS che SteelSeries GG installa in Windows e, insieme, l'icona sulla stazione base. GG può restare chiuso. Senza quell'effetto cambia solo l'icona.",  // SurroundHint
    L"Profilo surround",  // SurroundProfile
    L"Profilo stereo",  // StereoProfile
    L"Potenziamento bassi",  // BassEnhancement
    L"Potenziamento dialoghi",  // DialogueEnhancement
    L"Studio",  // OptStudio
    L"Cinema",  // OptCinema
    L"Predefinito",  // OptDefault
    L"Stanza piccola",  // OptSmallRoom
    L"Stanza grande",  // OptLargeRoom
    L"Sperimentale, non ancora provato su un paio di cuffie. Il profilo surround vale per l'audio 5.1 e 7.1, il profilo stereo per quello a due canali. Dove non è selezionato nulla, resta la scelta fatta in GG: OpenChatMix non può leggerla.",  // DtsHint
};
static_assert(IsComplete(kItalian), "every Text needs a translation");

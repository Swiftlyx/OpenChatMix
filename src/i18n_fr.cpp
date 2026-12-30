#include "i18n_tables.h"

// French.
constexpr TextTable kFrench = {
    L"Aucun casque",  // NoHeadset
    L"Aucun casque · raccourcis uniquement",  // NoHeadsetStatus
    L"Molette : ChatMix",  // DialChatMix
    L"Molette : volume",  // DialVolume
    L"SteelSeries GG est actif — fermez-le",  // GgRunning
    L"Jeu",  // Game
    L"Chat",  // Chat
    L"Médias",  // Media
    L"Ajouter",  // Add
    L"Les applications apparaissent ici dès qu'elles émettent du son. Vous pouvez ajouter les autres manuellement.",  // AppsEmpty
    L"non lancée",  // NotRunning
    L"Ajouter une application",  // AddApp
    L"Rechercher",  // SearchApps
    L"Ajouter à",  // AddTo
    L"Parcourir (.exe)",  // BrowseExe
    L"Choisir une application",  // BrowseTitle
    L"Applications",  // BrowseFilter
    L"Aucune application en cours",  // NoRunningApps
    L"Aucun résultat",  // NothingFound
    L"Paramètres",  // Settings
    L"Raccourcis clavier",  // Hotkeys
    L"Favoriser le jeu",  // MoreGame
    L"Favoriser le chat",  // MoreChat
    L"Équilibré",  // Balanced
    L"équilibré",  // BalancedSuffix
    L"Non défini",  // NotAssigned
    L"Tapez le raccourci",  // PressKeys
    L"Cliquez sur un raccourci pour le modifier. Une seule touche suffit, par exemple la molette de volume d'un clavier ; elle n'agit alors plus dans les autres applications.",  // HotkeyHintIdle
    L"Esc pour annuler · Backspace pour effacer",  // HotkeyHintRecording
    L"Les raccourcis en rouge sont utilisés par une autre application",  // HotkeyTaken
    L"Définir les raccourcis dans les paramètres",  // HotkeysInSettings
    L"Général",  // General
    L"Langue",  // LanguageLabel
    L"Démarrer avec Windows",  // StartWithWindows
    L"Pour les raccourcis",  // ShowPopup
    L"Quitter OpenChatMix",  // Quit
    L"Fonctionne avec tous les casques et haut-parleurs : la balance s'applique à la sortie par défaut et se règle avec les raccourcis clavier ou la molette de la souris. La molette ChatMix et les réglages natifs fonctionnent sur les Arctis Nova Pro Wired et Wireless, Nova 7, 7X, 7 Gen 2, Nova Elite, Arctis 7+, Nova 5X et Arctis 7.",  // SupportFooter
    L"Ouvrir",  // TrayOpen
    L"Paramètres",  // TraySettings
    L"Reconnecter le casque",  // TrayReconnect
    L"Quitter",  // TrayExit
    L"Casque",  // HeadsetPage
    L"Égaliseur",  // Equalizer
    L"Personnalisé",  // EqCustom
    L"Réinitialiser",  // EqReset
    L"Ce préréglage est enregistré dans le casque. Choisissez Personnalisé pour modifier la courbe.",  // EqPresetActive
    L"Microphone",  // Microphone
    L"Volume du micro",  // MicVolume
    L"Effet local",  // Sidetone
    L"Luminosité LED micro coupé",  // MicLed
    L"Son",  // Sound
    L"Gain",  // Gain
    L"Limiteur de volume",  // VolumeLimiter
    L"Écran",  // Display
    L"Luminosité",  // Brightness
    L"Assombrir l'écran après",  // ScreenDim
    L"Alimentation",  // Power
    L"Arrêt automatique",  // AutoOff
    L"Sans fil",  // Wireless
    L"Mode 2,4 GHz",  // WirelessMode
    L"Bluetooth",  // Bluetooth
    L"Activer avec le casque",  // BluetoothPowerOn
    L"Baisser le jeu pendant les appels",  // BluetoothAutoMute
    L"Désactivé",  // OptOff
    L"Faible",  // OptLow
    L"Moyen",  // OptMedium
    L"Élevé",  // OptHigh
    L"Jamais",  // OptNever
    L"Muet",  // OptMute
    L"Vitesse",  // OptSpeed
    L"Portée",  // OptRange
    L"min",  // MinutesShort
    L"ms",  // MillisecondsShort
    L"Batterie",  // Battery
    L"en charge",  // Charging
    L"Le casque est éteint",  // HeadsetOff
    L"Avertir quand SteelSeries GG est actif",  // WarnGg
    L"SteelSeries GG est actif",  // GgBalloonTitle
    L"GG prend le contrôle de votre casque tant qu'il est ouvert. Quittez GG pour utiliser OpenChatMix.",  // GgBalloonText
    L"Routage audio",  // Routing
    L"Mode périphériques virtuels",  // RoutingMode
    L"Mixer Jeu et Chat à partir de deux périphériques audio virtuels au lieu de modifier le volume des applications.",  // RoutingModeHint
    L"Périphérique Jeu",  // RoutingGame
    L"Périphérique Chat",  // RoutingChat
    L"Sortie",  // RoutingOutput
    L"Non sélectionné",  // NotSelected
    L"Casque (automatique)",  // AutomaticHeadset
    L"Actif",  // RoutingRunning
    L"Choisissez un périphérique pour Jeu et pour Chat, ainsi qu'une sortie",  // RoutingNeedsDevices
    L"Chaque canal a besoin de son propre périphérique, et aucun canal ne doit être lu sur celui d'un autre",  // RoutingSameDevice
    L"Un périphérique sélectionné n'est pas disponible",  // RoutingDeviceMissing
    L"Masquer",  // Dismiss
    L"Aucun périphérique de lecture trouvé",  // NoPlaybackDevices
    L"Enregistrer",  // EqSave
    L"Importer",  // EqImport
    L"Dossier",  // EqFolder
    L"Mes préréglages",  // MyPresets
    L"Préréglages d'égaliseur",  // PresetFilter
    L"Enregistrer le préréglage d'égaliseur",  // SavePresetTitle
    L"Importer un préréglage d'égaliseur",  // ImportPresetTitle
    L"Mon préréglage",  // DefaultPresetName
    L"Écran de veille",  // IdleScreen
    L"Animation",  // IdleAnimation
    L"Étoiles",  // IdleStars
    L"Horloge",  // IdleClock
    L"Jeu de la vie",  // IdleLife
    L"Écran éteint",  // IdleBlank
    L"Image ou GIF",  // IdleImage
    L"Démarrer après",  // IdleDelay
    L"s",  // SecondsShort
    L"Fichier",  // IdleFile
    L"Choisir",  // IdleChoose
    L"Choisir une image ou un GIF",  // IdleImageTitle
    L"Images",  // ImageFilter
    L"S'affiche sur l'écran du casque quand aucun son n'est lu, pour éviter le marquage de l'OLED. Un son ou la molette à côté de l'écran rétablissent l'affichage habituel.",  // IdleHint
    L"À l'écran en ce moment",  // IdleShowing
    L"Gérer les périphériques avec le mode",  // RoutingManage
    L"Active les périphériques Jeu et Chat et les définit par défaut dans Windows tant que le mode est actif, puis les désactive quand il s'arrête ou qu'OpenChatMix se ferme.",  // RoutingManageHint
    L"Choisissez ci-dessous deux câbles audio virtuels ; les plus courants sont sélectionnés automatiquement.",  // RoutingNoCables
    L"Windows n'a pas changé les périphériques",  // RoutingManageFailed
    L"Mixeur",  // Mixer
    L"Groupes",  // Groups
    L"Aucune application",  // GroupEmpty
    L"Ces applications suivent le côté Jeu. Celles qui ne sont dans aucun groupe arrivent aussi ici ; celles que vous retirez restent hors de ChatMix jusqu'à ce que vous les ajoutiez à nouveau.",  // GroupGameHint
    L"Ces applications suivent le côté Chat de la balance.",  // GroupChatHint
    L"Ces applications ignorent ChatMix ; leur volume se règle avec le curseur Médias du mixeur.",  // GroupMediaHint
    L"Lecture sur",  // PlaysOn
    L"L'égaliseur fonctionne en mode périphériques virtuels, où Jeu et Chat passent par OpenChatMix, et sur le microphone traité.",  // EqNeedsRouting
    L"Paramètres audio",  // OpenAudioSettings
    L"Préréglages",  // Presets
    L"Bande",  // Band
    L"Cloche",  // FilterPeak
    L"Plateau grave",  // FilterLowShelf
    L"Plateau aigu",  // FilterHighShelf
    L"Passe-bas",  // FilterLowPass
    L"Passe-haut",  // FilterHighPass
    L"Coupe-bande",  // FilterNotch
    L"Fréquence",  // Frequency
    L"Gain",  // Level
    L"Préampli",  // Preamp
    L"Type",  // FilterType
    L"OpenChatMix",  // PresetsBuiltin
    L"De SteelSeries GG",  // PresetsSonar
    L"Apparence",  // Appearance
    L"Thème, couleur, arrière-plan",  // AppearanceSummary
    L"Audio",  // AudioSection
    L"Groupes, périphériques virtuels, atténuation",  // AudioSummary
    L"Notifications",  // Notifications
    L"Pop-ups, batterie, SteelSeries GG",  // NotificationsSummary
    L"Profils d'application",  // Profiles
    L"Balance et égaliseurs appliqués tant qu'une application est ouverte",  // ProfilesSummary
    L"Thème",  // Theme
    L"Auto",  // ThemeAuto
    L"Clair",  // ThemeLight
    L"Sombre",  // ThemeDark
    L"Contraste",  // Contrast
    L"Standard",  // ContrastStandard
    L"Moyen",  // ContrastMedium
    L"Élevé",  // ContrastHigh
    L"Couleur",  // Color
    L"Couleur d'accentuation de Windows",  // WindowsColor
    L"Couleur personnalisée",  // CustomColor
    L"Teinte",  // Hue
    L"Saturation",  // Saturation
    L"Saisissez un code HEX, par ex. #3B82F6",  // HexHint
    L"Couleur Jeu",  // GameColor
    L"Couleur Chat",  // ChatColor
    L"Assortie à la couleur Jeu",  // ChatColorAuto
    L"Les couleurs restent douces, et Chat garde toujours une teinte différente de Jeu pour bien distinguer les deux côtés.",  // ColorsHint
    L"Arrière-plan",  // Background
    L"Acrylique",  // Acrylic
    L"Mica",  // Mica
    L"Uni",  // Solid
    L"Réduire les animations",  // ReduceMotion
    L"Icône de notification",  // TrayIcon
    L"Couleur",  // TrayColor
    L"Monochrome",  // TrayMono
    L"Groupe Médias",  // MediaGroupToggle
    L"Les applications du groupe Médias ignorent ChatMix et ont leur propre volume. En mode périphériques virtuels, Médias a besoin de son propre périphérique virtuel.",  // MediaGroupHint
    L"Diriger les applications vers leur périphérique",  // AutoRoute
    L"Les applications de chat sont lues sur le périphérique Chat, toutes les autres sur le périphérique Jeu. Certaines ne changent qu'après un redémarrage.",  // AutoRouteHint
    L"Baisser le jeu pendant le chat",  // Ducking
    L"Tant qu'il y a du son dans le chat, le côté Jeu est moins fort.",  // DuckingHint
    L"Baisser de",  // DuckingAmount
    L"Pour la molette du casque",  // DialPopup
    L"Affiche la balance quand vous tournez la molette ChatMix du casque.",  // DialPopupHint
    L"Alerte de batterie faible",  // BatteryAlert
    L"Avertir à",  // BatteryThreshold
    L"Batterie faible",  // BatteryLowTitle
    L"à recharger bientôt",  // BatteryLowText
    L"Couper le son du chat",  // MuteChat
    L"Chat coupé",  // ChatMuted
    L"Chat réactivé",  // ChatUnmuted
    L"Ajouter un jeu",  // AddGame
    L"Ajoutez une application ou un jeu : sa balance et ses égaliseurs s'appliquent tant qu'elle est ouverte et sont annulés à sa fermeture.",  // NoProfiles
    L"Balance",  // ProfileBalance
    L"Égaliseur Jeu",  // ProfileGameEq
    L"Égaliseur du casque",  // ProfileHeadsetEq
    L"Inchangé",  // Unchanged
    L"Supprimer le profil",  // RemoveProfile
    L"Égaliseur",  // Equalizers
    L"Effets",  // EqEffects
    L"Renfort des graves",  // BassBoost
    L"Renfort des aigus",  // TrebleBoost
    L"Clarté des voix",  // VoiceClarity
    L"Volume intelligent",  // SmartVolume
    L"Équilibre les passages forts et faibles.",  // SmartVolumeHint
    L"Désactivé",  // EffectOff
    L"Doux",  // SmartQuiet
    L"Équilibré",  // SmartBalanced
    L"Fort",  // SmartLoud
    L"Ajoute l'onglet Égaliseur : Jeu, Chat et Médias peuvent être égalisés en mode périphériques virtuels, le microphone toujours.",  // EqFeatureHint
    L"Gérer les préréglages…",  // ManagePresets
    L"Préréglages de jeux",  // GamePresets
    L"Appliqués comme courbe personnalisée. Une courbe personnalisée non enregistrée est d'abord conservée dans « Mes préréglages ».",  // GamePresetsHint
    L"Sauvegarde de la courbe personnalisée",  // CurveBackup
    L"Mises à jour",  // Updates
    L"Rechercher les mises à jour",  // CheckUpdates
    L"Une fois par jour, dans les versions publiées du projet sur GitHub. Rien d'autre n'est envoyé.",  // CheckUpdatesHint
    L"Vérifier",  // UpdateCheckNow
    L"Vérification…",  // UpdateChecking
    L"À jour",  // UpdateCurrent
    L"Nouvelle version",  // UpdateAvailable
    L"Installer",  // UpdateInstall
    L"Téléchargement…",  // UpdateDownloading
    L"Échec de la mise à jour",  // UpdateFailed
    L"Échec de la vérification",  // UpdateCheckFailed
    L"Ouvrir la page",  // UpdateOpenPage
    L"Une nouvelle version est prête à être installée dans Paramètres.",  // UpdateBalloonText
    L"Version",  // VersionLabel
    L"Icône à l'équilibre",  // TrayBalancedIcon
    L"raccourcis",  // HotkeysOnly
    L"Sortie suivante",  // NextOutput
    L"Périphérique de sortie",  // OutputDevice
    L"Aucune autre sortie",  // NoOtherOutput
    L"Molette de la souris",  // WheelControl
    L"Maintenez les touches et tournez la molette : vers le haut pour favoriser le chat, vers le bas pour le jeu. Cliquez sur la molette pour équilibrer. Seule cette combinaison exacte est utilisée : le zoom avec Ctrl ou Ctrl + Alt et la molette fonctionne toujours.",  // WheelControlHint
    L"Micro",  // MicShort
    L"Suppression du bruit, compresseur, égaliseur, plugins",  // MicSummary
    L"Traiter le microphone",  // MicProcessing
    L"Le microphone traité est envoyé dans un câble virtuel. Choisissez l'autre extrémité, par exemple CABLE Output, comme microphone dans Discord, OBS ou le jeu.",  // MicProcessingHint
    L"Microphone",  // MicInput
    L"Câble virtuel",  // MicOutput
    L"Par défaut dans Windows",  // MicDefaultInput
    L"Automatique (CABLE Input)",  // MicAutomaticCable
    L"Aucun câble virtuel pour le microphone. Installez VB-Audio Virtual Cable ou choisissez un câble.",  // MicNoCable
    L"Maintenir les niveaux",  // MicKeepLevels
    L"Windows et les applications d'appel baissent d'elles-mêmes le niveau du microphone. Cette option maintient les deux extrémités du câble à 100 % et le microphone à 100 %, ou au niveau défini par ses raccourcis de volume.",  // MicKeepLevelsHint
    L"Suppression du bruit",  // NoiseSuppressionLabel
    L"Standard",  // NoiseStandard
    L"Forte",  // NoiseStrong
    L"Standard élimine le bruit des ventilateurs, du clavier et de la pièce ; Forte coupe aussi le microphone quand vous ne parlez pas.",  // NoiseHint
    L"Compresseur",  // CompressorLabel
    L"Léger",  // CompressorLight
    L"Moyen",  // CompressorMedium
    L"Fort",  // CompressorStrong
    L"Renforce la voix quand elle est faible et l'adoucit quand elle est forte.",  // CompressorHint
    L"Égaliseur",  // MicEqualizer
    L"Plugins",  // Plugins
    L"Les effets VST 2 et VST 3 agissent après les étapes intégrées, de haut en bas ; cliquez sur un plugin pour ouvrir sa fenêtre. Pour une suppression du bruit par IA, ajoutez DeepFilterNet-OpenChatMix.dll depuis les versions d'OpenChatMix sur GitHub ou, avec une carte NVIDIA RTX, NVAudioEffects.dll depuis le redistribuable Audio Effects de NVIDIA.",  // PluginsHint
    L"Ajouter un plugin",  // AddPlugin
    L"Choisir un plugin",  // PluginTitle
    L"Plugins",  // PluginFilter
    L"n'a pas pu être chargé",  // PluginNotLoaded
    L"Périphériques de sortie",  // OutputDevices
    L"Sorties et microphones : priorité, changement",  // DevicesSummary
    L"Changer quand un périphérique se déconnecte",  // SwitchOnLoss
    L"Le son passe au périphérique le plus haut dans la liste ci-dessous qui est encore connecté.",  // SwitchOnLossHint
    L"Revenir à un périphérique reconnecté",  // ReturnToPreferred
    L"Quand le premier périphérique de la liste se reconnecte, le son y revient.",  // ReturnToPreferredHint
    L"Priorité",  // Priority
    L"Les périphériques déconnectés ou désactivés ne sont pas affichés ici. Pour en gérer un, activez-le d'abord dans les paramètres de son de Windows (Système → Son → Tous les périphériques audio). Les câbles virtuels sont exclus. Cliquez sur un périphérique pour l'utiliser maintenant ; le raccourci Sortie suivante suit cet ordre.",  // PriorityHint
    L"ajoute",  // AddsLatency
    L"Langue, démarrage avec Windows, sauvegarde, journal, quitter",  // GeneralSummary
    L"Ordre de traitement",  // ProcessingOrder
    L"Faites glisser les étapes pour changer l'ordre dans lequel le son du microphone les traverse.",  // ProcessingOrderHint
    L"Écouter le microphone",  // MicMonitor
    L"Lit le microphone traité dans votre casque, pour essayer les réglages et les plugins. Les autres ne l'entendent toujours que par le câble.",  // MicMonitorHint
    L"Seuls les périphériques connectés sont affichés ; les câbles virtuels sont masqués. Pour utiliser un périphérique désactivé, activez-le dans les paramètres de son de Windows.",  // HiddenDevicesHint
    L"Seuls les périphériques connectés sont affichés. Pour utiliser un périphérique désactivé, activez-le dans les paramètres de son de Windows.",  // DisabledDevicesHint
    L"Couleurs",  // TrayIconColors
    L"Les changements sont immédiats, sans mouvement ; le défilement garde une courte transition.",  // ReduceMotionHint
    L"Niveau",  // MicLevel
    L"Une voix avec des crêtes autour de −12 dB convient ; gardez les crêtes sous 0 dB pour éviter la distorsion.",  // MicLevelHint
    L"copie",  // CopySuffix
    L"Ne jamais basculer vers",  // NeverSwitchTo
    L"Le changement après une déconnexion et le raccourci Sortie suivante ignorent ces périphériques. Vous pouvez toujours en utiliser un en cliquant dessus.",  // NeverSwitchToHint
    L"Tous les périphériques connectés sont dans « Ne jamais basculer vers ».",  // AllOutputsExcluded
    L"Quand la balance est à l'équilibre, l'icône affiche la charge du casque, avec un éclair pendant la recharge. Si le casque n'indique pas sa batterie, les barres restent.",  // TrayBatteryHint
    L"Bienvenue dans OpenChatMix",  // TourWelcomeTitle
    L"Équilibrez le jeu et le chat avec une seule commande, sur n'importe quel casque ou haut-parleur.",  // TourWelcomeText
    L"Ctrl + Alt + ← / → déplace la balance, Ctrl + Alt + ↓ la remet à l'équilibre. Modifiez ces raccourcis dans Paramètres → Raccourcis clavier.",  // TourHotkeys
    L"Sur un casque SteelSeries doté d'une molette ChatMix, la molette fonctionne aussi.",  // TourDial
    L"Cliquez sur l'icône de la zone de notification pour ouvrir ce panneau ; elle indique la balance.",  // TourTray
    L"Applications en groupes",  // TourGroupsTitle
    L"ChatMix baisse un seul côté : Jeu ou Chat.",  // TourGroupsText
    L"Les applications suivent Jeu, sauf si vous les placez dans un autre groupe.",  // TourGroupsGame
    L"Discord et le chat de groupe Xbox sont dans Chat dès le départ.",  // TourGroupsChat
    L"Ouvrez un groupe sur la page Mixeur pour y ajouter une application ; l'icône de corbeille la retire.",  // TourGroupsAdd
    L"Des options à la demande",  // TourExtrasTitle
    L"OpenChatMix reste léger : les options sont désactivées tant que vous n'en avez pas besoin et n'utilisent de la mémoire qu'une fois activées.",  // TourExtrasText
    L"Le groupe Médias et l'égaliseur sont désactivés. Activez-les dans Paramètres → Audio.",  // TourExtrasEq
    L"Le mode périphériques virtuels donne à Jeu et à Chat leurs propres périphériques, pour les streams et les enregistrements.",  // TourExtrasRouting
    L"La chaîne du microphone ajoute la suppression du bruit, un égaliseur et des plugins VST.",  // TourExtrasMic
    L"À votre goût",  // TourYoursTitle
    L"Quelques endroits à découvrir.",  // TourYoursText
    L"Paramètres → Apparence : le thème, les couleurs et ce que montre l'icône de notification à l'équilibre, par exemple la batterie.",  // TourYoursLook
    L"Un casque SteelSeries obtient un onglet Casque avec ses propres réglages, de l'égaliseur au microphone.",  // TourYoursHeadset
    L"OpenChatMix démarre avec Windows. Changez cela, ou revoyez cette visite, dans Paramètres → Général.",  // TourYoursStart
    L"Ignorer",  // TourSkip
    L"Retour",  // TourBack
    L"Suivant",  // TourNext
    L"Commencer",  // TourDone
    L"Afficher la visite",  // TourShow
    L"Un aperçu de ce qu'OpenChatMix sait faire",  // TourShowHint
    L"Retour",  // TipBack
    L"Garder le panneau ouvert",  // TipPin
    L"Laisser le panneau se masquer",  // TipUnpin
    L"Bande précédente",  // TipPreviousBand
    L"Bande suivante",  // TipNextBand
    L"Supprimer le plugin",  // TipRemovePlugin
    L"Retirer du groupe ; l'application suit à nouveau Jeu",  // TipRemoveFromGroup
    L"Ne jamais basculer automatiquement vers ce périphérique",  // TipNeverSwitch
    L"Basculer à nouveau vers ce périphérique",  // TipSwitchAgain
    L"Renommer",  // TipRename
    L"Créer une copie",  // TipCopy
    L"Supprimer (vers la Corbeille)",  // TipDelete
    L"Barres",  // TipMarkBars
    L"Carré",  // TipMarkSquare
    L"Anneau",  // TipMarkRing
    L"Signe égal",  // TipMarkEquals
    L"Batterie du casque",  // TipMarkBattery
    L"Identique à la sortie",  // SameAsOutput
    L"Aucun · Médias est lu avec Jeu",  // RoutingMediaNone
    L"Périphérique virtuel",  // RoutingDevice
    L"Lecture sur",  // RoutingPlaysOn
    L"Périphérique Médias",  // RoutingMediaDevice
    L"Les applications qui ne sont ni dans Chat, ni dans Médias, ni dans Aux sont lues sur ce périphérique. Tant que le mode est actif, c'est la sortie par défaut : le curseur de la barre des tâches et les touches de volume le règlent, ainsi que les canaux lus avec lui.",  // RoutingGameHint
    L"Les applications du groupe Chat sont lues sur ce périphérique. Tant que le mode est actif, c'est le périphérique de communication par défaut : les appels y arrivent aussi. ChatMix l'équilibre avec Jeu.",  // RoutingChatHint
    L"Médias reçoit son propre câble virtuel, par exemple un troisième câble VB-Audio ou Virtual Audio Cable ; à vous de décider si vous en choisissez un. ChatMix ne le modifie jamais, seul son volume Windows agit. Ne prenez pas le câble qui reçoit votre microphone. Sans câble, Médias est lu avec Jeu.",  // RoutingMediaHint
    L"Sortie ligne",  // LineOut
    L"Mode de la sortie ligne",  // LineOutMode
    L"Haut-parleurs",  // OptSpeakers
    L"Streaming",  // OptStreaming
    L"Stream : son principal",  // StreamMain
    L"Stream : entrée aux",  // StreamAux
    L"Stream : microphone",  // StreamMic
    L"Écran de veille marche/arrêt",  // StartScreensaver
    L"Aucun écran de veille",  // ScreensaverOffTitle
    L"Choisissez-en un dans l'onglet Casque",  // ScreensaverOffText
    L"Couper le son du jeu",  // MuteGame
    L"Jeu coupé",  // GameMuted
    L"Jeu réactivé",  // GameUnmuted
    L"Seuls les câbles audio virtuels sont listés : un canal est lu depuis un câble, jamais depuis un casque ou des haut-parleurs. Pour utiliser un câble désactivé, activez-le dans les paramètres de son de Windows.",  // ChannelDevicesHint
    L"Égaliseur Chat",  // ProfileChatEq
    L"Égaliseur Médias",  // ProfileMediaEq
    L"Essayer sur le casque",  // IdleTest
    L"L'affiche pendant quelques secondes",  // IdleTestHint
    L"Tester",  // IdleTestButton
    L"Couper le son des médias",  // MuteMedia
    L"Médias coupés",  // MediaMuted
    L"Médias réactivés",  // MediaUnmuted
    L"S'efface quand ces applications SteelSeries GG affichent quelque chose à l'écran : ",  // IdleGgApps
    L"Icône Bluetooth",  // IdleBluetoothIcon
    L"S'affiche sur l'écran de veille quand le Bluetooth de la station de base est activé : fixe si un appareil est connecté, clignotement lent en attente d'un appareil et rapide pendant l'association.",  // IdleBluetoothIconHint
    L"En haut à gauche",  // CornerTopLeft
    L"En haut à droite",  // CornerTopRight
    L"En bas à gauche",  // CornerBottomLeft
    L"En bas à droite",  // CornerBottomRight
    L"Modules tiers",  // AddOns
    L"Programmes GameSense sur l'écran du casque, sans GG",  // AddOnsSummary
    L"Les programmes conçus pour SteelSeries GameSense peuvent afficher des messages et plus encore sur l'écran du casque via OpenChatMix quand SteelSeries GG est fermé. OpenChatMix n'en fournit aucun : ajoutez un programme que vous avez déjà en choisissant son fichier, OpenChatMix le lance et affiche ce qu'il envoie.",  // AddOnsHint
    L"SteelSeries GG est en cours d'exécution et affiche donc lui-même ces programmes. Les modules démarrent une fois GG fermé depuis son icône de notification.",  // AddOnsGgHint
    L"Les modules nécessitent un casque avec écran, comme l'Arctis Nova Pro.",  // AddOnsNoDisplayHint
    L"Fichier introuvable",  // AddOnMissing
    L"Actif",  // AddOnRunning
    L"Attend la fermeture de GG",  // AddOnsWaitGg
    L"Nécessite un casque avec écran",  // AddOnsNoDisplay
    L"Inactif",  // AddOnNotRunning
    L"Démarrer avec OpenChatMix",  // AddOnEnabled
    L"Fonctionne tant que SteelSeries GG est fermé et s'arrête quand GG démarre.",  // AddOnEnabledHint
    L"Affiche les écrans que le programme décrit pour les appareils SteelSeries.",  // AddOnGenericHint
    L"Supprimer le module",  // AddOnRemove
    L"Choisir un programme GameSense",  // AddOnBrowseTitle
    L"Micro coupé",  // CardMuted
    L"Vous avez rejoint",  // CardSelfJoined
    L"Vous avez quitté",  // CardSelfLeft
    L"Rejoint le salon",  // CardJoins
    L"Quitte le salon",  // CardLeaves
    L"Événements",  // AddOnEvents
    L"Ce que chaque événement Discord affiche sur l'écran du casque, comme dans SteelSeries GG.",  // AddOnEventsHint
    L"Message",  // EventMessage
    L"Quelqu'un parle",  // EventVoiceActivity
    L"Vous parlez",  // EventYourVoice
    L"Votre micro est coupé",  // EventMuted
    L"Quelqu'un rejoint votre salon",  // EventUserJoined
    L"Quelqu'un quitte votre salon",  // EventUserLeft
    L"Vous rejoignez un salon",  // EventYouJoined
    L"Vous quittez le salon",  // EventYouLeft
    L"Afficher à l'écran",  // AddOnShowEvent
    L"Répétition",  // AddOnRepeat
    L"Une fois",  // RepeatOnce
    L"Plusieurs fois",  // RepeatTimes
    L"Tant que ça dure",  // RepeatWhileOn
    L"Les affichages ci-dessous défilent tour à tour, puis l'écran habituel revient.",  // RepeatHint
    L"Les affichages ci-dessous défilent tour à tour tant que l'événement dure.",  // RepeatWhileOnHint
    L"Nombre de fois",  // AddOnTimes
    L"Affichages",  // AddOnDisplays
    L"Montrés l'un après l'autre, chacun pendant sa durée. Faites-en glisser un pour le déplacer.",  // AddOnDisplaysHint
    L"Affichage",  // AddOnDisplay
    L"Ajouter un affichage",  // AddOnAddDisplay
    L"Afficher sur le casque",  // AddOnPreview
    L"S'affiche quand les modules sont actifs, avec des noms et un texte d'exemple.",  // AddOnPreviewHint
    L"Rétablir par défaut",  // AddOnReset
    L"Contenu",  // AddOnDisplayKind
    L"Texte",  // AddOnKindText
    L"Image",  // AddOnKindImage
    L"Durée",  // AddOnLength
    L"Icône",  // AddOnIcon
    L"Textes",  // AddOnWords
    L"L'en-tête est en gras à côté de l'icône, le texte en dessous. Ajoutez un champ et l'événement le remplit.",  // AddOnFieldsHint
    L"En-tête",  // AddOnHeading
    L"Texte",  // AddOnText
    L"Titre",  // FieldTitle
    L"Message",  // FieldMessage
    L"Utilisateur",  // FieldUser
    L"Salon",  // FieldChannel
    L"Fichier image",  // AddOnImageFile
    L"Une image ou un GIF, en noir et blanc sur tout l'écran.",  // AddOnImageHint
    L"Supprimer l'affichage",  // AddOnRemoveDisplay
    L"Alex (#général)",  // PreviewTitle
    L"Voici à quoi ressemble un message à l'écran.",  // PreviewMessage
    L"Alex",  // PreviewUser
    L"Général",  // PreviewChannel
    L"Visualiseur",  // Visualizer
    L"Afficher pendant la lecture",  // VisualizerShow
    L"Des barres qui suivent le son remplissent tout l'écran du casque, comme un égaliseur. Tourner la molette affiche un instant l'écran habituel ; les écrans des modules, comme les messages Discord, s'affichent par-dessus.",  // VisualizerHint
    L"Afficher pour",  // VisualizerFor
    L"Musique et vidéo",  // VisualizerMedia
    L"Tous les sons",  // VisualizerSound
    L"Tant qu'une application signale à Windows qu'elle lit un média, comme le montrent les contrôles multimédias de Windows : lecteurs, YouTube dans le navigateur, etc. Les barres ne suivent que cette application, sans Discord ni le jeu.",  // VisualizerMediaHint
    L"Dès que le casque émet du son, y compris les jeux et les appels.",  // VisualizerSoundHint
    L"2,4 GHz",  // Link24Ghz
    L"3,5 mm",  // LinkJack
    L"Couleur de la batterie",  // BatteryColor
    L"Thème",  // BatteryByTheme
    L"Charge",  // BatteryByCharge
    L"La batterie prend la couleur d'accentuation du thème.",  // BatteryThemeHint
    L"Du vert quand elle est pleine au rouge quand elle est vide.",  // BatteryChargeHint
    L"Sauvegarde",  // SettingsBackup
    L"Exporter",  // SettingsExport
    L"Importer",  // SettingsImport
    L"Paramètres, préréglages et plugins dans un seul fichier ZIP. L'importation redémarre OpenChatMix et conserve les paramètres actuels dans Backups.",  // SettingsTransferHint
    L"Exporter les paramètres",  // SettingsExportTitle
    L"Importer des paramètres",  // SettingsImportTitle
    L"Paramètres OpenChatMix",  // SettingsFilter
    L"Enregistré :",  // SettingsExported
    L"Impossible d'enregistrer le fichier.",  // SettingsExportFailed
    L"Ce fichier ne contient aucun paramètre OpenChatMix.",  // SettingsImportFailed
    L"Microphone suivant",  // NextMicrophone
    L"Aucun autre microphone",  // NoOtherMicrophone
    L"Micro sans traitement",  // MicProcessingOff
    L"Expérimental sur ce casque : si le son ne change pas, merci de le signaler sur GitHub.",  // EqExperimental
    L"Réduction max. du bruit",  // DeepFilterReduction
    L"Des valeurs plus basses laissent un peu d'ambiance, ce qui sonne plus naturel ; Illimitée supprime tout le bruit possible. DeepFilterNet ajoute environ 30 ms.",  // DeepFilterReductionHint
    L"Illimitée",  // DeepFilterUnlimited
    L"Post-filtre",  // DeepFilterPostFilter
    L"Supprime un peu plus du bruit restant entre les mots ; la voix peut paraître légèrement plus fine.",  // DeepFilterPostFilterHint
    L"Par défaut dans Windows",  // WindowsDefaultOutput
    L"Chaque groupe peut être lu sur son propre périphérique sans câble virtuel, par exemple Jeu et Chat sur le casque et Médias sur les haut-parleurs. Windows y envoie les applications du groupe, et ChatMix équilibre toujours Jeu et Chat.",  // GroupOutputsHint
    L"Les effets VST 2 et VST 3 agissent sur ce canal avant son volume, de haut en bas ; cliquez sur un plugin pour ouvrir sa fenêtre.",  // ChannelPluginsHint
    L"Pour supprimer le bruit dans la voix des autres, ajoutez DeepFilterNet-OpenChatMix.dll depuis les versions d'OpenChatMix sur GitHub.",  // ChatPluginsHint
    L"Latence des plugins",  // PluginsLatency
    L"Des valeurs plus basses laissent un peu d'ambiance, ce qui sonne plus naturel ; Illimitée supprime tout le bruit possible. Sur un canal, DeepFilterNet filtre le mixage des deux côtés et ajoute environ 40 ms.",  // DeepFilterChannelHint
    L"Effet local, micro sur perche",  // SidetoneBoomMic
    L"Effet local, micro intégré",  // SidetoneOnEarMic
    L"Contrôle du bruit",  // NoiseControl
    L"Niveau de réduction de bruit",  // NoiseCancellingLevel
    L"Niveau de transparence",  // TransparencyLevel
    L"Écran d'accueil",  // HomeScreen
    L"Transparence",  // OptTransparency
    L"ANC",  // OptNoiseCancelling
    L"Détaillé",  // OptDetailed
    L"Simple",  // OptSimple
    L"Les réglages de ce casque sont expérimentaux : ils suivent une description de son protocole et n'ont pas encore été confirmés sur ce modèle. Si l'un d'eux ne s'applique pas, merci de le signaler sur GitHub.",  // HeadsetExperimental
    L"Mode",  // NoiseMode
    L"Diagnostic",  // LogSection
    L"Tenir un journal",  // LogEnabled
    L"OpenChatMix.log enregistre ce que le casque signale et les erreurs éventuelles, pour les rapports de bug sur GitHub. Il peut contenir des noms d'appareils et d'applications ; désactivez-le quand vous avez terminé.",  // LogHint
    L"Ouvrir le dossier du journal",  // LogFolder
    L"Pour la molette en mode volume",  // VolumePopup
    L"Affiche le volume du casque quand vous tournez la molette du GameDAC ou de la station de base.",  // VolumePopupHint
    L"Volume du casque",  // HeadsetVolume
    L"rechange",  // SpareBattery
    L"Effet",  // NvidiaAfxEffect
    L"Bruit",  // NvidiaAfxNoise
    L"Écho de la pièce",  // NvidiaAfxEcho
    L"Les deux",  // NvidiaAfxBoth
    L"Intensité",  // NvidiaAfxIntensity
    L"Des valeurs plus basses conservent davantage le son d'origine.",  // NvidiaAfxIntensityHint
    L"Chargement du modèle sur la carte graphique…",  // NvidiaAfxLoading
    L"Fonctionne sur la carte graphique NVIDIA.",  // NvidiaAfxReady
    L"Le modèle n'a pas été chargé, le son passe donc sans modification. Installez le redistribuable Audio Effects de NVIDIA pour cette carte graphique ; si le journal est activé, il en indique la raison.",  // NvidiaAfxFailed
    L"Afficher les pop-ups",  // ShowPopups
    L"La balance, le volume et de courts messages dans un coin de l'écran.",  // ShowPopupsHint
    L"Coin de l'écran",  // PopupCorner
    L"Pour la molette en mode ChatMix",  // KnobPopup
    L"Affiche la balance quand vous tournez la molette du GameDAC ou de la station de base.",  // KnobPopupHint
    L"S'affiche même quand les pop-ups sont désactivés.",  // BatteryAlertHint
    L"Pour ce jeu",  // PresetsForGame
    L"Tapez pour rechercher…",  // MenuSearchHint
    L"Aucun résultat",  // MenuNoMatches
    L"Enregistrement dans",  // EqSavingIn
    L"Terminé",  // EqSaved
    L"Réduction de bruit activée",  // NoiseCancellingOn
    L"Transparence activée",  // TransparencyOn
    L"Contrôle du bruit désactivé",  // NoiseControlOff
    L"Pour le contrôle du bruit",  // NoisePopup
    L"Affiche le mode quand vous en changez avec le bouton du casque.",  // NoisePopupHint
    L"Contrôle du bruit sur l'écran de la station de base",  // NoiseScreen
    L"Y affiche un instant le nouveau mode quand vous en changez avec le bouton du casque, si SteelSeries GG est fermé.",  // NoiseScreenHint
    L"Pour le son en Bluetooth, par exemple depuis un téléphone.",  // BluetoothEqHint
    L"Votre voix dans le microphone du casque, réglée dans le casque lui-même : ni câble virtuel, ni latence supplémentaire.",  // MicEqHint
    L"Exclure de ChatMix : l'application garde son propre volume",  // TipLeaveOutOfChatMix
    L"hors de ChatMix",  // OutOfChatMix
    L"Aux",  // Aux
    L"Ces applications ignorent ChatMix ; leur volume se règle avec le curseur Aux du mixeur.",  // GroupAuxHint
    L"Groupe Aux",  // AuxGroupToggle
    L"Un second groupe semblable à Médias, comme Aux dans SteelSeries Sonar : ses applications ignorent ChatMix et ont leur propre volume. En mode périphériques virtuels, Aux a besoin de son propre périphérique virtuel.",  // AuxGroupHint
    L"Aucun · Aux est lu avec Jeu",  // RoutingAuxNone
    L"Périphérique Aux",  // RoutingAuxDevice
    L"Aux reçoit son propre câble virtuel, distinct de celui de Médias ; à vous de décider si vous en choisissez un. ChatMix ne le modifie jamais, seul son volume Windows agit. Ne prenez pas le câble qui reçoit votre microphone. Sans câble, Aux est lu avec Jeu.",  // RoutingAuxHint
    L"Égaliseur Aux",  // ProfileAuxEq
    L"Couper le son d'Aux",  // MuteAux
    L"Aux coupé",  // AuxMuted
    L"Aux réactivé",  // AuxUnmuted
    L"Garder les paramètres avec l'application",  // PortableMode
    L"Mode portable : les paramètres, les préréglages et l'état des plugins sont placés dans le dossier d'OpenChatMix.exe au lieu de %APPDATA%, et le suivent donc partout. Le changement les déplace et redémarre OpenChatMix.",  // PortableModeHint
    L"Impossible de déplacer les paramètres. Le dossier de l'application est peut-être en lecture seule, comme Program Files ; déplacez OpenChatMix.exe dans un dossier où vous pouvez écrire.",  // PortableFailed
    L"Périphérique du casque",  // RoutingOwnDevice
    L"Ce casque a ses propres périphériques Jeu et Chat : un périphérique virtuel est donc facultatif ici. Sans lui, le canal est lu directement sur le casque, sans égaliseur ni plugins.",  // RoutingOwnDeviceHint
    L"L'égaliseur fonctionne sur les canaux qui ont un périphérique virtuel et sur le microphone traité.",  // EqNeedsDevice
    L"Éclairage",  // Lighting
    L"Éclairage des écouteurs",  // EarcupLights
    L"Écouteur gauche",  // LeftEarcup
    L"Écouteur droit",  // RightEarcup
    L"Micro actif",  // MicUnmutedLed
    L"Micro coupé",  // MicMutedLed
    L"Enregistré pour",  // SoundDeviceLabel
    L"Chaque casque et chaque paire de haut-parleurs garde ses propres égaliseurs et plugins ; un appareil utilisé pour la première fois démarre sans eux.",  // OutputSoundHint
    L"Chaque microphone garde son propre traitement : suppression du bruit, égaliseur, compresseur et plugins.",  // MicSoundHint
    L"Périphériques",  // DevicesTitle
    L"Microphones",  // MicrophonesTab
    L"Changer quand un microphone se déconnecte",  // MicSwitchOnLoss
    L"Le microphone le plus haut dans la liste ci-dessous qui est encore connecté prend le relais.",  // MicSwitchOnLossHint
    L"Revenir à un microphone reconnecté",  // MicReturnToPreferred
    L"Quand le premier microphone de la liste se reconnecte, il reprend le relais.",  // MicReturnToPreferredHint
    L"Les microphones déconnectés ou désactivés ne sont pas affichés ici ; les câbles virtuels sont exclus. Le microphone choisi devient celui par défaut dans Windows, sauf si c'est un câble virtuel qui l'est, et l'entrée du traitement du microphone quand un microphone y est sélectionné. Cliquez sur un microphone pour l'utiliser maintenant ; le raccourci Microphone suivant suit cet ordre.",  // MicPriorityHint
    L"Le changement après une déconnexion et le raccourci Microphone suivant ignorent ces microphones. Vous pouvez toujours en utiliser un en cliquant dessus.",  // MicNeverSwitchToHint
    L"Tous les microphones connectés sont dans « Ne jamais basculer vers ».",  // AllMicsExcluded
    L"Aucun microphone trouvé",  // NoMicrophones
    L"Autoriser la mise en veille de l'ordinateur",  // AllowSleep
    L"Windows ne se met pas en veille tant qu'un flux audio est ouvert, et le mode périphériques virtuels comme le traitement du microphone gardent les leurs ouverts. Avec cette option, ils les ferment quand, depuis une minute, aucune application ne lit de son sur les périphériques virtuels ni n'enregistre le câble, et les rouvrent dès que l'une d'elles recommence ; le tout début d'un son peut alors être coupé.",  // AllowSleepHint
    L"En pause : aucune application ne lit de son sur les périphériques virtuels",  // RoutingPaused
    L"En pause : aucune application n'enregistre le câble",  // MicPaused
    L"Périphérique",  // ProfileDevice
    L"Tous les périphériques",  // AllDevices
    L"Pour chaque casque et chaque paire de haut-parleurs sans réglages propres dans ce profil.",  // ProfileAllDevicesHint
    L"Utilise les réglages de tous les périphériques tant que vous ne modifiez rien ci-dessous.",  // ProfileInheritsHint
    L"S'appliquent quand vous utilisez ce périphérique : si vous passez à un autre pendant le jeu, ses préréglages prennent le relais.",  // ProfileOwnHint
    L"Utiliser les réglages de tous les périphériques",  // ProfileUseAllDevices
    L"LED micro coupé",  // MuteLightStyle
    L"Fixe",  // OptSteady
    L"Respiration",  // OptBreathing
    L"Expérimental : suit la description de SteelSeries et n'a pas encore été essayé sur un casque. Commencez à faible volume. L'égaliseur n'agit que tant qu'OpenChatMix est ouvert ; l'application le réapplique à chaque connexion ou mise en marche du casque.",  // EqChipHint
    L"Détection intra-auriculaire",  // InEarDetection
    L"Son surround",  // SurroundSound
    L"boîtier",  // CaseBattery
    L"Préréglage d'égaliseur",  // EqualizerPreset
    L"Identique à la sortie par défaut de Windows",  // SameAsWindowsDefault
    L"Suit toujours la sortie. Désactivez cette option pour donner au canal ses propres périphériques, dans l'ordre de votre choix.",  // ChannelFollowHint
    L"Lecture sur le périphérique par défaut de Windows. Désactivez cette option pour donner au groupe ses propres périphériques, dans l'ordre de votre choix.",  // GroupFollowHint
    L"La lecture se fait sur le premier périphérique de la liste qui est connecté et allumé, puis passe au suivant quand il se déconnecte ou que son casque s'éteint. Cliquez sur un périphérique pour le mettre en premier, ou faites-le glisser ailleurs. Les périphériques non connectés ne sont pas affichés.",  // ChannelPriorityHint
    L"Tous les périphériques connectés sont dans « Ne jamais lire sur ».",  // AllChannelDevicesExcluded
    L"Ne jamais lire sur",  // NeverPlaysOn
    L"Ces périphériques sont ignorés. S'il n'en reste aucun autre dans la liste, le canal est lu sur la sortie.",  // ChannelExcludedHint
    L"Ces périphériques sont ignorés. S'il n'en reste aucun autre dans la liste, le groupe est lu sur le périphérique par défaut de Windows.",  // GroupExcludedHint
    L"Ne jamais lire ici",  // TipNeverPlayHere
    L"Lire à nouveau ici",  // TipPlayHereAgain
    L"Faire clignoter le voyant du dongle quand le casque est éteint",  // DongleLightBlink
    L"Quand un module doté de son propre écran est actif, cet écran remplace l'animation.",  // IdleAddOnHint
    L"Chargement…",  // AddOnLoading
    L"Recherche…",  // AddOnSearching
    L"Le module n'a pas répondu.",  // AddOnNoAnswer
    L"Garder actif pendant la lecture",  // IdleWhileSound
    L"Le son n'empêche pas l'écran de veille. Le visualiseur, s'il est activé, reste prioritaire pendant la lecture.",  // IdleWhileSoundHint
    L"S'affiche sur l'écran du casque même quand du son est lu, pour éviter le marquage de l'OLED. La molette à côté de l'écran ou un changement dans OpenChatMix rétablissent l'affichage habituel jusqu'à ce que le délai s'écoule à nouveau.",  // IdleHintWhileSound
    L"Bouton, appui simple",  // NoiseButton
    L"ANC marche/arrêt",  // NoiseButtonHeadset
    L"Transparence marche/arrêt",  // NoiseButtonTransparency
    L"Rien",  // NoiseButtonNothing
    L"Expérimental, et seulement quand OpenChatMix est ouvert : quand un appui active l'ANC, l'application change de mode juste après, l'ANC s'active donc un court instant. Un appui quand l'ANC est active la désactive toujours, car le casque le signale exactement comme le menu de la station de base. Le double appui et le menu fonctionnent comme avant.",  // NoiseButtonHint
    L"Jeu plus fort",  // GameLouder
    L"Jeu moins fort",  // GameQuieter
    L"Chat plus fort",  // ChatLouder
    L"Chat moins fort",  // ChatQuieter
    L"Médias plus fort",  // MediaLouder
    L"Médias moins fort",  // MediaQuieter
    L"Aux plus fort",  // AuxLouder
    L"Aux moins fort",  // AuxQuieter
    L"Volume",  // VolumeHotkeys
    L"Chaque appui modifie le volume de 5 %. Médias et Aux apparaissent quand leur groupe est activé.",  // VolumeHotkeysHint
    L"Microphone plus fort",  // MicLouder
    L"Microphone moins fort",  // MicQuieter
    L"Icône du panneau",  // PanelIcon
    L"Comme l'icône de notification",  // PanelIconLikeTray
    L"Quand la balance est à l'équilibre, l'icône en haut du panneau reprend le symbole de l'icône de notification. Désactivez cette option pour en choisir un autre.",  // PanelIconLikeTrayHint
    L"Android",  // BatteryAndroid
    L"Comme dans Android : verte pendant la charge, rouge à 20 % ou moins.",  // PanelBatteryAndroidHint
    L"Dans la couleur de batterie choisie ci-dessus, avec le vert plus doux du thème pendant la charge et en rouge à 20 % ou moins.",  // PanelBatteryThemeHint
    L"Sur ce casque, c'est la molette ChatMix qui règle la balance. Les applications de chat sont lues sur son périphérique Chat, les autres sur Jeu. Pour équilibrer plutôt dans OpenChatMix, activez l'option dans Paramètres → Audio.",  // BalanceOnHeadset
    L"Ouvrir dans une fenêtre",  // TipOpenWindow
    L"Revenir au panneau",  // TipDockPanel
    L"Réduire",  // TipMinimize
    L"Agrandir",  // TipMaximize
    L"Restaurer",  // TipRestore
    L"Fermer",  // TipClose
    L"Ouvrir le panneau",  // TrayOpenPanel
    L"Ouvrir depuis l'icône de notification",  // OpenFromTray
    L"Dernier utilisé",  // OpenLast
    L"Panneau",  // OpenPanel
    L"Fenêtre",  // OpenWindow
    L"Ce qu'ouvre un clic sur l'icône de notification. L'autre vue se trouve dans le menu de l'icône et derrière un bouton en haut.",  // OpenFromTrayHint
    L"Balance dans OpenChatMix",  // BalanceInApp
    L"OpenChatMix ne peut pas lire la molette ChatMix de ce casque. Avec cette option, son curseur et ses raccourcis équilibrent Jeu et Chat comme sur les autres casques ; laissez la molette au milieu.",  // BalanceInAppHint
    L"Soutenir sur Ko-fi",  // SupportKofi
    L"Bandes",  // EqBands
    L"Général",  // SectionBasics
    L"Aide",  // SectionHelp
    L"Style",  // SectionStyle
    L"Actions",  // SectionActions
    L"Pop-ups",  // SectionPopups
    L"Écoute",  // SectionListening
    L"Traitement",  // SectionProcessing
    L"Module",  // AddOnSection
    L"Choisir ce qui s'affiche ici",  // MixerCardsTip
    L"Rien n'est sélectionné pour cette colonne.",  // MixerCardsEmpty
    L"Afficher l'icône de notification",  // TrayIconShown
    L"Sans l'icône, OpenChatMix continue de fonctionner, raccourcis et pop-ups compris : relancez-le pour l'ouvrir.",  // TrayIconShownHint
    L"Actions rapides",  // QuickActions
    L"Cartes",  // MixerCardsSection
    L"Activé",  // OptOn
    L"Actions rapides dans le mixeur",  // MixerColumn
    L"Dans une fenêtre large : des options des paramètres, le microphone et les périphériques à côté de ChatMix et des groupes.",  // MixerColumnHint
    L"Délai de l'écran",  // ScreenTimeout
    L"Après le délai",  // ScreenTimeoutMode
    L"Assombrir",  // OptDim
    L"Son d'application",  // SectionAppSound
    L"Ajouter le son d'une application",  // MicAppSound
    L"Les autres entendent l'application avec votre voix ; les effets du microphone ne la modifient pas. Désactivez la suppression du bruit dans Discord, sinon il prend la musique pour du bruit.",  // MicAppSoundHint
    L"Application",  // MicAppSource
    L"Volume pour les autres",  // MicAppLevel
    L"Moins fort quand je parle",  // MicAppDuck
    L"Son d'application dans le micro",  // MicAppToggle
    L"Windows ne peut pas enregistrer une seule application ici : il faut Windows 10 version 2004 ou ultérieure.",  // MicAppUnavailable
    L"S'affiche sur l'écran du casque quand aucun son n'est lu, pour éviter le marquage de l'OLED. Un son ou un changement dans OpenChatMix rétablissent l'affichage habituel, pas la molette.",  // IdleHintSilentKnob
    L"S'affiche sur l'écran du casque même quand du son est lu, pour éviter le marquage de l'OLED. Un changement dans OpenChatMix ou le raccourci de l'écran de veille rétablissent l'affichage habituel jusqu'à ce que le délai s'écoule à nouveau, pas la molette.",  // IdleHintWhileSoundSilentKnob
    L"Tant que l'image change vite, comme avec « Étoiles » ou un GIF rapide, la station de base ignore sa propre molette et ses boutons. Ceux du casque fonctionnent toujours.",  // IdleFastHint
    L"Des barres qui suivent le son remplissent tout l'écran du casque, comme un égaliseur. Pendant ce temps, la station de base ignore sa propre molette et ses boutons ; ceux du casque fonctionnent toujours. Les écrans des modules, comme les messages Discord, s'affichent par-dessus.",  // VisualizerHintSilentKnob
    L"C'est le délai propre à la station de base, et le son ne le retarde pas. Tant que l'écran de veille d'OpenChatMix est affiché, la station de base ne lance pas le sien. Si « Démarrer après » est plus long que « Délai de l'écran », la station de base agit en premier.",  // ScreenTimeoutHint
    L"Active et désactive l'effet DTS que SteelSeries GG installe dans Windows et, avec lui, l'icône de la station de base. GG peut rester fermé. Sans cet effet, seule l'icône change.",  // SurroundHint
    L"Profil surround",  // SurroundProfile
    L"Profil stéréo",  // StereoProfile
    L"Renforcement des basses",  // BassEnhancement
    L"Renforcement des dialogues",  // DialogueEnhancement
    L"Studio",  // OptStudio
    L"Cinéma",  // OptCinema
    L"Par défaut",  // OptDefault
    L"Petite pièce",  // OptSmallRoom
    L"Grande pièce",  // OptLargeRoom
    L"Expérimental, pas encore essayé sur un casque. Le profil surround concerne le son 5.1 et 7.1, le profil stéréo le son à deux canaux. Là où rien n'est sélectionné, le choix fait dans GG reste en place : OpenChatMix ne peut pas le lire.",  // DtsHint
};
static_assert(IsComplete(kFrench), "every Text needs a translation");

#include "i18n_tables.h"

// Spanish.
constexpr TextTable kSpanish = {
    L"Sin auriculares",  // NoHeadset
    L"Sin auriculares · solo atajos",  // NoHeadsetStatus
    L"Rueda: ChatMix",  // DialChatMix
    L"Rueda: volumen",  // DialVolume
    L"SteelSeries GG está abierto: ciérralo",  // GgRunning
    L"Juego",  // Game
    L"Chat",  // Chat
    L"Multimedia",  // Media
    L"Agregar",  // Add
    L"Las apps aparecen aquí en cuanto reproducen sonido. Puedes agregar otras a mano.",  // AppsEmpty
    L"cerrada",  // NotRunning
    L"Agregar app",  // AddApp
    L"Buscar apps",  // SearchApps
    L"Agregar a",  // AddTo
    L"Examinar .exe",  // BrowseExe
    L"Elige una app",  // BrowseTitle
    L"Aplicaciones",  // BrowseFilter
    L"No hay apps abiertas",  // NoRunningApps
    L"Sin resultados",  // NothingFound
    L"Configuración",  // Settings
    L"Atajos",  // Hotkeys
    L"Más juego",  // MoreGame
    L"Más chat",  // MoreChat
    L"Equilibrado",  // Balanced
    L"equilibrado",  // BalancedSuffix
    L"Sin asignar",  // NotAssigned
    L"Presiona teclas",  // PressKeys
    L"Haz clic en un atajo para cambiarlo. También vale una sola tecla, como la rueda de volumen de un teclado; en ese caso deja de llegar a las demás apps.",  // HotkeyHintIdle
    L"Esc para cancelar · Backspace para borrar",  // HotkeyHintRecording
    L"Los atajos en rojo ya los usa otra app",  // HotkeyTaken
    L"Define los atajos en Configuración",  // HotkeysInSettings
    L"General",  // General
    L"Idioma",  // LanguageLabel
    L"Iniciar con Windows",  // StartWithWindows
    L"Para los atajos",  // ShowPopup
    L"Salir de OpenChatMix",  // Quit
    L"Funciona con cualquier auricular o altavoz: el balance se aplica a la salida predeterminada y se controla con atajos o con la rueda del mouse. La rueda ChatMix y los ajustes propios funcionan en Arctis Nova Pro Wired y Wireless, Nova 7, 7X, 7 Gen 2, Nova Elite, Arctis 7+, Nova 5X y Arctis 7.",  // SupportFooter
    L"Abrir",  // TrayOpen
    L"Configuración",  // TraySettings
    L"Reconectar auriculares",  // TrayReconnect
    L"Salir",  // TrayExit
    L"Auriculares",  // HeadsetPage
    L"Ecualizador",  // Equalizer
    L"Personalizado",  // EqCustom
    L"Restablecer",  // EqReset
    L"Este preajuste está guardado en los auriculares. Elige Personalizado para editar la curva.",  // EqPresetActive
    L"Micrófono",  // Microphone
    L"Volumen del micro",  // MicVolume
    L"Retorno de voz",  // Sidetone
    L"Brillo del LED de silencio",  // MicLed
    L"Sonido",  // Sound
    L"Ganancia",  // Gain
    L"Limitador de volumen",  // VolumeLimiter
    L"Pantalla",  // Display
    L"Brillo",  // Brightness
    L"Atenuar pantalla tras",  // ScreenDim
    L"Energía",  // Power
    L"Apagado automático",  // AutoOff
    L"Inalámbrico",  // Wireless
    L"Modo de 2,4 GHz",  // WirelessMode
    L"Bluetooth",  // Bluetooth
    L"Encender con los auriculares",  // BluetoothPowerOn
    L"Bajar el juego en llamadas",  // BluetoothAutoMute
    L"Apagado",  // OptOff
    L"Bajo",  // OptLow
    L"Medio",  // OptMedium
    L"Alto",  // OptHigh
    L"Nunca",  // OptNever
    L"Silenciar",  // OptMute
    L"Velocidad",  // OptSpeed
    L"Alcance",  // OptRange
    L"min",  // MinutesShort
    L"ms",  // MillisecondsShort
    L"Batería",  // Battery
    L"cargando",  // Charging
    L"Auriculares apagados",  // HeadsetOff
    L"Avisar si SteelSeries GG está abierto",  // WarnGg
    L"SteelSeries GG está abierto",  // GgBalloonTitle
    L"Mientras está abierto, GG toma el control de tus auriculares. Ciérralo para usar OpenChatMix.",  // GgBalloonText
    L"Enrutamiento de audio",  // Routing
    L"Modo de dispositivos virtuales",  // RoutingMode
    L"Mezcla Juego y Chat desde dos dispositivos de audio virtuales en lugar de cambiar el volumen de las apps.",  // RoutingModeHint
    L"Dispositivo de Juego",  // RoutingGame
    L"Dispositivo de Chat",  // RoutingChat
    L"Salida",  // RoutingOutput
    L"Sin seleccionar",  // NotSelected
    L"Auriculares (automático)",  // AutomaticHeadset
    L"En ejecución",  // RoutingRunning
    L"Elige un dispositivo para Juego y otro para Chat, y una salida",  // RoutingNeedsDevices
    L"Cada canal necesita su propio dispositivo y ningún canal puede sonar en el de otro",  // RoutingSameDevice
    L"Un dispositivo seleccionado no está disponible",  // RoutingDeviceMissing
    L"Ocultar",  // Dismiss
    L"No hay dispositivos de reproducción",  // NoPlaybackDevices
    L"Guardar",  // EqSave
    L"Importar",  // EqImport
    L"Carpeta",  // EqFolder
    L"Mis preajustes",  // MyPresets
    L"Preajustes del ecualizador",  // PresetFilter
    L"Guardar preajuste del ecualizador",  // SavePresetTitle
    L"Importar preajuste del ecualizador",  // ImportPresetTitle
    L"Mi preajuste",  // DefaultPresetName
    L"Protector de pantalla",  // IdleScreen
    L"Animación",  // IdleAnimation
    L"Estrellas",  // IdleStars
    L"Reloj",  // IdleClock
    L"Juego de la vida",  // IdleLife
    L"Pantalla apagada",  // IdleBlank
    L"Imagen o GIF",  // IdleImage
    L"Iniciar tras",  // IdleDelay
    L"s",  // SecondsShort
    L"Archivo",  // IdleFile
    L"Elegir",  // IdleChoose
    L"Elige una imagen o un GIF",  // IdleImageTitle
    L"Imágenes",  // ImageFilter
    L"Aparece en la pantalla de los auriculares cuando no hay sonido, para evitar el quemado del OLED. El sonido o la rueda junto a la pantalla devuelven la vista habitual.",  // IdleHint
    L"Ahora en pantalla",  // IdleShowing
    L"Cambiar dispositivos con el modo",  // RoutingManage
    L"Activa los dispositivos de Juego y Chat y los deja como predeterminados de Windows mientras el modo funciona; los desactiva cuando se detiene o al salir de OpenChatMix.",  // RoutingManageHint
    L"Elige abajo dos cables de audio virtuales; los más comunes se detectan solos.",  // RoutingNoCables
    L"Windows no cambió los dispositivos",  // RoutingManageFailed
    L"Mezclador",  // Mixer
    L"Grupos",  // Groups
    L"Aún no hay apps",  // GroupEmpty
    L"Las apps de aquí siguen el lado Juego. Las que no están en ningún grupo también llegan aquí; las que quitas quedan fuera de ChatMix hasta que las agregues de nuevo.",  // GroupGameHint
    L"Las apps de aquí siguen el lado Chat del balance.",  // GroupChatHint
    L"Las apps de aquí ignoran ChatMix; su volumen lo ajusta el control Multimedia del mezclador.",  // GroupMediaHint
    L"Suena en",  // PlaysOn
    L"El ecualizador funciona en el modo de dispositivos virtuales, donde Juego y Chat pasan por OpenChatMix, y en el micrófono procesado.",  // EqNeedsRouting
    L"Configuración de audio",  // OpenAudioSettings
    L"Preajustes",  // Presets
    L"Banda",  // Band
    L"Pico",  // FilterPeak
    L"Shelf de graves",  // FilterLowShelf
    L"Shelf de agudos",  // FilterHighShelf
    L"Paso bajo",  // FilterLowPass
    L"Paso alto",  // FilterHighPass
    L"Notch",  // FilterNotch
    L"Frecuencia",  // Frequency
    L"Ganancia",  // Level
    L"Preamp",  // Preamp
    L"Tipo",  // FilterType
    L"OpenChatMix",  // PresetsBuiltin
    L"De SteelSeries GG",  // PresetsSonar
    L"Apariencia",  // Appearance
    L"Tema, color, fondo",  // AppearanceSummary
    L"Audio",  // AudioSection
    L"Grupos, dispositivos virtuales, atenuación",  // AudioSummary
    L"Notificaciones",  // Notifications
    L"Avisos, batería, SteelSeries GG",  // NotificationsSummary
    L"Perfiles de apps",  // Profiles
    L"Balance y ecualizadores que se aplican mientras una app está abierta",  // ProfilesSummary
    L"Tema",  // Theme
    L"Auto",  // ThemeAuto
    L"Claro",  // ThemeLight
    L"Oscuro",  // ThemeDark
    L"Contraste",  // Contrast
    L"Estándar",  // ContrastStandard
    L"Medio",  // ContrastMedium
    L"Alto",  // ContrastHigh
    L"Color",  // Color
    L"Color de énfasis de Windows",  // WindowsColor
    L"Color personalizado",  // CustomColor
    L"Tono",  // Hue
    L"Saturación",  // Saturation
    L"Escribe un código HEX, p. ej. #3B82F6",  // HexHint
    L"Color de Juego",  // GameColor
    L"Color de Chat",  // ChatColor
    L"A juego con el color de Juego",  // ChatColorAuto
    L"Los colores son siempre suaves y Chat mantiene un tono distinto al de Juego, para que ambos lados se distingan bien.",  // ColorsHint
    L"Fondo",  // Background
    L"Acrílico",  // Acrylic
    L"Mica",  // Mica
    L"Sólido",  // Solid
    L"Reducir animaciones",  // ReduceMotion
    L"Icono de la bandeja",  // TrayIcon
    L"Color",  // TrayColor
    L"Monocromo",  // TrayMono
    L"Grupo Multimedia",  // MediaGroupToggle
    L"Las apps de Multimedia ignoran ChatMix y tienen su propio volumen. En el modo de dispositivos virtuales, Multimedia necesita su propio dispositivo virtual.",  // MediaGroupHint
    L"Enviar apps a su dispositivo",  // AutoRoute
    L"Las apps de chat suenan en el dispositivo de Chat y las demás en el de Juego. Algunas apps solo cambian al reiniciarlas.",  // AutoRouteHint
    L"Bajar el juego durante el chat",  // Ducking
    L"Mientras hay sonido en el chat, el lado Juego baja de volumen.",  // DuckingHint
    L"Bajar en",  // DuckingAmount
    L"Para la rueda de los auriculares",  // DialPopup
    L"Muestra el balance al girar la rueda ChatMix de los auriculares.",  // DialPopupHint
    L"Alerta de batería baja",  // BatteryAlert
    L"Alertar al",  // BatteryThreshold
    L"Batería baja",  // BatteryLowTitle
    L"cárgala pronto",  // BatteryLowText
    L"Silenciar chat",  // MuteChat
    L"Chat silenciado",  // ChatMuted
    L"Chat con sonido",  // ChatUnmuted
    L"Agregar juego",  // AddGame
    L"Agrega una app o un juego: su balance y sus ecualizadores se aplican mientras está abierto y se deshacen al cerrarlo.",  // NoProfiles
    L"Balance",  // ProfileBalance
    L"Ecualizador de Juego",  // ProfileGameEq
    L"Ecualizador de los auriculares",  // ProfileHeadsetEq
    L"Sin cambios",  // Unchanged
    L"Quitar perfil",  // RemoveProfile
    L"Ecualizador",  // Equalizers
    L"Efectos",  // EqEffects
    L"Refuerzo de graves",  // BassBoost
    L"Refuerzo de agudos",  // TrebleBoost
    L"Claridad de voz",  // VoiceClarity
    L"Volumen inteligente",  // SmartVolume
    L"Iguala los momentos fuertes y los suaves.",  // SmartVolumeHint
    L"Apagado",  // EffectOff
    L"Bajo",  // SmartQuiet
    L"Equilibrado",  // SmartBalanced
    L"Alto",  // SmartLoud
    L"Agrega la pestaña Ecualizador: Juego, Chat y Multimedia se pueden ecualizar en el modo de dispositivos virtuales; el micrófono, siempre.",  // EqFeatureHint
    L"Administrar preajustes…",  // ManagePresets
    L"Preajustes de juegos",  // GamePresets
    L"Se aplican como curva personalizada. Si tenías una sin guardar, antes se conserva en Mis preajustes.",  // GamePresetsHint
    L"Copia de la curva personalizada",  // CurveBackup
    L"Actualizaciones",  // Updates
    L"Buscar actualizaciones",  // CheckUpdates
    L"Una vez al día, en las versiones publicadas del proyecto en GitHub. No se envía nada más.",  // CheckUpdatesHint
    L"Buscar ahora",  // UpdateCheckNow
    L"Buscando…",  // UpdateChecking
    L"Actualizado",  // UpdateCurrent
    L"Nueva versión",  // UpdateAvailable
    L"Instalar",  // UpdateInstall
    L"Descargando…",  // UpdateDownloading
    L"No se pudo actualizar",  // UpdateFailed
    L"No se pudo comprobar",  // UpdateCheckFailed
    L"Abrir página",  // UpdateOpenPage
    L"Hay una nueva versión lista para instalar en Configuración.",  // UpdateBalloonText
    L"Versión",  // VersionLabel
    L"Icono en equilibrio",  // TrayBalancedIcon
    L"atajos",  // HotkeysOnly
    L"Siguiente dispositivo de salida",  // NextOutput
    L"Dispositivo de salida",  // OutputDevice
    L"No hay otro dispositivo de salida",  // NoOtherOutput
    L"Rueda del mouse",  // WheelControl
    L"Mantén las teclas y gira la rueda: arriba para más chat, abajo para más juego. Haz clic con la rueda para centrar el balance. Solo se usa esta combinación exacta, así que el zoom con Ctrl o Ctrl + Alt y la rueda sigue funcionando.",  // WheelControlHint
    L"Micro",  // MicShort
    L"Supresión de ruido, compresor, ecualizador, plugins",  // MicSummary
    L"Procesar el micrófono",  // MicProcessing
    L"El micrófono procesado suena en un cable virtual. Elige el otro extremo, como CABLE Output, como micrófono en Discord, OBS o el juego.",  // MicProcessingHint
    L"Micrófono",  // MicInput
    L"Cable virtual",  // MicOutput
    L"Predeterminado de Windows",  // MicDefaultInput
    L"Automático (CABLE Input)",  // MicAutomaticCable
    L"No hay cable virtual para el micrófono. Instala VB-Audio Virtual Cable o elige un cable.",  // MicNoCable
    L"Mantener niveles",  // MicKeepLevels
    L"Windows y las apps de llamadas bajan por su cuenta el nivel del micrófono. Esto mantiene ambos extremos del cable al 100% y el micrófono al 100%, o al nivel que fijen sus atajos de volumen.",  // MicKeepLevelsHint
    L"Supresión de ruido",  // NoiseSuppressionLabel
    L"Estándar",  // NoiseStandard
    L"Fuerte",  // NoiseStrong
    L"Estándar elimina ventiladores, teclados y ruido ambiente; Fuerte además silencia el micrófono mientras no hablas.",  // NoiseHint
    L"Compresor",  // CompressorLabel
    L"Ligero",  // CompressorLight
    L"Medio",  // CompressorMedium
    L"Fuerte",  // CompressorStrong
    L"Sube la voz baja y baja la voz alta.",  // CompressorHint
    L"Ecualizador",  // MicEqualizer
    L"Plugins",  // Plugins
    L"Los efectos VST 2 y VST 3 se aplican después de los pasos integrados, de arriba abajo; haz clic en un plugin para abrir su ventana. Para suprimir ruido con IA, agrega DeepFilterNet-OpenChatMix.dll de las versiones de OpenChatMix en GitHub o, con una tarjeta NVIDIA RTX, NVAudioEffects.dll del paquete redistribuible Audio Effects de NVIDIA.",  // PluginsHint
    L"Agregar plugin",  // AddPlugin
    L"Elige un plugin",  // PluginTitle
    L"Plugins",  // PluginFilter
    L"no se pudo cargar",  // PluginNotLoaded
    L"Dispositivos de salida",  // OutputDevices
    L"Salidas y micrófonos: prioridad, cambio",  // DevicesSummary
    L"Cambiar al desconectarse un dispositivo",  // SwitchOnLoss
    L"El sonido pasa al primer dispositivo de la lista que siga conectado.",  // SwitchOnLossHint
    L"Volver a un dispositivo reconectado",  // ReturnToPreferred
    L"Cuando el primer dispositivo de la lista se conecta de nuevo, el sonido vuelve a él.",  // ReturnToPreferredHint
    L"Prioridad",  // Priority
    L"Los dispositivos desconectados y deshabilitados no aparecen aquí. Para administrar uno, actívalo antes en la configuración de sonido de Windows (Sistema → Sonido → Todos los dispositivos de sonido). Los cables virtuales no se incluyen. Haz clic en un dispositivo para usarlo ya; el atajo Siguiente dispositivo de salida sigue este orden.",  // PriorityHint
    L"agrega",  // AddsLatency
    L"Idioma, inicio con Windows, copia de seguridad, registro, salir",  // GeneralSummary
    L"Orden de procesamiento",  // ProcessingOrder
    L"Arrastra los pasos para cambiar el orden en que el micrófono pasa por ellos.",  // ProcessingOrderHint
    L"Escuchar el micrófono",  // MicMonitor
    L"Reproduce el micrófono procesado en tus auriculares para probar ajustes y plugins. Los demás solo lo oyen a través del cable.",  // MicMonitorHint
    L"Solo se muestran los dispositivos conectados; los cables virtuales están ocultos. Para usar un dispositivo deshabilitado, actívalo en la configuración de sonido de Windows.",  // HiddenDevicesHint
    L"Solo se muestran los dispositivos conectados. Para usar uno deshabilitado, actívalo en la configuración de sonido de Windows.",  // DisabledDevicesHint
    L"Colores",  // TrayIconColors
    L"Los cambios son inmediatos, sin movimiento; el desplazamiento conserva un breve deslizamiento.",  // ReduceMotionHint
    L"Nivel",  // MicLevel
    L"La voz suena bien con picos de unos −12 dB; mantenlos por debajo de 0 dB o habrá distorsión.",  // MicLevelHint
    L"copia",  // CopySuffix
    L"Nunca cambiar a",  // NeverSwitchTo
    L"El cambio tras una desconexión y el atajo Siguiente dispositivo de salida se saltan estos dispositivos. Aún puedes usar uno haciendo clic en él.",  // NeverSwitchToHint
    L"Todos los dispositivos conectados están en Nunca cambiar a.",  // AllOutputsExcluded
    L"Con el balance en el centro, el icono muestra la carga de los auriculares, con un rayo mientras se cargan. Si los auriculares no informan de la batería, se mantienen las barras.",  // TrayBatteryHint
    L"Te presentamos OpenChatMix",  // TourWelcomeTitle
    L"Equilibra juego y chat con un solo control, en cualquier auricular o altavoz.",  // TourWelcomeText
    L"Ctrl + Alt + ← / → mueven el balance y Ctrl + Alt + ↓ lo centra. Cámbialos en Configuración → Atajos.",  // TourHotkeys
    L"En auriculares SteelSeries con rueda ChatMix, la rueda también funciona.",  // TourDial
    L"Haz clic en el icono de la bandeja para abrir este panel; el icono muestra el balance.",  // TourTray
    L"Apps en grupos",  // TourGroupsTitle
    L"ChatMix baja uno de los lados: Juego o Chat.",  // TourGroupsText
    L"Las apps siguen a Juego salvo que las pongas en otro grupo.",  // TourGroupsGame
    L"Discord y el chat de grupo de Xbox empiezan en Chat.",  // TourGroupsChat
    L"Abre un grupo en la página Mezclador para agregar una app; el icono de la papelera la quita.",  // TourGroupsAdd
    L"Extras cuando los necesites",  // TourExtrasTitle
    L"OpenChatMix se mantiene ligero: los extras están desactivados hasta que los actives y solo entonces usan memoria.",  // TourExtrasText
    L"El grupo Multimedia y el ecualizador están desactivados. Actívalos en Configuración → Audio.",  // TourExtrasEq
    L"El modo de dispositivos virtuales da a Juego y Chat sus propios dispositivos, para transmisiones y grabaciones.",  // TourExtrasRouting
    L"La cadena del micrófono agrega supresión de ruido, un ecualizador y plugins VST.",  // TourExtrasMic
    L"Hazlo tuyo",  // TourYoursTitle
    L"Algunos sitios que vale la pena ver.",  // TourYoursText
    L"Configuración → Apariencia: tema, colores y lo que muestra el icono de la bandeja con el balance en el centro, como la batería.",  // TourYoursLook
    L"Los auriculares SteelSeries tienen una pestaña Auriculares con sus propios ajustes, del ecualizador al micrófono.",  // TourYoursHeadset
    L"OpenChatMix se inicia con Windows. Cámbialo, o abre de nuevo este recorrido, en Configuración → General.",  // TourYoursStart
    L"Omitir",  // TourSkip
    L"Atrás",  // TourBack
    L"Siguiente",  // TourNext
    L"Empezar",  // TourDone
    L"Ver el recorrido",  // TourShow
    L"Un vistazo a lo que puede hacer OpenChatMix",  // TourShowHint
    L"Atrás",  // TipBack
    L"Mantener el panel abierto",  // TipPin
    L"Permitir que el panel se oculte",  // TipUnpin
    L"Banda anterior",  // TipPreviousBand
    L"Banda siguiente",  // TipNextBand
    L"Quitar el plugin",  // TipRemovePlugin
    L"Quitar del grupo; la app vuelve a seguir a Juego",  // TipRemoveFromGroup
    L"Nunca cambiar a este dispositivo automáticamente",  // TipNeverSwitch
    L"Volver a cambiar a este dispositivo",  // TipSwitchAgain
    L"Cambiar nombre",  // TipRename
    L"Crear una copia",  // TipCopy
    L"Eliminar (a la Papelera de reciclaje)",  // TipDelete
    L"Barras",  // TipMarkBars
    L"Cuadrado",  // TipMarkSquare
    L"Anillo",  // TipMarkRing
    L"Signo igual",  // TipMarkEquals
    L"Batería de los auriculares",  // TipMarkBattery
    L"Igual que la salida",  // SameAsOutput
    L"Ninguno · Multimedia suena con Juego",  // RoutingMediaNone
    L"Dispositivo virtual",  // RoutingDevice
    L"Suena en",  // RoutingPlaysOn
    L"Dispositivo de Multimedia",  // RoutingMediaDevice
    L"Las apps que no están en Chat, Multimedia ni Aux suenan en este dispositivo. Mientras el modo funciona es la salida predeterminada, así que el control de la barra de tareas y las teclas de volumen lo ajustan junto con los canales que suenan con él.",  // RoutingGameHint
    L"Las apps del grupo Chat suenan en este dispositivo. Mientras el modo funciona es el dispositivo de comunicación predeterminado, así que las llamadas también llegan aquí. ChatMix lo equilibra con Juego.",  // RoutingChatHint
    L"Multimedia usa su propio cable virtual, por ejemplo un tercer VB-Audio o Virtual Audio Cable; la elección es tuya. ChatMix no cambia su volumen: se ajusta en Windows. No elijas el cable en el que suena tu micrófono. Sin cable, Multimedia suena con Juego.",  // RoutingMediaHint
    L"Salida de línea",  // LineOut
    L"Modo de salida de línea",  // LineOutMode
    L"Altavoces",  // OptSpeakers
    L"Streaming",  // OptStreaming
    L"Stream: sonido principal",  // StreamMain
    L"Stream: entrada aux",  // StreamAux
    L"Stream: micrófono",  // StreamMic
    L"Activar/desactivar protector",  // StartScreensaver
    L"Sin protector de pantalla",  // ScreensaverOffTitle
    L"Elige uno en la pestaña Auriculares",  // ScreensaverOffText
    L"Silenciar juego",  // MuteGame
    L"Juego silenciado",  // GameMuted
    L"Juego con sonido",  // GameUnmuted
    L"Solo aparecen cables de audio virtuales: un canal suena desde un cable, nunca desde unos auriculares o altavoces. Para usar un cable deshabilitado, actívalo en la configuración de sonido de Windows.",  // ChannelDevicesHint
    L"Ecualizador de Chat",  // ProfileChatEq
    L"Ecualizador de Multimedia",  // ProfileMediaEq
    L"Probar en los auriculares",  // IdleTest
    L"Lo muestra unos segundos",  // IdleTestHint
    L"Probar",  // IdleTestButton
    L"Silenciar multimedia",  // MuteMedia
    L"Multimedia silenciado",  // MediaMuted
    L"Multimedia con sonido",  // MediaUnmuted
    L"Cede el paso mientras estas apps de SteelSeries GG muestran algo en la pantalla: ",  // IdleGgApps
    L"Icono de Bluetooth",  // IdleBluetoothIcon
    L"Aparece en el protector de pantalla mientras el Bluetooth de la estación base está encendido: fijo con un dispositivo conectado, parpadeo lento mientras espera uno y rápido mientras se empareja.",  // IdleBluetoothIconHint
    L"Superior izquierda",  // CornerTopLeft
    L"Superior derecha",  // CornerTopRight
    L"Inferior izquierda",  // CornerBottomLeft
    L"Inferior derecha",  // CornerBottomRight
    L"Complementos externos",  // AddOns
    L"Programas GameSense en la pantalla de los auriculares sin GG",  // AddOnsSummary
    L"Los programas creados para SteelSeries GameSense pueden mostrar mensajes y más en la pantalla de los auriculares a través de OpenChatMix mientras SteelSeries GG está cerrado. OpenChatMix no incluye estos programas: agregas uno que ya tengas eligiendo su archivo, y OpenChatMix lo inicia y muestra lo que envía.",  // AddOnsHint
    L"SteelSeries GG está abierto, así que él mismo muestra estos programas. Los complementos se inician cuando GG se cierra desde su icono de la bandeja.",  // AddOnsGgHint
    L"Los complementos necesitan auriculares con pantalla, como los Arctis Nova Pro.",  // AddOnsNoDisplayHint
    L"Archivo no encontrado",  // AddOnMissing
    L"En ejecución",  // AddOnRunning
    L"Espera a que se cierre GG",  // AddOnsWaitGg
    L"Necesita auriculares con pantalla",  // AddOnsNoDisplay
    L"Detenido",  // AddOnNotRunning
    L"Iniciar con OpenChatMix",  // AddOnEnabled
    L"Funciona mientras SteelSeries GG está cerrado y se detiene cuando se abre GG.",  // AddOnEnabledHint
    L"Muestra las pantallas que el programa define para dispositivos SteelSeries.",  // AddOnGenericHint
    L"Quitar complemento",  // AddOnRemove
    L"Elige un programa GameSense",  // AddOnBrowseTitle
    L"Micro silenciado",  // CardMuted
    L"Te uniste",  // CardSelfJoined
    L"Saliste",  // CardSelfLeft
    L"Se une al canal",  // CardJoins
    L"Sale del canal",  // CardLeaves
    L"Eventos",  // AddOnEvents
    L"Lo que cada evento de Discord muestra en la pantalla de los auriculares, como en SteelSeries GG.",  // AddOnEventsHint
    L"Mensaje",  // EventMessage
    L"Alguien habla",  // EventVoiceActivity
    L"Tú hablas",  // EventYourVoice
    L"Tu micro silenciado",  // EventMuted
    L"Alguien se une a tu canal",  // EventUserJoined
    L"Alguien sale de tu canal",  // EventUserLeft
    L"Te unes a un canal",  // EventYouJoined
    L"Sales del canal",  // EventYouLeft
    L"Mostrar en la pantalla",  // AddOnShowEvent
    L"Repetir",  // AddOnRepeat
    L"Una vez",  // RepeatOnce
    L"Varias veces",  // RepeatTimes
    L"Mientras dure",  // RepeatWhileOn
    L"Las vistas de abajo se muestran por turnos y luego vuelve la pantalla habitual.",  // RepeatHint
    L"Las vistas de abajo se muestran por turnos mientras dure el evento.",  // RepeatWhileOnHint
    L"Veces",  // AddOnTimes
    L"Vistas",  // AddOnDisplays
    L"Se muestran una tras otra, cada una con su duración. Arrastra una para moverla.",  // AddOnDisplaysHint
    L"Vista",  // AddOnDisplay
    L"Agregar una vista",  // AddOnAddDisplay
    L"Mostrar en los auriculares",  // AddOnPreview
    L"Se muestra mientras los complementos funcionan, con nombres y textos de ejemplo.",  // AddOnPreviewHint
    L"Restablecer",  // AddOnReset
    L"Muestra",  // AddOnDisplayKind
    L"Texto",  // AddOnKindText
    L"Imagen",  // AddOnKindImage
    L"Duración",  // AddOnLength
    L"Icono",  // AddOnIcon
    L"Textos",  // AddOnWords
    L"El encabezado va en negrita junto al icono, con el texto debajo. Agrega un campo y el evento lo rellena.",  // AddOnFieldsHint
    L"Encabezado",  // AddOnHeading
    L"Texto",  // AddOnText
    L"Título",  // FieldTitle
    L"Mensaje",  // FieldMessage
    L"Usuario",  // FieldUser
    L"Canal",  // FieldChannel
    L"Archivo de imagen",  // AddOnImageFile
    L"Una imagen o un GIF, en blanco y negro y a pantalla completa.",  // AddOnImageHint
    L"Quitar vista",  // AddOnRemoveDisplay
    L"Alex (#general)",  // PreviewTitle
    L"Así se ve un mensaje en la pantalla.",  // PreviewMessage
    L"Alex",  // PreviewUser
    L"General",  // PreviewChannel
    L"Visualizador",  // Visualizer
    L"Mostrar mientras algo suena",  // VisualizerShow
    L"Barras que siguen el sonido llenan toda la pantalla de los auriculares, como un ecualizador. Al girar la rueda aparece un momento la pantalla habitual; las pantallas de los complementos, como los mensajes de Discord, se muestran encima.",  // VisualizerHint
    L"Mostrar con",  // VisualizerFor
    L"Música y video",  // VisualizerMedia
    L"Cualquier sonido",  // VisualizerSound
    L"Mientras una app indica a Windows que está reproduciendo, como se ve en los controles multimedia de Windows: reproductores, YouTube en el navegador y similares. Las barras siguen solo a esa app, sin Discord ni el juego.",  // VisualizerMediaHint
    L"Siempre que suene algo en los auriculares, también juegos y llamadas.",  // VisualizerSoundHint
    L"2,4 GHz",  // Link24Ghz
    L"3,5 mm",  // LinkJack
    L"Color de la batería",  // BatteryColor
    L"Tema",  // BatteryByTheme
    L"Carga",  // BatteryByCharge
    L"La batería toma el color de énfasis del tema.",  // BatteryThemeHint
    L"De verde cuando está llena a rojo cuando está vacía.",  // BatteryChargeHint
    L"Copia de seguridad",  // SettingsBackup
    L"Exportar",  // SettingsExport
    L"Importar",  // SettingsImport
    L"Configuración, preajustes y plugins en un solo archivo ZIP. Al importar, OpenChatMix se reinicia y guarda los actuales en Backups.",  // SettingsTransferHint
    L"Exportar configuración",  // SettingsExportTitle
    L"Importar configuración",  // SettingsImportTitle
    L"Configuración de OpenChatMix",  // SettingsFilter
    L"Guardado:",  // SettingsExported
    L"No se pudo guardar el archivo.",  // SettingsExportFailed
    L"Este archivo no contiene configuración de OpenChatMix.",  // SettingsImportFailed
    L"Siguiente micrófono",  // NextMicrophone
    L"No hay otro micrófono",  // NoOtherMicrophone
    L"Micrófono sin procesar",  // MicProcessingOff
    L"Experimental en estos auriculares: si el sonido no cambia, repórtalo en GitHub.",  // EqExperimental
    L"Reducción máxima de ruido",  // DeepFilterReduction
    L"Los valores bajos dejan algo del ambiente, lo que suena más natural; Sin límite elimina todo el ruido posible. DeepFilterNet agrega unos 30 ms.",  // DeepFilterReductionHint
    L"Sin límite",  // DeepFilterUnlimited
    L"Posfiltro",  // DeepFilterPostFilter
    L"Elimina un poco más del ruido que queda entre palabras; la voz puede sonar algo más fina.",  // DeepFilterPostFilterHint
    L"Predeterminado de Windows",  // WindowsDefaultOutput
    L"Cada grupo puede sonar en su propio dispositivo sin cables virtuales, por ejemplo Juego y Chat en los auriculares y Multimedia en los altavoces. Windows envía allí las apps del grupo y ChatMix sigue equilibrando Juego y Chat.",  // GroupOutputsHint
    L"Los efectos VST 2 y VST 3 se aplican en este canal antes de su volumen, de arriba abajo; haz clic en un plugin para abrir su ventana.",  // ChannelPluginsHint
    L"Para quitar el ruido de las voces de los demás, agrega DeepFilterNet-OpenChatMix.dll de las versiones de OpenChatMix en GitHub.",  // ChatPluginsHint
    L"Latencia de los plugins",  // PluginsLatency
    L"Los valores bajos dejan algo del ambiente, lo que suena más natural; Sin límite elimina todo el ruido posible. En un canal, DeepFilterNet filtra la mezcla de ambos lados y agrega unos 40 ms.",  // DeepFilterChannelHint
    L"Retorno de voz, micro de brazo",  // SidetoneBoomMic
    L"Retorno de voz, micro integrado",  // SidetoneOnEarMic
    L"Control de ruido",  // NoiseControl
    L"Nivel de cancelación de ruido",  // NoiseCancellingLevel
    L"Nivel de transparencia",  // TransparencyLevel
    L"Pantalla de inicio",  // HomeScreen
    L"Transparencia",  // OptTransparency
    L"ANC",  // OptNoiseCancelling
    L"Detallada",  // OptDetailed
    L"Simple",  // OptSimple
    L"Los ajustes de estos auriculares son experimentales: siguen una descripción de su protocolo y aún no se han confirmado en ellos. Si alguno no se aplica, repórtalo en GitHub.",  // HeadsetExperimental
    L"Modo",  // NoiseMode
    L"Diagnóstico",  // LogSection
    L"Guardar un registro",  // LogEnabled
    L"OpenChatMix.log registra lo que comunican los auriculares y cualquier error, para reportar problemas en GitHub. Puede contener nombres de dispositivos y apps; desactívalo cuando termines.",  // LogHint
    L"Abrir la carpeta del registro",  // LogFolder
    L"Para la rueda en modo de volumen",  // VolumePopup
    L"Muestra el volumen de los auriculares al girar la rueda del GameDAC o de la estación base.",  // VolumePopupHint
    L"Volumen de los auriculares",  // HeadsetVolume
    L"repuesto",  // SpareBattery
    L"Efecto",  // NvidiaAfxEffect
    L"Ruido",  // NvidiaAfxNoise
    L"Eco de sala",  // NvidiaAfxEcho
    L"Ambos",  // NvidiaAfxBoth
    L"Intensidad",  // NvidiaAfxIntensity
    L"Los valores bajos dejan más del sonido original.",  // NvidiaAfxIntensityHint
    L"Cargando el modelo en la tarjeta gráfica…",  // NvidiaAfxLoading
    L"Funciona en la tarjeta gráfica NVIDIA.",  // NvidiaAfxReady
    L"El modelo no se cargó, así que el sonido pasa sin cambios. Instala el paquete redistribuible Audio Effects de NVIDIA para esta tarjeta gráfica; con el registro activado, ahí se indica el motivo.",  // NvidiaAfxFailed
    L"Mostrar avisos",  // ShowPopups
    L"El balance, el volumen y avisos breves en una esquina de la pantalla.",  // ShowPopupsHint
    L"Esquina de la pantalla",  // PopupCorner
    L"Para la rueda en modo ChatMix",  // KnobPopup
    L"Muestra el balance al girar la rueda del GameDAC o de la estación base.",  // KnobPopupHint
    L"Se muestra aunque los avisos estén desactivados.",  // BatteryAlertHint
    L"Para este juego",  // PresetsForGame
    L"Escribe para buscar…",  // MenuSearchHint
    L"Sin resultados",  // MenuNoMatches
    L"Se guarda en",  // EqSavingIn
    L"Listo",  // EqSaved
    L"Cancelación de ruido activada",  // NoiseCancellingOn
    L"Transparencia activada",  // TransparencyOn
    L"Control de ruido desactivado",  // NoiseControlOff
    L"Para el control de ruido",  // NoisePopup
    L"Muestra el modo cuando cambia con el botón de los auriculares.",  // NoisePopupHint
    L"Control de ruido en la pantalla de la estación base",  // NoiseScreen
    L"Muestra allí un momento el nuevo modo cuando cambia con el botón de los auriculares, mientras SteelSeries GG está cerrado.",  // NoiseScreenHint
    L"Para el sonido por Bluetooth, como el de un teléfono.",  // BluetoothEqHint
    L"Tu voz en el micrófono de los auriculares, ajustada en los propios auriculares: sin cable virtual ni latencia adicional.",  // MicEqHint
    L"Dejar fuera de ChatMix: la app conserva su propio volumen",  // TipLeaveOutOfChatMix
    L"fuera de ChatMix",  // OutOfChatMix
    L"Aux",  // Aux
    L"Las apps de aquí ignoran ChatMix; su volumen lo ajusta el control Aux del mezclador.",  // GroupAuxHint
    L"Grupo Aux",  // AuxGroupToggle
    L"Un segundo grupo como Multimedia, igual que Aux en SteelSeries Sonar: sus apps ignoran ChatMix y tienen su propio volumen. En el modo de dispositivos virtuales, Aux necesita su propio dispositivo virtual.",  // AuxGroupHint
    L"Ninguno · Aux suena con Juego",  // RoutingAuxNone
    L"Dispositivo de Aux",  // RoutingAuxDevice
    L"Aux usa su propio cable virtual, distinto del de Multimedia; la elección es tuya. ChatMix no cambia su volumen: se ajusta en Windows. No elijas el cable en el que suena tu micrófono. Sin cable, Aux suena con Juego.",  // RoutingAuxHint
    L"Ecualizador de Aux",  // ProfileAuxEq
    L"Silenciar aux",  // MuteAux
    L"Aux silenciado",  // AuxMuted
    L"Aux con sonido",  // AuxUnmuted
    L"Guardar la configuración junto a la app",  // PortableMode
    L"Modo portátil: la configuración, los preajustes y el estado de los plugins se guardan en la carpeta de OpenChatMix.exe en lugar de %APPDATA%, así que viajan con ella. Al cambiarlo, se mueven y OpenChatMix se reinicia.",  // PortableModeHint
    L"No se pudo mover la configuración. Puede que la carpeta de la app sea de solo lectura, como Archivos de programa; mueve OpenChatMix.exe a una carpeta en la que puedas escribir.",  // PortableFailed
    L"Dispositivo de los auriculares",  // RoutingOwnDevice
    L"Estos auriculares tienen sus propios dispositivos de Juego y Chat, así que aquí el dispositivo virtual es opcional. Sin él, el canal suena directamente en los auriculares, sin ecualizador ni plugins.",  // RoutingOwnDeviceHint
    L"El ecualizador funciona en los canales que tienen un dispositivo virtual y en el micrófono procesado.",  // EqNeedsDevice
    L"Iluminación",  // Lighting
    L"Luces de los auriculares",  // EarcupLights
    L"Auricular izquierdo",  // LeftEarcup
    L"Auricular derecho",  // RightEarcup
    L"Micro activo",  // MicUnmutedLed
    L"Micro silenciado",  // MicMutedLed
    L"Guardado para",  // SoundDeviceLabel
    L"Cada auricular y cada altavoz conserva sus propios ecualizadores y plugins; si se usa por primera vez, empieza sin ellos.",  // OutputSoundHint
    L"Cada micrófono conserva su propio procesamiento: supresión de ruido, ecualizador, compresor y plugins.",  // MicSoundHint
    L"Dispositivos",  // DevicesTitle
    L"Micrófonos",  // MicrophonesTab
    L"Cambiar al desconectarse un micrófono",  // MicSwitchOnLoss
    L"Se usa el primer micrófono de la lista que siga conectado.",  // MicSwitchOnLossHint
    L"Volver a un micrófono reconectado",  // MicReturnToPreferred
    L"Cuando el primer micrófono de la lista se conecta de nuevo, vuelve a usarse.",  // MicReturnToPreferredHint
    L"Los micrófonos desconectados y deshabilitados no aparecen aquí; los cables virtuales no se incluyen. El micrófono al que cambias pasa a ser el predeterminado de Windows, salvo que el predeterminado sea un cable virtual, y también la entrada del procesamiento del micrófono si allí hay uno elegido. Haz clic en un micrófono para usarlo ya; el atajo Siguiente micrófono sigue este orden.",  // MicPriorityHint
    L"El cambio tras una desconexión y el atajo Siguiente micrófono se saltan estos micrófonos. Aún puedes usar uno haciendo clic en él.",  // MicNeverSwitchToHint
    L"Todos los micrófonos conectados están en Nunca cambiar a.",  // AllMicsExcluded
    L"No se encontraron micrófonos",  // NoMicrophones
    L"Permitir que el PC se suspenda",  // AllowSleep
    L"Windows no se suspende mientras hay un flujo de audio abierto, y el modo de dispositivos virtuales y el procesamiento del micrófono mantienen los suyos abiertos. Con esto activado, los cierran un minuto después de que ninguna app suene en los dispositivos virtuales ni grabe del cable, y los abren de nuevo cuando alguna lo hace; el comienzo de un sonido puede quedar cortado.",  // AllowSleepHint
    L"En pausa: ninguna app suena en los dispositivos virtuales",  // RoutingPaused
    L"En pausa: ninguna app graba del cable",  // MicPaused
    L"Dispositivo",  // ProfileDevice
    L"Todos los dispositivos",  // AllDevices
    L"Para todos los auriculares y altavoces que no tienen ajustes propios en este perfil.",  // ProfileAllDevicesHint
    L"Usa los ajustes de todos los dispositivos hasta que cambies algo abajo.",  // ProfileInheritsHint
    L"Se aplican mientras usas este dispositivo: si cambias a otro durante el juego, se aplican sus preajustes.",  // ProfileOwnHint
    L"Usar los ajustes de todos los dispositivos",  // ProfileUseAllDevices
    L"Luz de silencio",  // MuteLightStyle
    L"Fija",  // OptSteady
    L"Respiración",  // OptBreathing
    L"Experimental, según la propia descripción de SteelSeries y aún sin probar en unos auriculares: empieza con el volumen bajo. Solo funciona con OpenChatMix abierto, que lo vuelve a aplicar cada vez que los auriculares se conectan o se encienden.",  // EqChipHint
    L"Detección en el oído",  // InEarDetection
    L"Sonido envolvente",  // SurroundSound
    L"estuche",  // CaseBattery
    L"Preajuste del ecualizador",  // EqualizerPreset
    L"Igual que el predeterminado de Windows",  // SameAsWindowsDefault
    L"Suena donde suene la salida. Desactívalo para dar al canal sus propios dispositivos, en el orden que elijas.",  // ChannelFollowHint
    L"Suena en el dispositivo predeterminado de Windows. Desactívalo para dar al grupo sus propios dispositivos, en el orden que elijas.",  // GroupFollowHint
    L"Suena en el primer dispositivo de aquí que esté conectado y encendido, y pasa al siguiente cuando ese se desconecta o sus auriculares se apagan. Haz clic en un dispositivo para ponerlo primero o arrástralo a otro lugar. Los dispositivos no conectados no se muestran.",  // ChannelPriorityHint
    L"Todos los dispositivos conectados están en Nunca suena en.",  // AllChannelDevicesExcluded
    L"Nunca suena en",  // NeverPlaysOn
    L"Estos dispositivos se omiten. Si no queda ningún otro de la lista, el canal suena en la salida.",  // ChannelExcludedHint
    L"Estos dispositivos se omiten. Si no queda ningún otro de la lista, el grupo suena en el dispositivo predeterminado de Windows.",  // GroupExcludedHint
    L"Nunca reproducir aquí",  // TipNeverPlayHere
    L"Volver a reproducir aquí",  // TipPlayHereAgain
    L"Parpadeo de la luz del receptor USB con los auriculares apagados",  // DongleLightBlink
    L"Mientras funciona un complemento con pantalla propia, se muestra esa pantalla en lugar de la animación.",  // IdleAddOnHint
    L"Cargando…",  // AddOnLoading
    L"Buscando…",  // AddOnSearching
    L"El complemento no respondió.",  // AddOnNoAnswer
    L"Mantener aunque haya sonido",  // IdleWhileSound
    L"El sonido no impide el protector de pantalla. Si el visualizador está activado, sigue teniendo prioridad mientras algo suena.",  // IdleWhileSoundHint
    L"Aparece en la pantalla de los auriculares aunque haya sonido, para evitar el quemado del OLED. La rueda junto a la pantalla o un cambio en OpenChatMix devuelven la vista habitual hasta que vuelva a pasar el tiempo de espera.",  // IdleHintWhileSound
    L"Botón, una pulsación",  // NoiseButton
    L"Activar/desactivar ANC",  // NoiseButtonHeadset
    L"Activar/desactivar transparencia",  // NoiseButtonTransparency
    L"Nada",  // NoiseButtonNothing
    L"Experimental, y solo mientras OpenChatMix está abierto: cuando una pulsación activa el ANC, cambia el modo justo después, así que el ANC se activa igualmente un momento. Con el ANC activado, una pulsación lo sigue desactivando, porque los auriculares lo comunican igual que el menú de la estación base. La doble pulsación y el menú funcionan como antes.",  // NoiseButtonHint
    L"Subir juego",  // GameLouder
    L"Bajar juego",  // GameQuieter
    L"Subir chat",  // ChatLouder
    L"Bajar chat",  // ChatQuieter
    L"Subir multimedia",  // MediaLouder
    L"Bajar multimedia",  // MediaQuieter
    L"Subir aux",  // AuxLouder
    L"Bajar aux",  // AuxQuieter
    L"Volumen",  // VolumeHotkeys
    L"Cada pulsación cambia el volumen un 5%. Multimedia y Aux aparecen mientras su grupo está activado.",  // VolumeHotkeysHint
    L"Subir micrófono",  // MicLouder
    L"Bajar micrófono",  // MicQuieter
    L"Icono del panel",  // PanelIcon
    L"Igual que el icono de la bandeja",  // PanelIconLikeTray
    L"Con el balance en el centro, el icono de la parte superior del panel usa el símbolo del icono de la bandeja. Desactívalo para elegir otro.",  // PanelIconLikeTrayHint
    L"Android",  // BatteryAndroid
    L"Como en Android: verde mientras se carga, rojo con un 20% o menos.",  // PanelBatteryAndroidHint
    L"Con el color de batería elegido arriba, el verde más suave del tema mientras se carga y rojo con un 20% o menos.",  // PanelBatteryThemeHint
    L"La rueda ChatMix ajusta el balance en estos auriculares. Las apps de chat suenan en su dispositivo de Chat y las demás en el de Juego. Si prefieres el balance en OpenChatMix, actívalo en Configuración → Audio.",  // BalanceOnHeadset
    L"Abrir en una ventana",  // TipOpenWindow
    L"Volver al panel",  // TipDockPanel
    L"Minimizar",  // TipMinimize
    L"Maximizar",  // TipMaximize
    L"Restaurar",  // TipRestore
    L"Cerrar",  // TipClose
    L"Abrir el panel",  // TrayOpenPanel
    L"Abrir desde la bandeja",  // OpenFromTray
    L"Último usado",  // OpenLast
    L"Panel",  // OpenPanel
    L"Ventana",  // OpenWindow
    L"Se abre al hacer clic en el icono de la bandeja. La otra opción está en el menú de la bandeja y en un botón de la parte superior.",  // OpenFromTrayHint
    L"Balance en OpenChatMix",  // BalanceInApp
    L"OpenChatMix no puede leer la rueda ChatMix de estos auriculares. Con esto activado, su control deslizante y sus atajos equilibran Juego y Chat como en otros auriculares; deja la rueda en el centro.",  // BalanceInAppHint
    L"Apoyar en Ko-fi",  // SupportKofi
    L"Bandas",  // EqBands
    L"Básico",  // SectionBasics
    L"Ayuda",  // SectionHelp
    L"Estilo",  // SectionStyle
    L"Acciones",  // SectionActions
    L"Avisos",  // SectionPopups
    L"Escucha",  // SectionListening
    L"Procesamiento",  // SectionProcessing
    L"Complemento",  // AddOnSection
    L"Elige qué se muestra aquí",  // MixerCardsTip
    L"No hay nada elegido para esta columna.",  // MixerCardsEmpty
    L"Mostrar en la bandeja",  // TrayIconShown
    L"Sin el icono, OpenChatMix sigue funcionando, con atajos y avisos incluidos: inícialo de nuevo para abrirlo.",  // TrayIconShownHint
    L"Acciones rápidas",  // QuickActions
    L"Tarjetas",  // MixerCardsSection
    L"Encendido",  // OptOn
    L"Acciones rápidas en el Mezclador",  // MixerColumn
    L"En una ventana ancha: interruptores de la configuración, el micrófono y los dispositivos junto a ChatMix y los grupos.",  // MixerColumnHint
    L"Tiempo de espera de pantalla",  // ScreenTimeout
    L"Tras el tiempo de espera",  // ScreenTimeoutMode
    L"Atenuar",  // OptDim
    L"Sonido de app",  // SectionAppSound
    L"Agregar el sonido de una app",  // MicAppSound
    L"Los demás oyen la app junto con tu voz; los efectos del micrófono no la alteran. Desactiva la supresión de ruido en Discord o tomará la música por ruido.",  // MicAppSoundHint
    L"App",  // MicAppSource
    L"Volumen para los demás",  // MicAppLevel
    L"Más bajo mientras hablo",  // MicAppDuck
    L"Sonido de app en el micrófono",  // MicAppToggle
    L"Windows no puede grabar una sola app aquí: hace falta Windows 10 versión 2004 o posterior.",  // MicAppUnavailable
    L"Aparece en la pantalla de los auriculares cuando no hay sonido, para evitar el quemado del OLED. El sonido o un cambio en OpenChatMix devuelven la vista habitual; la rueda no.",  // IdleHintSilentKnob
    L"Aparece en la pantalla de los auriculares aunque haya sonido, para evitar el quemado del OLED. Un cambio en OpenChatMix o el atajo del protector de pantalla devuelven la vista habitual hasta que vuelva a pasar el tiempo de espera; la rueda no.",  // IdleHintWhileSoundSilentKnob
    L"Mientras la imagen cambia rápido, como con “Estrellas” o un GIF rápido, la estación base no responde a su propia rueda ni a sus botones. Los de los auriculares siguen funcionando.",  // IdleFastHint
    L"Barras que siguen el sonido llenan toda la pantalla de los auriculares, como un ecualizador. Mientras tanto, la estación base no responde a su propia rueda ni a sus botones; los de los auriculares siguen funcionando. Las pantallas de los complementos, como los mensajes de Discord, se muestran encima.",  // VisualizerHintSilentKnob
    L"Es el tiempo de espera propio de la estación base y el sonido no lo detiene. Mientras se muestra el protector de pantalla de OpenChatMix, la estación base no inicia el suyo. Si “Iniciar tras” es mayor que “Tiempo de espera de pantalla”, la estación base actúa primero.",  // ScreenTimeoutHint
    L"Activa y desactiva el efecto DTS que SteelSeries GG instala en Windows y, con él, el icono de la estación base. GG puede estar cerrado. Sin ese efecto solo cambia el icono.",  // SurroundHint
    L"Perfil envolvente",  // SurroundProfile
    L"Perfil estéreo",  // StereoProfile
    L"Mejora de graves",  // BassEnhancement
    L"Mejora de diálogos",  // DialogueEnhancement
    L"Estudio",  // OptStudio
    L"Cine",  // OptCinema
    L"Predeterminado",  // OptDefault
    L"Sala pequeña",  // OptSmallRoom
    L"Sala grande",  // OptLargeRoom
    L"Experimental, aún sin probar en unos auriculares. El perfil envolvente es para sonido 5.1 y 7.1; el perfil estéreo, para dos canales. Donde no hay nada seleccionado, se mantiene lo elegido en GG: OpenChatMix no puede leerlo.",  // DtsHint
};
static_assert(IsComplete(kSpanish), "every Text needs a translation");

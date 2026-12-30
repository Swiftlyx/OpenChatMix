#include "i18n_tables.h"

// Brazilian Portuguese.
constexpr TextTable kPortuguese = {
    L"Sem headset",  // NoHeadset
    L"Sem headset · só atalhos",  // NoHeadsetStatus
    L"Dial: ChatMix",  // DialChatMix
    L"Dial: volume",  // DialVolume
    L"O SteelSeries GG está aberto: feche-o",  // GgRunning
    L"Jogo",  // Game
    L"Chat",  // Chat
    L"Mídia",  // Media
    L"Adicionar",  // Add
    L"Os apps aparecem aqui assim que emitem som. Você pode adicionar outros manualmente.",  // AppsEmpty
    L"fechado",  // NotRunning
    L"Adicionar app",  // AddApp
    L"Pesquisar apps",  // SearchApps
    L"Adicionar a",  // AddTo
    L"Procurar .exe",  // BrowseExe
    L"Escolha um app",  // BrowseTitle
    L"Aplicativos",  // BrowseFilter
    L"Nenhum app aberto",  // NoRunningApps
    L"Nada encontrado",  // NothingFound
    L"Configurações",  // Settings
    L"Atalhos",  // Hotkeys
    L"Mais jogo",  // MoreGame
    L"Mais chat",  // MoreChat
    L"Equilibrado",  // Balanced
    L"equilibrado",  // BalancedSuffix
    L"Não definido",  // NotAssigned
    L"Pressione teclas",  // PressKeys
    L"Clique em um atalho para alterá-lo. Uma única tecla também serve, como o botão de volume de um teclado; nesse caso, ela deixa de chegar aos outros apps.",  // HotkeyHintIdle
    L"Esc para cancelar · Backspace para limpar",  // HotkeyHintRecording
    L"Atalhos em vermelho já são usados por outro app",  // HotkeyTaken
    L"Defina os atalhos em Configurações",  // HotkeysInSettings
    L"Geral",  // General
    L"Idioma",  // LanguageLabel
    L"Iniciar com o Windows",  // StartWithWindows
    L"Para atalhos",  // ShowPopup
    L"Sair do OpenChatMix",  // Quit
    L"Funciona com qualquer headset ou alto-falante: o equilíbrio vale para a saída padrão e é controlado por atalhos ou pela roda do mouse. O dial ChatMix e os ajustes próprios funcionam no Arctis Nova Pro Wired e Wireless, Nova 7, 7X, 7 Gen 2, Nova Elite, Arctis 7+, Nova 5X e Arctis 7.",  // SupportFooter
    L"Abrir",  // TrayOpen
    L"Configurações",  // TraySettings
    L"Reconectar headset",  // TrayReconnect
    L"Sair",  // TrayExit
    L"Headset",  // HeadsetPage
    L"Equalizador",  // Equalizer
    L"Personalizado",  // EqCustom
    L"Redefinir",  // EqReset
    L"Esta predefinição fica salva no headset. Escolha Personalizado para editar a curva.",  // EqPresetActive
    L"Microfone",  // Microphone
    L"Volume do mic",  // MicVolume
    L"Retorno de voz",  // Sidetone
    L"Brilho do LED de mudo",  // MicLed
    L"Som",  // Sound
    L"Ganho",  // Gain
    L"Limitador de volume",  // VolumeLimiter
    L"Tela",  // Display
    L"Brilho",  // Brightness
    L"Escurecer a tela após",  // ScreenDim
    L"Energia",  // Power
    L"Desligamento automático",  // AutoOff
    L"Sem fio",  // Wireless
    L"Modo de 2,4 GHz",  // WirelessMode
    L"Bluetooth",  // Bluetooth
    L"Ligar junto com o headset",  // BluetoothPowerOn
    L"Abaixar o jogo em chamadas",  // BluetoothAutoMute
    L"Desligado",  // OptOff
    L"Baixo",  // OptLow
    L"Médio",  // OptMedium
    L"Alto",  // OptHigh
    L"Nunca",  // OptNever
    L"Silenciar",  // OptMute
    L"Velocidade",  // OptSpeed
    L"Alcance",  // OptRange
    L"min",  // MinutesShort
    L"ms",  // MillisecondsShort
    L"Bateria",  // Battery
    L"carregando",  // Charging
    L"Headset desligado",  // HeadsetOff
    L"Avisar se o SteelSeries GG estiver aberto",  // WarnGg
    L"O SteelSeries GG está aberto",  // GgBalloonTitle
    L"Enquanto está aberto, o GG assume o controle do seu headset. Feche-o para usar o OpenChatMix.",  // GgBalloonText
    L"Roteamento de áudio",  // Routing
    L"Modo de dispositivos virtuais",  // RoutingMode
    L"Mixa Jogo e Chat a partir de dois dispositivos de áudio virtuais em vez de alterar o volume dos apps.",  // RoutingModeHint
    L"Dispositivo de Jogo",  // RoutingGame
    L"Dispositivo de Chat",  // RoutingChat
    L"Saída",  // RoutingOutput
    L"Não selecionado",  // NotSelected
    L"Headset (automático)",  // AutomaticHeadset
    L"Em execução",  // RoutingRunning
    L"Escolha um dispositivo para Jogo, outro para Chat e uma saída",  // RoutingNeedsDevices
    L"Cada canal precisa de um dispositivo próprio, e nenhum canal pode tocar no dispositivo de outro",  // RoutingSameDevice
    L"Um dispositivo selecionado não está disponível",  // RoutingDeviceMissing
    L"Ocultar",  // Dismiss
    L"Nenhum dispositivo de reprodução encontrado",  // NoPlaybackDevices
    L"Salvar",  // EqSave
    L"Importar",  // EqImport
    L"Pasta",  // EqFolder
    L"Minhas predefinições",  // MyPresets
    L"Predefinições do equalizador",  // PresetFilter
    L"Salvar predefinição do equalizador",  // SavePresetTitle
    L"Importar predefinição do equalizador",  // ImportPresetTitle
    L"Minha predefinição",  // DefaultPresetName
    L"Proteção de tela",  // IdleScreen
    L"Animação",  // IdleAnimation
    L"Estrelas",  // IdleStars
    L"Relógio",  // IdleClock
    L"Jogo da vida",  // IdleLife
    L"Tela desligada",  // IdleBlank
    L"Imagem ou GIF",  // IdleImage
    L"Iniciar após",  // IdleDelay
    L"s",  // SecondsShort
    L"Arquivo",  // IdleFile
    L"Escolher",  // IdleChoose
    L"Escolha uma imagem ou um GIF",  // IdleImageTitle
    L"Imagens",  // ImageFilter
    L"Aparece na tela do headset quando não há som, para evitar burn-in no OLED. O som ou o dial ao lado da tela trazem de volta a tela normal.",  // IdleHint
    L"Na tela agora",  // IdleShowing
    L"Alternar dispositivos com o modo",  // RoutingManage
    L"Ativa os dispositivos de Jogo e Chat e os define como padrão do Windows enquanto o modo funciona; desativa-os quando ele para ou quando o OpenChatMix é fechado.",  // RoutingManageHint
    L"Escolha abaixo dois cabos de áudio virtuais; os mais comuns são detectados automaticamente.",  // RoutingNoCables
    L"O Windows não alternou os dispositivos",  // RoutingManageFailed
    L"Mixer",  // Mixer
    L"Grupos",  // Groups
    L"Nenhum app ainda",  // GroupEmpty
    L"Os apps daqui seguem o lado Jogo. Os que não estão em nenhum grupo também vêm para cá; os removidos ficam fora do ChatMix até você adicioná-los de novo.",  // GroupGameHint
    L"Os apps daqui seguem o lado Chat do equilíbrio.",  // GroupChatHint
    L"Os apps daqui ignoram o ChatMix; o controle Mídia do mixer define o volume deles.",  // GroupMediaHint
    L"Toca em",  // PlaysOn
    L"O equalizador funciona no modo de dispositivos virtuais, em que Jogo e Chat passam pelo OpenChatMix, e no microfone processado.",  // EqNeedsRouting
    L"Configurações de áudio",  // OpenAudioSettings
    L"Predefinições",  // Presets
    L"Banda",  // Band
    L"Pico",  // FilterPeak
    L"Shelf de graves",  // FilterLowShelf
    L"Shelf de agudos",  // FilterHighShelf
    L"Passa-baixa",  // FilterLowPass
    L"Passa-alta",  // FilterHighPass
    L"Notch",  // FilterNotch
    L"Frequência",  // Frequency
    L"Ganho",  // Level
    L"Preamp",  // Preamp
    L"Tipo",  // FilterType
    L"OpenChatMix",  // PresetsBuiltin
    L"Do SteelSeries GG",  // PresetsSonar
    L"Aparência",  // Appearance
    L"Tema, cor, plano de fundo",  // AppearanceSummary
    L"Áudio",  // AudioSection
    L"Grupos, dispositivos virtuais, atenuação",  // AudioSummary
    L"Notificações",  // Notifications
    L"Avisos, bateria, SteelSeries GG",  // NotificationsSummary
    L"Perfis de apps",  // Profiles
    L"Equilíbrio e equalizadores aplicados enquanto um app está aberto",  // ProfilesSummary
    L"Tema",  // Theme
    L"Auto",  // ThemeAuto
    L"Claro",  // ThemeLight
    L"Escuro",  // ThemeDark
    L"Contraste",  // Contrast
    L"Padrão",  // ContrastStandard
    L"Médio",  // ContrastMedium
    L"Alto",  // ContrastHigh
    L"Cor",  // Color
    L"Cor de destaque do Windows",  // WindowsColor
    L"Cor personalizada",  // CustomColor
    L"Matiz",  // Hue
    L"Saturação",  // Saturation
    L"Digite um código HEX, por ex. #3B82F6",  // HexHint
    L"Cor de Jogo",  // GameColor
    L"Cor de Chat",  // ChatColor
    L"Combinando com a cor de Jogo",  // ChatColorAuto
    L"As cores são sempre suaves, e Chat mantém um matiz diferente do de Jogo, para que os dois lados sejam fáceis de distinguir.",  // ColorsHint
    L"Plano de fundo",  // Background
    L"Acrílico",  // Acrylic
    L"Mica",  // Mica
    L"Sólido",  // Solid
    L"Reduzir animações",  // ReduceMotion
    L"Ícone da bandeja",  // TrayIcon
    L"Cor",  // TrayColor
    L"Monocromático",  // TrayMono
    L"Grupo Mídia",  // MediaGroupToggle
    L"Os apps em Mídia ignoram o ChatMix e têm volume próprio. No modo de dispositivos virtuais, Mídia precisa de um dispositivo virtual próprio.",  // MediaGroupHint
    L"Enviar apps ao seu dispositivo",  // AutoRoute
    L"Os apps de chat tocam no dispositivo de Chat e os demais no de Jogo. Alguns apps só mudam depois de reiniciados.",  // AutoRouteHint
    L"Abaixar o jogo durante o chat",  // Ducking
    L"Enquanto há som no chat, o lado Jogo fica mais baixo.",  // DuckingHint
    L"Abaixar em",  // DuckingAmount
    L"Para o dial do headset",  // DialPopup
    L"Mostra o equilíbrio quando o dial ChatMix do headset é girado.",  // DialPopupHint
    L"Alerta de bateria fraca",  // BatteryAlert
    L"Alertar em",  // BatteryThreshold
    L"Bateria fraca",  // BatteryLowTitle
    L"carregue em breve",  // BatteryLowText
    L"Silenciar chat",  // MuteChat
    L"Chat silenciado",  // ChatMuted
    L"Chat com som",  // ChatUnmuted
    L"Adicionar jogo",  // AddGame
    L"Adicione um app ou jogo: o equilíbrio e os equalizadores dele são aplicados enquanto está aberto e desfeitos quando é fechado.",  // NoProfiles
    L"Equilíbrio",  // ProfileBalance
    L"Equalizador de Jogo",  // ProfileGameEq
    L"Equalizador do headset",  // ProfileHeadsetEq
    L"Sem alteração",  // Unchanged
    L"Remover perfil",  // RemoveProfile
    L"Equalizador",  // Equalizers
    L"Efeitos",  // EqEffects
    L"Reforço de graves",  // BassBoost
    L"Reforço de agudos",  // TrebleBoost
    L"Clareza da voz",  // VoiceClarity
    L"Volume inteligente",  // SmartVolume
    L"Nivela os momentos altos e baixos.",  // SmartVolumeHint
    L"Desligado",  // EffectOff
    L"Baixo",  // SmartQuiet
    L"Equilibrado",  // SmartBalanced
    L"Alto",  // SmartLoud
    L"Adiciona a guia Equalizador: Jogo, Chat e Mídia podem ser equalizados no modo de dispositivos virtuais; o microfone, sempre.",  // EqFeatureHint
    L"Gerenciar predefinições…",  // ManagePresets
    L"Predefinições de jogos",  // GamePresets
    L"Aplicadas como curva personalizada. Se houver uma curva não salva, ela é guardada antes em Minhas predefinições.",  // GamePresetsHint
    L"Backup da curva personalizada",  // CurveBackup
    L"Atualizações",  // Updates
    L"Verificar atualizações",  // CheckUpdates
    L"Uma vez por dia, nas versões do projeto publicadas no GitHub. Nada mais é enviado.",  // CheckUpdatesHint
    L"Verificar agora",  // UpdateCheckNow
    L"Verificando…",  // UpdateChecking
    L"Atualizado",  // UpdateCurrent
    L"Nova versão",  // UpdateAvailable
    L"Instalar",  // UpdateInstall
    L"Baixando…",  // UpdateDownloading
    L"Falha ao atualizar",  // UpdateFailed
    L"Falha ao verificar",  // UpdateCheckFailed
    L"Abrir página",  // UpdateOpenPage
    L"Uma nova versão está pronta para instalar em Configurações.",  // UpdateBalloonText
    L"Versão",  // VersionLabel
    L"Ícone em equilíbrio",  // TrayBalancedIcon
    L"atalhos",  // HotkeysOnly
    L"Próximo dispositivo de saída",  // NextOutput
    L"Dispositivo de saída",  // OutputDevice
    L"Nenhuma outra saída",  // NoOtherOutput
    L"Roda do mouse",  // WheelControl
    L"Segure as teclas e gire a roda: para cima, mais chat; para baixo, mais jogo. Clique com a roda para igualar os lados. Só esta combinação exata é usada, então o zoom com Ctrl ou Ctrl + Alt e a roda continua funcionando.",  // WheelControlHint
    L"Mic",  // MicShort
    L"Supressão de ruído, compressor, equalizador, plugins",  // MicSummary
    L"Processar o microfone",  // MicProcessing
    L"O microfone processado toca em um cabo virtual. Escolha a outra ponta, como CABLE Output, como microfone no Discord, no OBS ou no jogo.",  // MicProcessingHint
    L"Microfone",  // MicInput
    L"Cabo virtual",  // MicOutput
    L"Padrão do Windows",  // MicDefaultInput
    L"Automático (CABLE Input)",  // MicAutomaticCable
    L"Nenhum cabo virtual para o microfone. Instale o VB-Audio Virtual Cable ou escolha um cabo.",  // MicNoCable
    L"Manter níveis",  // MicKeepLevels
    L"O Windows e os apps de chamada abaixam o nível do microfone por conta própria. Isto mantém as duas pontas do cabo em 100% e o microfone em 100%, ou no nível definido pelos atalhos de volume dele.",  // MicKeepLevelsHint
    L"Supressão de ruído",  // NoiseSuppressionLabel
    L"Padrão",  // NoiseStandard
    L"Forte",  // NoiseStrong
    L"Padrão remove ventiladores, teclados e ruído do ambiente; Forte também silencia o microfone enquanto você não fala.",  // NoiseHint
    L"Compressor",  // CompressorLabel
    L"Leve",  // CompressorLight
    L"Médio",  // CompressorMedium
    L"Forte",  // CompressorStrong
    L"Aumenta a fala baixa e abaixa a fala alta.",  // CompressorHint
    L"Equalizador",  // MicEqualizer
    L"Plugins",  // Plugins
    L"Os efeitos VST 2 e VST 3 são aplicados depois das etapas integradas, de cima para baixo; clique em um plugin para abrir a janela dele. Para suprimir ruído com IA, adicione DeepFilterNet-OpenChatMix.dll das versões do OpenChatMix no GitHub ou, com uma placa NVIDIA RTX, NVAudioEffects.dll do pacote redistribuível Audio Effects da NVIDIA.",  // PluginsHint
    L"Adicionar plugin",  // AddPlugin
    L"Escolha um plugin",  // PluginTitle
    L"Plugins",  // PluginFilter
    L"não pôde ser carregado",  // PluginNotLoaded
    L"Dispositivos de saída",  // OutputDevices
    L"Saídas e microfones: prioridade, troca",  // DevicesSummary
    L"Trocar quando um dispositivo desconectar",  // SwitchOnLoss
    L"O som vai para o primeiro dispositivo da lista que ainda estiver conectado.",  // SwitchOnLossHint
    L"Voltar a um dispositivo reconectado",  // ReturnToPreferred
    L"Quando o primeiro dispositivo da lista se conecta de novo, o som volta para ele.",  // ReturnToPreferredHint
    L"Prioridade",  // Priority
    L"Dispositivos desconectados e desabilitados não aparecem aqui. Para gerenciar um deles, ative-o antes nas configurações de som do Windows (Sistema → Som → Todos os dispositivos de som). Cabos virtuais ficam de fora. Clique em um dispositivo para usá-lo agora; o atalho Próximo dispositivo de saída segue esta ordem.",  // PriorityHint
    L"adiciona",  // AddsLatency
    L"Idioma, início com o Windows, backup, log, sair",  // GeneralSummary
    L"Ordem de processamento",  // ProcessingOrder
    L"Arraste as etapas para mudar a ordem em que o microfone passa por elas.",  // ProcessingOrderHint
    L"Escutar o microfone",  // MicMonitor
    L"Toca o microfone processado nos seus fones, para testar ajustes e plugins. Os outros continuam ouvindo só pelo cabo.",  // MicMonitorHint
    L"Só os dispositivos conectados são mostrados; os cabos virtuais ficam ocultos. Para usar um dispositivo desabilitado, ative-o nas configurações de som do Windows.",  // HiddenDevicesHint
    L"Só os dispositivos conectados são mostrados. Para usar um desabilitado, ative-o nas configurações de som do Windows.",  // DisabledDevicesHint
    L"Cores",  // TrayIconColors
    L"As mudanças são imediatas, sem movimento; a rolagem mantém um breve deslizamento.",  // ReduceMotionHint
    L"Nível",  // MicLevel
    L"A fala soa bem com picos em torno de −12 dB; mantenha-os abaixo de 0 dB ou haverá distorção.",  // MicLevelHint
    L"cópia",  // CopySuffix
    L"Nunca trocar para",  // NeverSwitchTo
    L"A troca após uma desconexão e o atalho Próximo dispositivo de saída pulam estes dispositivos. Você ainda pode usar um deles clicando nele.",  // NeverSwitchToHint
    L"Todos os dispositivos conectados estão em Nunca trocar para.",  // AllOutputsExcluded
    L"Em equilíbrio, o ícone mostra a carga do headset, com um raio enquanto ele carrega. Headsets que não informam a bateria mantêm as barras.",  // TrayBatteryHint
    L"Boas-vindas ao OpenChatMix",  // TourWelcomeTitle
    L"Equilibre jogo e chat com um só controle, em qualquer headset ou alto-falante.",  // TourWelcomeText
    L"Ctrl + Alt + ← / → movem o equilíbrio e Ctrl + Alt + ↓ iguala os lados. Altere-os em Configurações → Atalhos.",  // TourHotkeys
    L"Em um headset SteelSeries com dial ChatMix, o dial também funciona.",  // TourDial
    L"Clique no ícone da bandeja para abrir este painel; o ícone mostra o equilíbrio.",  // TourTray
    L"Apps em grupos",  // TourGroupsTitle
    L"O ChatMix abaixa um dos lados: Jogo ou Chat.",  // TourGroupsText
    L"Os apps seguem Jogo, a menos que você os coloque em outro grupo.",  // TourGroupsGame
    L"O Discord e o chat do grupo do Xbox começam em Chat.",  // TourGroupsChat
    L"Abra um grupo na página Mixer para adicionar um app; o ícone da lixeira o remove.",  // TourGroupsAdd
    L"Extras quando você precisar",  // TourExtrasTitle
    L"O OpenChatMix continua leve: os extras ficam desativados até você ativá-los e só então usam memória.",  // TourExtrasText
    L"O grupo Mídia e o equalizador estão desativados. Ative-os em Configurações → Áudio.",  // TourExtrasEq
    L"O modo de dispositivos virtuais dá a Jogo e Chat dispositivos próprios, para transmissões e gravações.",  // TourExtrasRouting
    L"A cadeia do microfone adiciona supressão de ruído, um equalizador e plugins VST.",  // TourExtrasMic
    L"Deixe do seu jeito",  // TourYoursTitle
    L"Alguns lugares que vale a pena conhecer.",  // TourYoursText
    L"Configurações → Aparência: tema, cores e o que o ícone da bandeja mostra em equilíbrio, como a bateria.",  // TourYoursLook
    L"Um headset SteelSeries ganha uma guia Headset com ajustes próprios, do equalizador ao microfone.",  // TourYoursHeadset
    L"O OpenChatMix inicia com o Windows. Mude isso, ou abra este tour de novo, em Configurações → Geral.",  // TourYoursStart
    L"Pular",  // TourSkip
    L"Voltar",  // TourBack
    L"Avançar",  // TourNext
    L"Começar",  // TourDone
    L"Mostrar o tour",  // TourShow
    L"Uma visão rápida do que o OpenChatMix pode fazer",  // TourShowHint
    L"Voltar",  // TipBack
    L"Manter o painel aberto",  // TipPin
    L"Deixar o painel se ocultar de novo",  // TipUnpin
    L"Banda anterior",  // TipPreviousBand
    L"Próxima banda",  // TipNextBand
    L"Remover o plugin",  // TipRemovePlugin
    L"Remover do grupo; o app volta a seguir Jogo",  // TipRemoveFromGroup
    L"Nunca trocar para este dispositivo automaticamente",  // TipNeverSwitch
    L"Voltar a trocar para este dispositivo",  // TipSwitchAgain
    L"Renomear",  // TipRename
    L"Criar uma cópia",  // TipCopy
    L"Excluir (para a Lixeira)",  // TipDelete
    L"Barras",  // TipMarkBars
    L"Quadrado",  // TipMarkSquare
    L"Anel",  // TipMarkRing
    L"Sinal de igual",  // TipMarkEquals
    L"Bateria do headset",  // TipMarkBattery
    L"Igual à saída",  // SameAsOutput
    L"Nenhum · Mídia toca com Jogo",  // RoutingMediaNone
    L"Dispositivo virtual",  // RoutingDevice
    L"Toca em",  // RoutingPlaysOn
    L"Dispositivo de Mídia",  // RoutingMediaDevice
    L"Os apps que não estão em Chat, Mídia ou Aux tocam neste dispositivo. Enquanto o modo funciona, ele é a saída padrão, então o controle da barra de tarefas e as teclas de volume ajustam ele e os canais que tocam junto.",  // RoutingGameHint
    L"Os apps do grupo Chat tocam neste dispositivo. Enquanto o modo funciona, ele é o dispositivo de comunicação padrão, então as chamadas também vêm para cá. O ChatMix o equilibra com Jogo.",  // RoutingChatHint
    L"Mídia usa um cabo virtual próprio, por exemplo um terceiro VB-Audio ou Virtual Audio Cable; a escolha é sua. O ChatMix não altera o volume dela: ele é ajustado no Windows. Não escolha o cabo em que o seu microfone toca. Sem um cabo, Mídia toca com Jogo.",  // RoutingMediaHint
    L"Saída de linha",  // LineOut
    L"Modo da saída de linha",  // LineOutMode
    L"Alto-falantes",  // OptSpeakers
    L"Streaming",  // OptStreaming
    L"Stream: som principal",  // StreamMain
    L"Stream: entrada aux",  // StreamAux
    L"Stream: microfone",  // StreamMic
    L"Ligar/desligar proteção de tela",  // StartScreensaver
    L"Sem proteção de tela",  // ScreensaverOffTitle
    L"Escolha uma na guia Headset",  // ScreensaverOffText
    L"Silenciar jogo",  // MuteGame
    L"Jogo silenciado",  // GameMuted
    L"Jogo com som",  // GameUnmuted
    L"Só cabos de áudio virtuais aparecem na lista: um canal toca a partir de um cabo, nunca de um headset ou alto-falante. Para usar um cabo desabilitado, ative-o nas configurações de som do Windows.",  // ChannelDevicesHint
    L"Equalizador de Chat",  // ProfileChatEq
    L"Equalizador de Mídia",  // ProfileMediaEq
    L"Testar no headset",  // IdleTest
    L"Mostra por alguns segundos",  // IdleTestHint
    L"Testar",  // IdleTestButton
    L"Silenciar mídia",  // MuteMedia
    L"Mídia silenciada",  // MediaMuted
    L"Mídia com som",  // MediaUnmuted
    L"Dá lugar quando estes apps do SteelSeries GG mostram algo na tela: ",  // IdleGgApps
    L"Ícone do Bluetooth",  // IdleBluetoothIcon
    L"Aparece na proteção de tela enquanto o Bluetooth da estação base está ligado: fixo com um dispositivo conectado, piscando devagar enquanto espera por um e rápido durante o emparelhamento.",  // IdleBluetoothIconHint
    L"Superior esquerdo",  // CornerTopLeft
    L"Superior direito",  // CornerTopRight
    L"Inferior esquerdo",  // CornerBottomLeft
    L"Inferior direito",  // CornerBottomRight
    L"Complementos externos",  // AddOns
    L"Programas GameSense na tela do headset sem o GG",  // AddOnsSummary
    L"Programas feitos para o SteelSeries GameSense podem mostrar mensagens e mais na tela do headset pelo OpenChatMix enquanto o SteelSeries GG está fechado. O OpenChatMix não inclui esses programas: você adiciona um que já tem escolhendo o arquivo dele, e o OpenChatMix o inicia e mostra o que ele envia.",  // AddOnsHint
    L"O SteelSeries GG está aberto, então ele mesmo mostra estes programas. Os complementos iniciam quando o GG é fechado pelo ícone da bandeja.",  // AddOnsGgHint
    L"Os complementos precisam de um headset com tela, como o Arctis Nova Pro.",  // AddOnsNoDisplayHint
    L"Arquivo não encontrado",  // AddOnMissing
    L"Em execução",  // AddOnRunning
    L"Aguarda o GG ser fechado",  // AddOnsWaitGg
    L"Precisa de um headset com tela",  // AddOnsNoDisplay
    L"Parado",  // AddOnNotRunning
    L"Iniciar com o OpenChatMix",  // AddOnEnabled
    L"Funciona enquanto o SteelSeries GG está fechado e para quando o GG é aberto.",  // AddOnEnabledHint
    L"Mostra as telas que o programa define para dispositivos SteelSeries.",  // AddOnGenericHint
    L"Remover complemento",  // AddOnRemove
    L"Escolha um programa GameSense",  // AddOnBrowseTitle
    L"Mic silenciado",  // CardMuted
    L"Você entrou",  // CardSelfJoined
    L"Você saiu",  // CardSelfLeft
    L"Entra no canal",  // CardJoins
    L"Sai do canal",  // CardLeaves
    L"Eventos",  // AddOnEvents
    L"O que cada evento do Discord mostra na tela do headset, como no SteelSeries GG.",  // AddOnEventsHint
    L"Mensagem",  // EventMessage
    L"Alguém falando",  // EventVoiceActivity
    L"Você falando",  // EventYourVoice
    L"Seu mic silenciado",  // EventMuted
    L"Alguém entra no seu canal",  // EventUserJoined
    L"Alguém sai do seu canal",  // EventUserLeft
    L"Você entra em um canal",  // EventYouJoined
    L"Você sai do canal",  // EventYouLeft
    L"Mostrar na tela",  // AddOnShowEvent
    L"Repetir",  // AddOnRepeat
    L"Uma vez",  // RepeatOnce
    L"Várias vezes",  // RepeatTimes
    L"Enquanto durar",  // RepeatWhileOn
    L"Os quadros abaixo são exibidos em sequência; depois a tela normal volta.",  // RepeatHint
    L"Os quadros abaixo são exibidos em sequência enquanto o evento durar.",  // RepeatWhileOnHint
    L"Vezes",  // AddOnTimes
    L"Quadros",  // AddOnDisplays
    L"Exibidos um após o outro, cada um pela sua duração. Arraste um para movê-lo.",  // AddOnDisplaysHint
    L"Quadro",  // AddOnDisplay
    L"Adicionar um quadro",  // AddOnAddDisplay
    L"Mostrar no headset",  // AddOnPreview
    L"Aparece enquanto os complementos funcionam, com nomes e textos de exemplo.",  // AddOnPreviewHint
    L"Restaurar padrão",  // AddOnReset
    L"Mostra",  // AddOnDisplayKind
    L"Texto",  // AddOnKindText
    L"Imagem",  // AddOnKindImage
    L"Duração",  // AddOnLength
    L"Ícone",  // AddOnIcon
    L"Textos",  // AddOnWords
    L"O cabeçalho fica em negrito ao lado do ícone, com o texto abaixo. Adicione um campo e o evento o preenche.",  // AddOnFieldsHint
    L"Cabeçalho",  // AddOnHeading
    L"Texto",  // AddOnText
    L"Título",  // FieldTitle
    L"Mensagem",  // FieldMessage
    L"Usuário",  // FieldUser
    L"Canal",  // FieldChannel
    L"Arquivo de imagem",  // AddOnImageFile
    L"Uma imagem ou um GIF, em preto e branco e em tela cheia.",  // AddOnImageHint
    L"Remover quadro",  // AddOnRemoveDisplay
    L"Alex (#geral)",  // PreviewTitle
    L"É assim que uma mensagem aparece na tela.",  // PreviewMessage
    L"Alex",  // PreviewUser
    L"Geral",  // PreviewChannel
    L"Visualizador",  // Visualizer
    L"Mostrar enquanto algo toca",  // VisualizerShow
    L"Barras que seguem o som preenchem toda a tela do headset, como um equalizador. Girar o dial mostra a tela normal por um momento; as telas dos complementos, como as mensagens do Discord, aparecem por cima.",  // VisualizerHint
    L"Mostrar com",  // VisualizerFor
    L"Música e vídeo",  // VisualizerMedia
    L"Qualquer som",  // VisualizerSound
    L"Enquanto um app informa ao Windows que está reproduzindo, como mostram os controles de mídia do Windows: players, YouTube no navegador e similares. As barras seguem só esse app, sem o Discord nem o jogo.",  // VisualizerMediaHint
    L"Sempre que o headset reproduz som, inclusive em jogos e chamadas.",  // VisualizerSoundHint
    L"2,4 GHz",  // Link24Ghz
    L"3,5 mm",  // LinkJack
    L"Cor da bateria",  // BatteryColor
    L"Tema",  // BatteryByTheme
    L"Carga",  // BatteryByCharge
    L"A bateria usa a cor de destaque do tema.",  // BatteryThemeHint
    L"De verde, quando cheia, a vermelho, quando vazia.",  // BatteryChargeHint
    L"Backup",  // SettingsBackup
    L"Exportar",  // SettingsExport
    L"Importar",  // SettingsImport
    L"Configurações, predefinições e plugins em um único arquivo ZIP. A importação reinicia o OpenChatMix e guarda os atuais em Backups.",  // SettingsTransferHint
    L"Exportar configurações",  // SettingsExportTitle
    L"Importar configurações",  // SettingsImportTitle
    L"Configurações do OpenChatMix",  // SettingsFilter
    L"Salvo:",  // SettingsExported
    L"Não foi possível salvar o arquivo.",  // SettingsExportFailed
    L"Este arquivo não contém configurações do OpenChatMix.",  // SettingsImportFailed
    L"Próximo microfone",  // NextMicrophone
    L"Nenhum outro microfone",  // NoOtherMicrophone
    L"Microfone sem processamento",  // MicProcessingOff
    L"Experimental neste headset: se o som não mudar, relate no GitHub.",  // EqExperimental
    L"Redução máxima de ruído",  // DeepFilterReduction
    L"Valores menores deixam um pouco do ambiente, o que soa mais natural; Sem limite remove todo o ruído possível. O DeepFilterNet adiciona cerca de 30 ms.",  // DeepFilterReductionHint
    L"Sem limite",  // DeepFilterUnlimited
    L"Pós-filtro",  // DeepFilterPostFilter
    L"Remove um pouco mais do ruído que sobra entre as palavras; a voz pode soar um pouco mais fina.",  // DeepFilterPostFilterHint
    L"Padrão do Windows",  // WindowsDefaultOutput
    L"Cada grupo pode tocar em um dispositivo próprio sem cabos virtuais, por exemplo Jogo e Chat no headset e Mídia nos alto-falantes. O Windows envia os apps do grupo para lá, e o ChatMix continua equilibrando Jogo e Chat.",  // GroupOutputsHint
    L"Os efeitos VST 2 e VST 3 são aplicados neste canal antes do volume dele, de cima para baixo; clique em um plugin para abrir a janela dele.",  // ChannelPluginsHint
    L"Para remover o ruído da voz dos outros, adicione DeepFilterNet-OpenChatMix.dll das versões do OpenChatMix no GitHub.",  // ChatPluginsHint
    L"Latência dos plugins",  // PluginsLatency
    L"Valores menores deixam um pouco do ambiente, o que soa mais natural; Sem limite remove todo o ruído possível. Em um canal, o DeepFilterNet filtra a mixagem dos dois lados e adiciona cerca de 40 ms.",  // DeepFilterChannelHint
    L"Retorno de voz, mic de haste",  // SidetoneBoomMic
    L"Retorno de voz, mic embutido",  // SidetoneOnEarMic
    L"Controle de ruído",  // NoiseControl
    L"Nível de cancelamento de ruído",  // NoiseCancellingLevel
    L"Nível de transparência",  // TransparencyLevel
    L"Tela inicial",  // HomeScreen
    L"Transparência",  // OptTransparency
    L"ANC",  // OptNoiseCancelling
    L"Detalhada",  // OptDetailed
    L"Simples",  // OptSimple
    L"Os ajustes deste headset são experimentais: seguem uma descrição do protocolo dele e ainda não foram confirmados nele. Se algum não funcionar, relate no GitHub.",  // HeadsetExperimental
    L"Modo",  // NoiseMode
    L"Diagnóstico",  // LogSection
    L"Gravar um log",  // LogEnabled
    L"O OpenChatMix.log registra o que o headset informa e eventuais erros, para relatos de problemas no GitHub. Ele pode conter nomes de dispositivos e apps; desative-o quando terminar.",  // LogHint
    L"Abrir a pasta do log",  // LogFolder
    L"Para o dial no modo de volume",  // VolumePopup
    L"Mostra o volume do headset quando o dial do GameDAC ou da estação base é girado.",  // VolumePopupHint
    L"Volume do headset",  // HeadsetVolume
    L"reserva",  // SpareBattery
    L"Efeito",  // NvidiaAfxEffect
    L"Ruído",  // NvidiaAfxNoise
    L"Eco do ambiente",  // NvidiaAfxEcho
    L"Ambos",  // NvidiaAfxBoth
    L"Intensidade",  // NvidiaAfxIntensity
    L"Valores menores deixam mais do som original.",  // NvidiaAfxIntensityHint
    L"Carregando o modelo na placa de vídeo…",  // NvidiaAfxLoading
    L"Funciona na placa de vídeo NVIDIA.",  // NvidiaAfxReady
    L"O modelo não foi carregado, então o som passa sem alteração. Instale o pacote redistribuível Audio Effects da NVIDIA para esta placa de vídeo; com o log ativado, ele informa o motivo.",  // NvidiaAfxFailed
    L"Mostrar avisos",  // ShowPopups
    L"O equilíbrio, o volume e avisos curtos em um canto da tela.",  // ShowPopupsHint
    L"Canto da tela",  // PopupCorner
    L"Para o dial no modo ChatMix",  // KnobPopup
    L"Mostra o equilíbrio quando o dial do GameDAC ou da estação base é girado.",  // KnobPopupHint
    L"Aparece mesmo com os avisos desativados.",  // BatteryAlertHint
    L"Para este jogo",  // PresetsForGame
    L"Digite para pesquisar…",  // MenuSearchHint
    L"Nada encontrado",  // MenuNoMatches
    L"Salvando em",  // EqSavingIn
    L"Pronto",  // EqSaved
    L"Cancelamento de ruído ativado",  // NoiseCancellingOn
    L"Transparência ativada",  // TransparencyOn
    L"Controle de ruído desativado",  // NoiseControlOff
    L"Para o controle de ruído",  // NoisePopup
    L"Mostra o modo quando ele muda com o botão do headset.",  // NoisePopupHint
    L"Controle de ruído na tela da estação base",  // NoiseScreen
    L"Mostra o novo modo ali por um momento quando ele muda com o botão do headset, enquanto o SteelSeries GG está fechado.",  // NoiseScreenHint
    L"Para o som via Bluetooth, como o de um celular.",  // BluetoothEqHint
    L"Sua voz no microfone do headset, ajustada no próprio headset: sem cabo virtual e sem latência adicional.",  // MicEqHint
    L"Deixar fora do ChatMix: o app mantém o próprio volume",  // TipLeaveOutOfChatMix
    L"fora do ChatMix",  // OutOfChatMix
    L"Aux",  // Aux
    L"Os apps daqui ignoram o ChatMix; o controle Aux do mixer define o volume deles.",  // GroupAuxHint
    L"Grupo Aux",  // AuxGroupToggle
    L"Um segundo grupo como Mídia, igual ao Aux do SteelSeries Sonar: os apps dele ignoram o ChatMix e têm volume próprio. No modo de dispositivos virtuais, Aux precisa de um dispositivo virtual próprio.",  // AuxGroupHint
    L"Nenhum · Aux toca com Jogo",  // RoutingAuxNone
    L"Dispositivo de Aux",  // RoutingAuxDevice
    L"Aux usa um cabo virtual próprio, diferente do de Mídia; a escolha é sua. O ChatMix não altera o volume dele: ele é ajustado no Windows. Não escolha o cabo em que o seu microfone toca. Sem um cabo, Aux toca com Jogo.",  // RoutingAuxHint
    L"Equalizador de Aux",  // ProfileAuxEq
    L"Silenciar aux",  // MuteAux
    L"Aux silenciado",  // AuxMuted
    L"Aux com som",  // AuxUnmuted
    L"Manter as configurações junto do app",  // PortableMode
    L"Modo portátil: configurações, predefinições e estados dos plugins ficam na pasta do OpenChatMix.exe em vez de %APPDATA%, então vão junto com ela. A troca move tudo e reinicia o OpenChatMix.",  // PortableModeHint
    L"Não foi possível mover as configurações. A pasta do app pode ser somente leitura, como Arquivos de Programas; mova o OpenChatMix.exe para uma pasta em que você possa gravar.",  // PortableFailed
    L"Dispositivo do próprio headset",  // RoutingOwnDevice
    L"Este headset tem dispositivos próprios de Jogo e Chat, então aqui o dispositivo virtual é opcional. Sem ele, o canal toca direto no headset, sem equalizador nem plugins.",  // RoutingOwnDeviceHint
    L"O equalizador funciona nos canais que têm um dispositivo virtual e no microfone processado.",  // EqNeedsDevice
    L"Iluminação",  // Lighting
    L"Luzes dos fones",  // EarcupLights
    L"Fone esquerdo",  // LeftEarcup
    L"Fone direito",  // RightEarcup
    L"Mic ativo",  // MicUnmutedLed
    L"Mic silenciado",  // MicMutedLed
    L"Salvo para",  // SoundDeviceLabel
    L"Cada headset e cada par de alto-falantes mantém os próprios equalizadores e plugins; um usado pela primeira vez começa sem eles.",  // OutputSoundHint
    L"Cada microfone mantém o próprio processamento: supressão de ruído, equalizador, compressor e plugins.",  // MicSoundHint
    L"Dispositivos",  // DevicesTitle
    L"Microfones",  // MicrophonesTab
    L"Trocar quando um microfone desconectar",  // MicSwitchOnLoss
    L"O primeiro microfone da lista que ainda estiver conectado assume.",  // MicSwitchOnLossHint
    L"Voltar a um microfone reconectado",  // MicReturnToPreferred
    L"Quando o primeiro microfone da lista se conecta de novo, ele volta a ser usado.",  // MicReturnToPreferredHint
    L"Microfones desconectados e desabilitados não aparecem aqui; cabos virtuais ficam de fora. O microfone para o qual você troca vira o padrão do Windows, a menos que o padrão seja um cabo virtual, e também a entrada do processamento do microfone, quando há um escolhido lá. Clique em um microfone para usá-lo agora; o atalho Próximo microfone segue esta ordem.",  // MicPriorityHint
    L"A troca após uma desconexão e o atalho Próximo microfone pulam estes microfones. Você ainda pode usar um deles clicando nele.",  // MicNeverSwitchToHint
    L"Todos os microfones conectados estão em Nunca trocar para.",  // AllMicsExcluded
    L"Nenhum microfone encontrado",  // NoMicrophones
    L"Permitir que o PC seja suspenso",  // AllowSleep
    L"O Windows não entra em suspensão enquanto há um fluxo de áudio aberto, e o modo de dispositivos virtuais e o processamento do microfone mantêm os deles abertos. Com isto ativado, eles os fecham um minuto depois que nenhum app toca nos dispositivos virtuais nem grava do cabo, e os abrem de novo quando algum faz isso; o comecinho de um som pode então ser cortado.",  // AllowSleepHint
    L"Em pausa: nenhum app toca nos dispositivos virtuais",  // RoutingPaused
    L"Em pausa: nenhum app grava do cabo",  // MicPaused
    L"Dispositivo",  // ProfileDevice
    L"Todos os dispositivos",  // AllDevices
    L"Para todos os headsets e alto-falantes sem ajustes próprios neste perfil.",  // ProfileAllDevicesHint
    L"Usa os ajustes de todos os dispositivos até você mudar algo abaixo.",  // ProfileInheritsHint
    L"Valem enquanto você usa este dispositivo: se trocar para outro durante o jogo, valem as predefinições dele.",  // ProfileOwnHint
    L"Usar os ajustes de todos os dispositivos",  // ProfileUseAllDevices
    L"Luz de mudo",  // MuteLightStyle
    L"Fixa",  // OptSteady
    L"Pulsante",  // OptBreathing
    L"Experimental, com base na descrição da própria SteelSeries e ainda não testado em um headset: comece com o volume baixo. Só funciona com o OpenChatMix aberto, que o aplica de novo sempre que o headset se conecta ou é ligado.",  // EqChipHint
    L"Detecção no ouvido",  // InEarDetection
    L"Som surround",  // SurroundSound
    L"estojo",  // CaseBattery
    L"Predefinição do equalizador",  // EqualizerPreset
    L"Igual ao padrão do Windows",  // SameAsWindowsDefault
    L"Toca onde a saída tocar. Desative para dar ao canal dispositivos próprios, na ordem que você escolher.",  // ChannelFollowHint
    L"Toca no dispositivo padrão do Windows. Desative para dar ao grupo dispositivos próprios, na ordem que você escolher.",  // GroupFollowHint
    L"Toca no primeiro dispositivo daqui que estiver conectado e ligado, e passa para o próximo quando ele se desconecta ou o headset dele é desligado. Clique em um dispositivo para colocá-lo em primeiro ou arraste-o para outro lugar. Dispositivos não conectados não são mostrados.",  // ChannelPriorityHint
    L"Todos os dispositivos conectados estão em Nunca toca em.",  // AllChannelDevicesExcluded
    L"Nunca toca em",  // NeverPlaysOn
    L"Estes dispositivos são ignorados. Quando não resta outro dispositivo da lista, o canal toca na saída.",  // ChannelExcludedHint
    L"Estes dispositivos são ignorados. Quando não resta outro dispositivo da lista, o grupo toca no dispositivo padrão do Windows.",  // GroupExcludedHint
    L"Nunca tocar aqui",  // TipNeverPlayHere
    L"Voltar a tocar aqui",  // TipPlayHereAgain
    L"Piscar a luz do dongle com o headset desligado",  // DongleLightBlink
    L"Enquanto um complemento com tela própria funciona, essa tela aparece no lugar da animação.",  // IdleAddOnHint
    L"Carregando…",  // AddOnLoading
    L"Pesquisando…",  // AddOnSearching
    L"O complemento não respondeu.",  // AddOnNoAnswer
    L"Manter mesmo com som",  // IdleWhileSound
    L"O som não impede a proteção de tela. O visualizador, quando ativado, ainda tem prioridade enquanto algo toca.",  // IdleWhileSoundHint
    L"Aparece na tela do headset mesmo com som, para evitar burn-in no OLED. O dial ao lado da tela ou uma mudança no OpenChatMix trazem de volta a tela normal até o tempo de espera passar de novo.",  // IdleHintWhileSound
    L"Botão, um toque",  // NoiseButton
    L"Ligar/desligar ANC",  // NoiseButtonHeadset
    L"Ligar/desligar transparência",  // NoiseButtonTransparency
    L"Nada",  // NoiseButtonNothing
    L"Experimental, e só com o OpenChatMix aberto: quando um toque liga o ANC, ele troca o modo logo em seguida, então o ANC ainda liga por um momento. Com o ANC ligado, um toque continua desligando-o, pois o headset informa isso do mesmo jeito que o menu da estação base. O toque duplo e o menu funcionam como antes.",  // NoiseButtonHint
    L"Aumentar jogo",  // GameLouder
    L"Diminuir jogo",  // GameQuieter
    L"Aumentar chat",  // ChatLouder
    L"Diminuir chat",  // ChatQuieter
    L"Aumentar mídia",  // MediaLouder
    L"Diminuir mídia",  // MediaQuieter
    L"Aumentar aux",  // AuxLouder
    L"Diminuir aux",  // AuxQuieter
    L"Volume",  // VolumeHotkeys
    L"Cada toque muda o volume em 5%. Mídia e Aux aparecem enquanto o grupo deles está ativado.",  // VolumeHotkeysHint
    L"Aumentar microfone",  // MicLouder
    L"Diminuir microfone",  // MicQuieter
    L"Ícone do painel",  // PanelIcon
    L"Igual ao ícone da bandeja",  // PanelIconLikeTray
    L"Em equilíbrio, o ícone no topo do painel usa o símbolo do ícone da bandeja. Desative para escolher outro.",  // PanelIconLikeTrayHint
    L"Android",  // BatteryAndroid
    L"Como no Android: verde ao carregar, vermelho com 20% ou menos.",  // PanelBatteryAndroidHint
    L"Na cor de bateria escolhida acima, com o verde mais suave do tema ao carregar e vermelho com 20% ou menos.",  // PanelBatteryThemeHint
    L"O dial ChatMix ajusta o equilíbrio neste headset. Os apps de chat tocam no dispositivo de Chat dele e os demais no de Jogo. Para equilibrar no OpenChatMix, ative a opção em Configurações → Áudio.",  // BalanceOnHeadset
    L"Abrir em uma janela",  // TipOpenWindow
    L"Voltar ao painel",  // TipDockPanel
    L"Minimizar",  // TipMinimize
    L"Maximizar",  // TipMaximize
    L"Restaurar",  // TipRestore
    L"Fechar",  // TipClose
    L"Abrir o painel",  // TrayOpenPanel
    L"Abrir pela bandeja",  // OpenFromTray
    L"Último usado",  // OpenLast
    L"Painel",  // OpenPanel
    L"Janela",  // OpenWindow
    L"É aberto com um clique no ícone da bandeja. A outra opção fica no menu da bandeja e em um botão no topo.",  // OpenFromTrayHint
    L"Equilibrar no OpenChatMix",  // BalanceInApp
    L"O OpenChatMix não consegue ler o dial ChatMix deste headset. Com isto ativado, o controle deslizante e os atalhos dele equilibram Jogo e Chat como em outros fones; deixe o dial no meio.",  // BalanceInAppHint
    L"Apoiar no Ko-fi",  // SupportKofi
    L"Bandas",  // EqBands
    L"Básico",  // SectionBasics
    L"Ajuda",  // SectionHelp
    L"Estilo",  // SectionStyle
    L"Ações",  // SectionActions
    L"Avisos",  // SectionPopups
    L"Escuta",  // SectionListening
    L"Processamento",  // SectionProcessing
    L"Complemento",  // AddOnSection
    L"Escolha o que aparece aqui",  // MixerCardsTip
    L"Nada foi escolhido para esta coluna.",  // MixerCardsEmpty
    L"Mostrar na bandeja",  // TrayIconShown
    L"Sem o ícone, o OpenChatMix continua funcionando, inclusive atalhos e avisos: inicie-o de novo para abri-lo.",  // TrayIconShownHint
    L"Ações rápidas",  // QuickActions
    L"Cartões",  // MixerCardsSection
    L"Ligado",  // OptOn
    L"Ações rápidas no Mixer",  // MixerColumn
    L"Em uma janela larga: opções das configurações, do microfone e dos dispositivos ao lado do ChatMix e dos grupos.",  // MixerColumnHint
    L"Tempo limite da tela",  // ScreenTimeout
    L"Após o tempo limite",  // ScreenTimeoutMode
    L"Escurecer",  // OptDim
    L"Som de app",  // SectionAppSound
    L"Adicionar o som de um app",  // MicAppSound
    L"Os outros ouvem o app junto com a sua voz; os efeitos do microfone não o afetam. Desative a supressão de ruído no Discord, ou ele trata a música como ruído.",  // MicAppSoundHint
    L"App",  // MicAppSource
    L"Volume para os outros",  // MicAppLevel
    L"Mais baixo enquanto falo",  // MicAppDuck
    L"Som de app no microfone",  // MicAppToggle
    L"O Windows não consegue gravar um único app aqui: é preciso o Windows 10 versão 2004 ou posterior.",  // MicAppUnavailable
    L"Aparece na tela do headset quando não há som, para evitar burn-in no OLED. O som ou uma mudança no OpenChatMix trazem de volta a tela normal; o dial não.",  // IdleHintSilentKnob
    L"Aparece na tela do headset mesmo com som, para evitar burn-in no OLED. Uma mudança no OpenChatMix ou o atalho da proteção de tela trazem de volta a tela normal até o tempo de espera passar de novo; o dial não.",  // IdleHintWhileSoundSilentKnob
    L"Enquanto a imagem muda rápido, como em “Estrelas” ou em um GIF rápido, a estação base ignora o próprio dial e os botões. Os do headset continuam funcionando.",  // IdleFastHint
    L"Barras que seguem o som preenchem toda a tela do headset, como um equalizador. Enquanto isso, a estação base ignora o próprio dial e os botões; os do headset continuam funcionando. As telas dos complementos, como as mensagens do Discord, aparecem por cima.",  // VisualizerHintSilentKnob
    L"Este é o tempo limite da própria estação base, e o som não o impede. Enquanto a proteção de tela do OpenChatMix aparece, a estação base não inicia a dela. Se “Iniciar após” for maior que “Tempo limite da tela”, a estação base age primeiro.",  // ScreenTimeoutHint
    L"Liga e desliga o efeito DTS que o SteelSeries GG instala no Windows e, com ele, o ícone na estação base. O GG pode ficar fechado. Sem esse efeito, só o ícone muda.",  // SurroundHint
    L"Perfil surround",  // SurroundProfile
    L"Perfil estéreo",  // StereoProfile
    L"Reforço de graves",  // BassEnhancement
    L"Reforço de diálogos",  // DialogueEnhancement
    L"Estúdio",  // OptStudio
    L"Cinema",  // OptCinema
    L"Padrão",  // OptDefault
    L"Sala pequena",  // OptSmallRoom
    L"Sala grande",  // OptLargeRoom
    L"Experimental, ainda não testado em um headset. O perfil surround vale para som 5.1 e 7.1; o perfil estéreo, para dois canais. Onde nada está selecionado, vale a escolha feita no GG: o OpenChatMix não consegue lê-la.",  // DtsHint
};
static_assert(IsComplete(kPortuguese), "every Text needs a translation");

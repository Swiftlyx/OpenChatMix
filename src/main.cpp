#include <windows.h>

#include <dbt.h>
#include <hidsdi.h>
#include <objbase.h>
#include <shellapi.h>
#include <tlhelp32.h>
#include <windowsx.h>
#include <wtsapi32.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <ctime>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <span>
#include <string>
#include <tuple>

#include "app.h"
#include "app_info.h"
#include "app_routing.h"
#include "audio_bridge.h"
#include "audio_devices.h"
#include "chatmix_device.h"
#include "hang_watch.h"
#include "headset.h"
#include "hid_probe.h"
#include "i18n.h"
#include "icon.h"
#include "idle_animations.h"
#include "log.h"
#include "mic_chain.h"
#include "oled.h"
#include "output_priority.h"
#include "parametric_eq.h"
#include "plugin_host.h"
#include "reorder.h"
#include "resource.h"
#include "session_mixer.h"
#include "addon_events.h"
#include "audio_tap.h"
#include "media_sessions.h"
#include "visualizer.h"
#include "addon_icons.h"
#include "addon_options.h"
#include "addon_screens.h"
#include "addons.h"
#include "gg_dts.h"
#include "gg_screen.h"
#include "settings.h"
#include "settings_transfer.h"
#include "stream_watch.h"
#include "ui/osd.h"
#include "ui/tray_flyout.h"
#include "ui/panel.h"
#include "ui/spring.h"
#include "ui/theme.h"
#include "updater.h"
#include "version.h"

namespace {

constexpr UINT kTrayId = 1;
constexpr int kHotkeyIdBase = 1;
// The step of the group volume hotkeys in percent; a press lands on a multiple of it.
constexpr int kVolumeHotkeyStep = 5;
constexpr UINT_PTR kTimerReconnect = 1;
constexpr UINT_PTR kTimerRebindAudio = 2;
constexpr UINT_PTR kTimerGgWatch = 3;
constexpr UINT_PTR kTimerSaveHeadset = 4;
constexpr UINT_PTR kTimerCommitHeadset = 5;
constexpr UINT_PTR kTimerRoutingRetry = 6;
constexpr UINT_PTR kTimerIdleScreen = 7;
constexpr UINT_PTR kTimerVerifyHeadset = 8;
constexpr UINT_PTR kTimerDucking = 9;
constexpr UINT_PTR kTimerSaveSettings = 10;
constexpr UINT_PTR kTimerSendLevels = 11;
constexpr UINT_PTR kTimerUpdateCheck = 12;
constexpr UINT_PTR kTimerMicRetry = 13;
constexpr UINT_PTR kTimerSavePlugins = 14;
constexpr UINT_PTR kTimerTrayMotion = 15;
constexpr UINT_PTR kTimerTrayCard = 16;
constexpr UINT_PTR kTimerAddOnScreen = 17;
constexpr UINT_PTR kTimerOutputBattery = 18;
constexpr UINT_PTR kTimerSendEqualizer = 19;
constexpr UINT_PTR kTimerOutputSound = 20;
constexpr UINT_PTR kTimerAudioUse = 21;
constexpr UINT_PTR kTimerProfileHeadset = 22;
constexpr UINT_PTR kTimerHeadsetQueue = 23;
constexpr UINT kStartupLightDelayMs = 150;  // Settle time after device.Start() before pushing saved light zones.
constexpr UINT kTrayFrameMs = 15;  // About one frame of a 60 Hz display; the tray needs no more.
constexpr UINT kMicRetryMs = 3000;
constexpr UINT kSavePluginsMs = 60 * 1000;  // Plugin settings are kept safe while their windows are used.
constexpr UINT kFirstUpdateCheckMs = 60 * 1000;      // Leaves the start to the headset and audio.
constexpr UINT kUpdateTimerMs = 60 * 60 * 1000;      // Looks hourly whether a day has passed.
constexpr long long kUpdateIntervalSeconds = 24 * 60 * 60;
constexpr DWORD kUpdateWaitMs = 15000;               // The updated instance waits this long for the old one.
constexpr UINT kDuckingTickMs = 100;
constexpr ULONGLONG kDuckingHoldMs = 600;  // Chat counts as active this long after its last sound.
constexpr float kChatActivePeak = 0.02f;   // About -34 dBFS.
constexpr UINT kSaveSettingsDelayMs = 400;  // Edits such as equalizer drags are saved once they settle.
constexpr wchar_t kGlyphMute = 0xE74F;
constexpr wchar_t kGlyphChat = 0xE8BD;
constexpr wchar_t kGlyphGame = 0xE7FC;
constexpr wchar_t kGlyphMedia = 0xE767;  // Volume, as the Media group.
constexpr wchar_t kGlyphAux = 0xF0E2;    // GridView, as the Aux group.
constexpr wchar_t kGlyphSpeakers = 0xE7F5;
constexpr wchar_t kGlyphMicrophone = 0xE720;
constexpr wchar_t kGlyphScreensaver = 0xE7F4;  // TVMonitor.
constexpr wchar_t kGlyphHeadset = 0xE7F6;
constexpr ULONGLONG kNoiseNoticeMs = 2500;  // How long the base station screen shows a new noise control mode.
constexpr ULONGLONG kNoiseButtonMs = 300;   // The longest gap between the level and the mode of a button press.
constexpr wchar_t kGlyphBattery0 = 0xEBA0;  // EBA0..EBAA: battery 0-100% in steps of 10.
constexpr wchar_t kGlyphTrayOpen = 0xF4C3;
constexpr wchar_t kGlyphTrayWindow = 0xE8A7;  // OpenInNewWindow.
constexpr wchar_t kGlyphTrayPanel = 0xE73F;   // BackToWindow.
constexpr wchar_t kGlyphTraySettings = 0xE713;
constexpr wchar_t kGlyphTrayReconnect = 0xE72C;
constexpr wchar_t kGlyphTrayStartup = 0xE770;
constexpr wchar_t kGlyphTrayQuit = 0xE7E8;
constexpr UINT kSaveHeadsetDelayMs = 1000;
constexpr UINT kCommitHeadsetDelayMs = 600;  // Device save commands write flash; wait until edits settle.
constexpr UINT kRoutingRetryMs = 3000;
constexpr UINT kReconnectDelayMs = 1500;  // Lets all interfaces of a freshly plugged device enumerate.
constexpr UINT kResumeDelayMs = 3000;     // Headsets re-enumerate after sleep.
constexpr UINT kRebindDelayMs = 500;      // Coalesces bursts of endpoint notifications.
// A device that connected this recently and became the default was made so by Windows or its driver; Bluetooth
// devices may take a moment after they appear.
constexpr ULONGLONG kArrivalSwitchMs = 5000;
constexpr UINT kGgWatchMs = 5000;
constexpr UINT kIdleCheckMs = 250;
constexpr UINT kOutputBatteryPollMs = 60000;  // A Bluetooth output's battery, as Windows reports it.
// Another output brings its own sound settings once it has stayed this long, so a headset that drops out for a moment
// keeps its plugins loaded.
constexpr UINT kOutputSoundDelayMs = 3000;
// A headset that connects while a game runs gets the profile's equalizer preset once its own state has been read.
constexpr UINT kProfileHeadsetDelayMs = 2000;
// With Let the computer sleep: how often apps that play or record are looked for, more often while something waits
// to start again, and how long the streams of virtual device mode and the microphone processing stay open after the
// last of them stopped.
constexpr UINT kAudioUseCheckMs = 1000;
constexpr UINT kAudioResumeCheckMs = 100;
constexpr ULONGLONG kAudioIdleMs = 60 * 1000;
constexpr ULONGLONG kIdlePreviewMs = 8000;  // A newly chosen animation shows right away for this long.
constexpr float kSilencePeak = 0.0001f;     // About -80 dBFS.
constexpr wchar_t kSurroundEffect[] = L"DTS";  // In the name of the audio enhancement behind the surround switch.
// SteelSeries GG's apps draw on the same display; the screensaver holds still while they show something, for as
// long as GG's own settings show it, with a margin.
constexpr ULONGLONG kGgMessageMs = 6000;  // Discord: a message's title and text 2 s each, a voice event 3 s.
constexpr ULONGLONG kGgTrackMs = 3500;    // Now Playing and Spotify: the track for 3 s.
constexpr ULONGLONG kGgFrameMs = 1000;    // Audio Visualizer: frames follow each other while sound plays.
constexpr ULONGLONG kVisualizerLingerMs = 2000;  // The visualizer stays this long after the sound or media stops.
// The GameDAC's own screen after the headset or the app is used, before the visualizer or the screensaver turned on
// by the hotkey come back.
constexpr ULONGLONG kDisplayYieldMs = 3000;
constexpr ULONGLONG kMediaCheckMs = 1000;        // How often Windows is asked whether media plays.
// The headset is asked for its settings again after changes, so the panel shows what it really applied.
constexpr UINT kVerifyAfterCommandMs = 500;
constexpr UINT kVerifyAfterDialMs = 1500;
constexpr UINT kVerifyAfterBalanceMs = 600;
// The GameDAC can miss balance commands that follow each other closely, e.g. while the slider is dragged.
constexpr ULONGLONG kLevelsSendGapMs = 40;
// A dragged band of a parametric headset equalizer goes out at most this often; each update is a whole report.
constexpr ULONGLONG kEqualizerSendGapMs = 60;
constexpr DWORD kLegacyExitTimeoutMs = 3000;

// SteelSeries GG takes over the headset while any of these run.
constexpr const wchar_t* kGgProcesses[] = {L"SteelSeriesGG.exe", L"SteelSeriesEngine.exe", L"SteelSeriesSonar.exe"};

// Discord itself: its sound and its taskbar flashes come with what GG's Discord app shows.
constexpr const wchar_t* kDiscordApps[] = {L"Discord.exe", L"DiscordPTB.exe", L"DiscordCanary.exe"};

struct GgScreenApps {
    bool discord = false;     // Messages, and who talks in a voice channel.
    bool track = false;       // The track, once playback starts.
    bool visualizer = false;  // Bars that follow the sound while it plays.
    std::wstring names;

    bool Any() const { return discord || track || visualizer; }
    bool operator==(const GgScreenApps&) const = default;
};

class Host final : public ui::PanelHost {
public:
    void OnBalanceChanged(int steps) override;
    void OnGroupChanged(const ui::AppItem& app, AppGroup group) override;
    void OnAppRemoved(const ui::AppItem& app) override;
    std::vector<ui::AppItem> RunningApps() override;
    std::wstring AppName(const std::wstring& path) override;
    void OnHotkeyRecording(bool active) override;
    void OnHotkeyChanged(int action, Hotkey hotkey) override;
    void OnAutostartChanged(bool enabled) override;
    void OnLanguageChanged(Language language) override;
    void OnWarningDismissed() override;
    void OnHeadsetSetting(uint8_t command, int value) override;
    void OnLightColor(uint8_t zone, uint32_t rgb) override;
    void OnEqualizerPreset(int index) override;
    void OnEqualizerCurve(const EqCurve& curve) override;
    void OnEqualizerFilters(const EqFilters& filters) override;
    void OnExtraEqualizerPreset(ExtraEqualizer which, int index) override;
    void OnExtraEqualizerCurve(ExtraEqualizer which, const EqCurve& curve) override;
    void OnRoutingEnabled(bool enabled) override;
    void OnRoutingDevice(ui::RoutingSlot slot, const std::wstring& id) override;
    void OnRoutingMove(ui::RoutingSlot slot, size_t from, size_t to) override;
    void OnRoutingExclude(ui::RoutingSlot slot, const std::wstring& id, bool excluded) override;
    void OnRoutingManage(bool enabled) override;
    void OnIdleAnimation(IdleAnimationKind animation) override;
    void OnIdleDelay(int seconds) override;
    void OnIdleImage(const std::wstring& path) override;
    void OnIdleTest() override;
    void OnIdleBluetoothIcon(IconCorner corner) override;
    void OnAddOnPreview(const std::wstring& path, const std::wstring& event) override;
    void OnSettingsEdit(const std::function<void(Settings&)>& edit) override;
    std::vector<AudioEndpoint> PlaybackDevices() override;
    std::vector<AudioEndpoint> RecordingDevices() override;
    void OnPluginAdd(EqChannel channel, const std::wstring& path) override;
    void OnPluginRemove(EqChannel channel, size_t index) override;
    void OnPluginMove(EqChannel channel, size_t from, size_t to) override;
    void OnPluginEditor(EqChannel channel, size_t index) override;
    void OnPluginDeepFilter(EqChannel channel, size_t index, const DeepFilterSettings& settings) override;
    void OnPluginNvidiaAfx(EqChannel channel, size_t index, const NvidiaAfxSettings& settings) override;
    void OnDeviceChoose(ui::DeviceList list, const std::wstring& id) override;
    void OnDeviceMove(ui::DeviceList list, size_t from, size_t to) override;
    void OnDeviceExclude(ui::DeviceList list, const std::wstring& id, bool excluded) override;
    void OnCheckForUpdates() override;
    void OnInstallUpdate() override;
    void OnOpenReleasePage() override;
    void OnQuit() override;
    bool OnSettingsExport(const std::wstring& path) override;
    bool OnSettingsImport(const std::wstring& path) override;
    bool OnPortableChanged(bool portable) override;
    ui::Meters ReadMeters() override;
};

// The tray icon on springs: the bars follow the levels and morph to and from the balanced mark.
struct TrayMotion {
    float game = 100.0f;
    float gameVelocity = 0.0f;
    float chat = 100.0f;
    float chatVelocity = 0.0f;
    float morph = 0.0f;  // 0 the bars, 1 the mark.
    float morphVelocity = 0.0f;
    BalancedIcon mark = BalancedIcon::Bars;  // The mark the bars morph into or out of.
    bool running = false;
    LARGE_INTEGER last{};
};

// Loaded plugins of one chain, in the order of its settings; null for one that is switched off and where loading
// failed. Owned and destroyed on the plugin thread.
struct LoadedPlugins {
    std::vector<std::unique_ptr<AudioPlugin>> plugins;
    bool loaded = false;
    UINT32 rate = 0;  // The rate they were prepared for.
};

// The microphone chain and the virtual device channels.
constexpr EqChannel kPluginChains[] = {EqChannel::Mic, EqChannel::Game, EqChannel::Chat, EqChannel::Media,
                                       EqChannel::Aux};
constexpr EqChannel kOutputChains[] = {EqChannel::Game, EqChannel::Chat, EqChannel::Media, EqChannel::Aux};

struct App {
    HINSTANCE instance = nullptr;
    HWND window = nullptr;
    UINT taskbarCreated = 0;
    UINT shellHook = 0;  // RegisterShellHookWindow messages: a window flashed on the taskbar.
    HDEVNOTIFY deviceNotify = nullptr;
    HICON trayIcon = nullptr;
    // Whether OpenChatMix starts with Windows, once asked; see AutostartOn.
    std::optional<bool> autostart;
    std::wstring iniPath;
    Settings settings;
    ChatMixDevice device;
    ChatMixDevice chargingCase;  // The GameBuds' case beside them, for its battery.
    HidProbe probe;  // Logs unsupported SteelSeries headsets while the log is on.
    HangWatch hangWatch;  // Writes a dump when the window's thread hangs, while the log is on.
    SessionMixer mixer;
    Levels levels;
    std::array<bool, kHotkeyCount> hotkeyFailed{};
    bool hotkeysSuspended = false;
    HHOOK mouseHook = nullptr;  // Installed while the mouse wheel turns the balance.
    int wheelRemainder = 0;     // Wheel delta short of a whole notch, from high-resolution wheels.
    bool ggRunning = false;
    bool ggDismissed = false;  // The user hid the warning for the current GG session.
    bool ggNotified = false;   // The tray notification was shown for the current GG session.
    const HeadsetFeatures* features = nullptr;
    HeadsetState headset;
    AudioRouter router;
    bool routingDevicesAcquired = false;  // The Game and Chat devices were switched on for the running mode.
    bool routingDeviceError = false;
    // The playback device ChatMix works on while no SteelSeries headset is connected; empty if it is virtual.
    std::wstring outputId;
    std::wstring outputName;
    EndpointLink outputLink = EndpointLink::Unknown;
    int outputBattery = -1;  // Percent for a Bluetooth output that reports it; -1 otherwise.
    // Bluetooth headphones connected beside the device the status names, with their battery (-1 unknown).
    std::wstring companionId;
    std::wstring companionName;
    int companionBattery = -1;
    bool outputOnHeadset = false;  // The output is a device of the connected SteelSeries headset.
    // A headset that mixes by its dial plays the sound now, so the app's balance stays out of the way.
    bool headsetMixing = false;
    std::optional<Levels> dialLevels;  // Where the headset's dial was last reported.
    OledDisplay display;
    std::shared_ptr<IdleAnimation> idleAnimation;
    MicChain mic;
    LevelKeeper micLevels;
    PluginThread pluginThread;
    std::array<LoadedPlugins, std::size(kPluginChains)> plugins;  // By EqChannel.
    std::map<std::wstring, std::wstring> pluginNames;  // By path: names of plugins loaded since the start.
    std::wstring micInputId;    // The microphone the running chain records from.
    std::wstring micMonitorId;  // Where the running chain is listened to; empty when it is not.
    std::wstring micCableId;    // The recording side of the cable the chain plays into; empty when unknown.
    // Let the computer sleep: apps that play into the virtual devices or record the cable, and the streams paused
    // while there are none.
    StreamWatch streamWatch;
    ULONGLONG bridgeUseTick = 0;
    ULONGLONG micUseTick = 0;
    bool micPaused = false;
    std::set<std::wstring> knownOutputs;  // Connected playback devices at the last check.
    std::wstring lastOutput;              // The output in use at the last check.
    std::map<std::wstring, ULONGLONG> outputArrivals;  // Devices that connected lately, by the tick first seen.
    std::set<std::wstring> knownMics;                  // The same for the microphones.
    std::wstring lastMic;
    std::map<std::wstring, ULONGLONG> micArrivals;
    bool windowsSurroundOff = false;  // The DTS effect of the headset is switched off in Windows.
    ULONGLONG lastSoundTick = 0;
    ULONGLONG lastActivityTick = 0;  // Changes made in OpenChatMix that the headset display shows.
    ULONGLONG whileSoundTick = 0;    // "Keep on while sound plays" turned on: the delay counts from here at the earliest.
    ULONGLONG idlePreviewStart = 0;
    ULONGLONG idlePreviewUntil = 0;
    bool idlePinned = false;  // Turned on by the hotkey: shows despite sound until the hotkey is pressed again.
    bool idleManual = false;  // Started by the Test button: shows despite sound until idleManualUntil.
    ULONGLONG idleManualUntil = 0;
    ULONGLONG idleHoldStart = 0;    // Something SteelSeries GG shows holds the screensaver still...
    ULONGLONG idleHoldUntil = 0;    // ...until this tick.
    GgScreenApps ggScreen;          // GG's apps that may draw on the headset display.
    std::vector<GgHelperProcess> ggHelpers;  // Their running helpers.
    GgScreenWatch ggWatch;
    // What OpenChatMix puts on the headset display: nothing (the GameDAC's own screen), the screensaver, the
    // visualizer or an add-on's idle screen. Add-on screens of events go over any of them.
    enum class DisplayShows { Device, Screensaver, Visualizer, AddOn } displayShows = DisplayShows::Device;
    std::shared_ptr<AudioTap> audioTap = std::make_shared<AudioTap>();
    std::string audioTapHears;  // What the log last said the visualizer hears.
    std::shared_ptr<IdleAnimation> visualizer;
    MediaSessions media;
    ULONGLONG mediaPlayingTick = 0;  // Last check that found media playing.
    ULONGLONG mediaCheckTick = 0;
    AddOnHost addOns;
    // The status line each add-on's program last sent (openchatmix_note), by its path in lower case.
    std::map<std::wstring, JsonValue> addOnNotes;
    AddOnScreens addOnScreens;
    std::optional<AddOnCard> addOnCard;  // On the display now.
    std::shared_ptr<AddOnIdleScreen> addOnIdleScreen = std::make_shared<AddOnIdleScreen>();
    bool addOnIdle = false;          // An add-on keeps an idle screen up to date.
    // The display shows the visualizer, or the add-on's screen in its place, for what plays; sound meanwhile does
    // not keep the add-on's screen waiting afterwards.
    bool playbackShown = false;
    ULONGLONG lastHeardSoundTick = 0;  // Sound while the display did not show for what plays.
    bool soundRun = false;             // Sound at every check since the last silence...
    ULONGLONG heardBeforeRun = 0;      // ...and lastHeardSoundTick before that run began.
    AddOnCard noticeCard;                // A notice of the app's own, shown over add-on screens until noticeUntil.
    ULONGLONG noticeUntil = 0;
    ULONGLONG noiseLevelTick = 0;        // When the headset last reported its ANC level by itself.
    bool idleShowing = false;
    std::optional<UpdateRelease> update;
    ui::UpdateView updateView;
    bool updateNotified = false;  // The tray already announced the available version.
    bool updateBalloon = false;   // The shown balloon is about the update.
    ULONGLONG levelsSentTick = 0;
    ULONGLONG equalizerSentTick = 0;
    std::optional<EqFilters> equalizerPending;  // Filters held back by kEqualizerSendGapMs.
    std::optional<EqCurve> chipPending;         // A sound chip's curve held back by kEqualizerSendGapMs.
    std::vector<std::vector<uint8_t>> pacedEqCommands;  // Of a curve, EqualizerSpec::curveGapMs apart.
    struct QueuedHeadsetCommand {
        std::vector<uint8_t> bytes;
        bool feature = false;
    };
    std::vector<QueuedHeadsetCommand> pacedHeadsetCommands;
    // What the dongle's sound chip plays (EqFormat::Chip); none until something was sent to it since it last forgot.
    std::optional<EqCurve> chipCurve;
    int equalizerPendingPreset = -1;            // The built-in preset they are, -1 for custom filters.
    bool levelsUnverified = false;  // The last balance sent is not confirmed by a state reply yet.
    bool commitPending = false;     // Settings were sent and the headset's save is still to come.
    AppRouting appRouting;
    std::map<std::wstring, std::wstring, NoCaseLess> routedNow;  // Executable -> device set this session ("" default).
    bool chatMuted = false;
    bool gameMuted = false;
    bool mediaMuted = false;
    bool auxMuted = false;
    float duck = 0.0f;  // Share of the ducking amount applied to the Game side, 0-1.
    ULONGLONG chatActiveTick = 0;
    bool batteryWarned = false;
    std::wstring activeProfile;  // Executable of the game profile in effect.
    // What a game profile replaced, put back when the game exits.
    struct ProfileRestore {
        std::optional<Levels> levels;
        std::optional<EqChannelSettings> gameEq;
        std::optional<EqChannelSettings> chatEq;
        std::optional<EqChannelSettings> mediaEq;
        std::optional<EqChannelSettings> auxEq;
        // The equalizer preset of each headset model before a profile changed it. A headset that is not connected
        // when the game exits keeps its entry until it connects again.
        std::map<uint16_t, int> headsetEq;
    } profileRestore;
    TrayMotion tray;
    Host host;
    std::unique_ptr<ui::Panel> panel;
    std::unique_ptr<ui::Osd> osd;
    std::unique_ptr<ui::TrayFlyout> trayFlyout;
    std::map<std::wstring, std::wstring, NoCaseLess> names;  // Executable path -> display name.
    bool cleanedUp = false;
};

App g_app;

void Save() {
    SaveSettings(g_app.iniPath, g_app.settings);
}

void ScheduleSave() {
    SetTimer(g_app.window, kTimerSaveSettings, kSaveSettingsDelayMs, nullptr);
}

uint32_t AccentSeed() {
    const AppearanceSettings& appearance = g_app.settings.appearance;
    return appearance.windowsAccent ? ui::WindowsAccentColor() : appearance.accent;
}

bool TaskbarIsLight() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return value != 0;
}

uint32_t PackRgb(D2D1_COLOR_F color) {
    auto channel = [](float v) { return static_cast<uint32_t>(std::lround(std::clamp(v, 0.0f, 1.0f) * 255.0f)); };
    return (channel(color.r) << 16) | (channel(color.g) << 8) | channel(color.b);
}

struct BatteryReading {
    int level = -1;  // Percent; -1 unknown.
    bool charging = false;
};

// The battery the panel and the tray show: the SteelSeries headset's while it is connected and switched on,
// otherwise a Bluetooth output's as Windows reports it.
BatteryReading CurrentBattery() {
    if (g_app.device.IsOpen()) {
        const HeadsetState& headset = g_app.headset;
        return headset.battery >= 0 && !headset.headsetOff ? BatteryReading{headset.battery, headset.charging}
                                                           : BatteryReading{};
    }
    return {g_app.outputBattery, false};
}

// Theme colors, or the taskbar's own text color for the monochrome icon.
LevelIconColors TrayColors() {
    const bool light = TaskbarIsLight();
    if (g_app.settings.appearance.tray == TrayStyle::Monochrome) {
        return light ? LevelIconColors{0x1F1F1F, 0x1F1F1F, 0x1F1F1F} : LevelIconColors{0xFFFFFF, 0xFFFFFF, 0xFFFFFF};
    }
    const ui::Palette palette = ui::MakePalette(AccentSeed(), !light, g_app.settings.appearance.chatAccent,
                                                g_app.settings.appearance.contrast);
    const float charge = std::max(0, CurrentBattery().level) / 100.0f;
    const D2D1_COLOR_F battery = g_app.settings.appearance.trayBattery == BatteryTint::Theme
                                     ? palette.primary
                                     : ui::BatteryColor(charge, !light);
    return {PackRgb(palette.primary), PackRgb(palette.tertiary), PackRgb(battery)};
}

std::wstring DisplayName(const std::wstring& path, const std::wstring& exe) {
    if (path.empty()) {
        return AppDisplayName(path, exe);
    }
    auto it = g_app.names.find(path);
    if (it == g_app.names.end()) {
        it = g_app.names.emplace(path, AppDisplayName(path, exe)).first;
    }
    return it->second;
}

std::wstring DeviceName() {
    if (g_app.device.IsOpen()) {
        return g_app.device.Model()->name;
    }
    return g_app.outputName.empty() ? T(Text::NoHeadset) : g_app.outputName;
}

std::wstring LevelsText() {
    return std::wstring(T(Text::Game)) + L" " + std::to_wstring(g_app.levels.game) + L"% · " + T(Text::Chat) + L" " +
           std::to_wstring(g_app.levels.chat) + L"%";
}

using ProcessSet = std::set<std::wstring, NoCaseLess>;

// helpers: also collects SteelSeries GG's running screen helpers.
ProcessSet RunningProcesses(std::vector<GgHelperProcess>* helpers = nullptr) {
    ProcessSet processes;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return processes;
    }
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    for (BOOL more = Process32FirstW(snapshot, &entry); more; more = Process32NextW(snapshot, &entry)) {
        processes.insert(entry.szExeFile);
        if (!helpers) {
            continue;
        }
        for (const GgScreenHelper& helper : kGgScreenHelpers) {
            if (_wcsicmp(helper.exe, entry.szExeFile) == 0) {
                helpers->push_back({entry.th32ProcessID, &helper});
            }
        }
    }
    CloseHandle(snapshot);
    return processes;
}

bool IsGgRunning(const ProcessSet& processes) {
    return std::any_of(std::begin(kGgProcesses), std::end(kGgProcesses),
                       [&](const wchar_t* name) { return processes.count(name) != 0; });
}

GgScreenApps FindGgScreenApps(const std::vector<GgHelperProcess>& helpers) {
    GgScreenApps apps;
    for (const GgScreenHelper& helper : kGgScreenHelpers) {
        if (std::none_of(helpers.begin(), helpers.end(),
                         [&](const GgHelperProcess& process) { return process.spec == &helper; })) {
            continue;
        }
        switch (helper.app) {
        case GgScreenApp::Discord: apps.discord = true; break;
        case GgScreenApp::Track: apps.track = true; break;
        case GgScreenApp::Visualizer: apps.visualizer = true; break;
        }
        apps.names += (apps.names.empty() ? L"" : L", ") + std::wstring(helper.name);
    }
    return apps;
}

bool IsDiscordApp(const std::wstring& exe) {
    return std::any_of(std::begin(kDiscordApps), std::end(kDiscordApps),
                       [&](const wchar_t* name) { return _wcsicmp(name, exe.c_str()) == 0; });
}

// What the tray icon moves toward: the levels, and the balanced mark while the balance is even. A new
// mark is reached through the bars: the current one first turns back into them.
void TrayTargets(float& game, float& chat, float& morph) {
    TrayMotion& tray = g_app.tray;
    game = static_cast<float>(g_app.levels.game);
    game = g_app.gameMuted ? 0.0f : game;
    chat = g_app.chatMuted ? 0.0f : static_cast<float>(g_app.levels.chat);
    const bool balanced = BalanceFromLevels(g_app.levels) == 0 && !g_app.chatMuted && !g_app.gameMuted;
    BalancedIcon wanted = balanced ? g_app.settings.appearance.balancedIcon : BalancedIcon::Bars;
    if (wanted == BalancedIcon::Battery && CurrentBattery().level < 0) {
        wanted = BalancedIcon::Bars;
    }
    morph = 0.0f;
    if (wanted != BalancedIcon::Bars && (tray.mark == wanted || tray.morph < 0.02f)) {
        tray.mark = wanted;
        morph = 1.0f;
    }
}

HICON TrayIconNow() {
    const TrayMotion& tray = g_app.tray;
    const BatteryReading reading = CurrentBattery();
    const BatteryMark battery{std::max(0, reading.level) / 100.0f, reading.charging};
    return CreateLevelIcon(GetSystemMetrics(SM_CXSMICON), tray.game, tray.chat, TrayColors(), tray.mark, tray.morph,
                           battery);
}

// Advances the tray springs by dt; returns whether they are still moving. With reduced motion, and
// for the first icon, everything jumps to its target.
bool StepTray(float dt) {
    TrayMotion& tray = g_app.tray;
    float game = 0.0f;
    float chat = 0.0f;
    float morph = 0.0f;
    TrayTargets(game, chat, morph);
    if (dt <= 0.0f || g_app.settings.appearance.reduceMotion) {
        tray.game = game;
        tray.chat = chat;
        tray.morph = morph;
        tray.gameVelocity = tray.chatVelocity = tray.morphVelocity = 0.0f;
        return false;
    }
    // Fast spatial springs, as Material 3 moves small components: quick, with a little life.
    ui::StepSpring(tray.game, tray.gameVelocity, game, ui::design::kSpringFastSpatial, dt);
    ui::StepSpring(tray.chat, tray.chatVelocity, chat, ui::design::kSpringFastSpatial, dt);
    ui::StepSpring(tray.morph, tray.morphVelocity, morph, ui::design::kSpringFastSpatial, dt);
    auto settled = [](float& value, float& velocity, float target, float epsilon) {
        if (std::fabs(value - target) < epsilon && std::fabs(velocity) < 20.0f * epsilon) {
            value = target;
            velocity = 0.0f;
            return true;
        }
        return false;
    };
    const bool gameSettled = settled(tray.game, tray.gameVelocity, game, 0.05f);
    const bool chatSettled = settled(tray.chat, tray.chatVelocity, chat, 0.05f);
    const bool morphSettled = settled(tray.morph, tray.morphVelocity, morph, 0.002f);
    // A mark that was left behind for a new one keeps the animation going until the new one is reached.
    float ignored = 0.0f;
    float wantedMorph = 0.0f;
    TrayTargets(ignored, ignored, wantedMorph);
    return !(gameSettled && chatSettled && morphSettled && wantedMorph == morph);
}

// Starts the tray animation toward the current targets, or shows them at once when the icon is new.
void MoveTray(bool jump = false) {
    TrayMotion& tray = g_app.tray;
    if (jump || g_app.settings.appearance.reduceMotion) {
        StepTray(0.0f);
        return;
    }
    if (!tray.running) {
        tray.running = true;
        QueryPerformanceCounter(&tray.last);
        SetTimer(g_app.window, kTimerTrayMotion, kTrayFrameMs, nullptr);
    }
}

// One animation frame: steps the springs by the time since the last one and shows the icon.
void TickTray() {
    TrayMotion& tray = g_app.tray;
    LARGE_INTEGER now{};
    LARGE_INTEGER frequency{};
    QueryPerformanceCounter(&now);
    QueryPerformanceFrequency(&frequency);
    const float dt = std::min(0.05f, static_cast<float>(now.QuadPart - tray.last.QuadPart) / frequency.QuadPart);
    tray.last = now;
    const bool moving = StepTray(dt);
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = g_app.window;
    data.uID = kTrayId;
    data.uFlags = NIF_ICON;
    HICON icon = TrayIconNow();
    data.hIcon = icon;
    if (Shell_NotifyIconW(NIM_MODIFY, &data)) {
        if (g_app.trayIcon) {
            DestroyIcon(g_app.trayIcon);
        }
        g_app.trayIcon = icon;
    } else if (icon) {
        DestroyIcon(icon);
    }
    if (!moving) {
        tray.running = false;
        KillTimer(g_app.window, kTimerTrayMotion);
    }
}

// The device for the tray: the battery follows the headset's name while it reports one, as in
// "Arctis Nova 7 · 85% · charging".
std::wstring TrayDeviceText() {
    std::wstring device = DeviceName();
    if (const BatteryReading battery = CurrentBattery(); battery.level >= 0) {
        device += L" · " + std::to_wstring(battery.level) + L"%";
        if (battery.charging) {
            device += std::wstring(L" · ") + T(Text::Charging);
        }
        if (g_app.device.IsOpen() && g_app.headset.spareBattery >= 0) {
            const Text spare = g_app.features && g_app.features->chargingCase ? Text::CaseBattery : Text::SpareBattery;
            device += std::wstring(L" · ") + T(spare) + L" " + std::to_wstring(g_app.headset.spareBattery) + L"%";
        }
    }
    return device;
}

// A second pair of headphones for the tray, as in "QCY H3 PRO · 80%"; empty while there is none.
std::wstring CompanionText() {
    std::wstring text = g_app.companionName;
    if (!text.empty() && g_app.companionBattery >= 0) {
        text += L" · " + std::to_wstring(g_app.companionBattery) + L"%";
    }
    return text;
}

RECT TrayIconRect() {
    RECT rect{};
    if (!ui::TrayIconRect(g_app.window, kTrayId, rect)) {
        POINT cursor{};
        GetCursorPos(&cursor);
        rect = {cursor.x, cursor.y, cursor.x + 1, cursor.y + 1};
    }
    return rect;
}

// The hover card over the tray icon; not while the panel or the menu is open.
void ShowTrayCard() {
    if (g_app.panel->IsVisible() || g_app.trayFlyout->MenuVisible()) {
        return;
    }
    ui::TrayFlyout::Card card;
    card.device = TrayDeviceText();
    card.companion = CompanionText();
    card.game = g_app.levels.game;
    card.chat = g_app.levels.chat;
    card.chatMuted = g_app.chatMuted;
    card.gameMuted = g_app.gameMuted;
    if (g_app.device.IsOpen()) {
        card.micMuted = g_app.headset.micMuted;
    }
    g_app.trayFlyout->ShowCard(TrayIconRect(), card);
}

void RemoveTray();

void UpdateTray(DWORD action) {
    // Switched off, the icon goes and stays away; a second start of OpenChatMix opens it instead.
    if (!g_app.settings.appearance.trayIcon) {
        if (g_app.trayIcon) {
            RemoveTray();
        }
        return;
    }
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = g_app.window;
    data.uID = kTrayId;
    // Without NIF_SHOWTIP the shell sends NIN_POPUPOPEN and the app shows its own card. The tip text
    // goes only with the first NIM_ADD, for screen readers: later updates of it make the Windows 11
    // taskbar draw an empty tooltip next to the card.
    data.uFlags = NIF_MESSAGE | NIF_ICON | (action == NIM_ADD ? NIF_TIP : 0);
    data.uCallbackMessage = WM_APP_TRAY;
    // A new tray icon shows the current state at once; later changes animate.
    MoveTray(action == NIM_ADD);
    HICON icon = TrayIconNow();
    data.hIcon = icon;
    const std::wstring companion = CompanionText();
    const std::wstring device = TrayDeviceText() + (companion.empty() ? L"" : L"\n" + companion);
    const std::wstring tip = std::wstring(kAppName) + L"\n" + device + L"\n" + LevelsText();
    wcsncpy_s(data.szTip, tip.c_str(), _TRUNCATE);

    bool shown = Shell_NotifyIconW(action, &data) != FALSE;
    // At logon the shell may not be ready yet; TaskbarCreated triggers another NIM_ADD later.
    if (!shown && action == NIM_MODIFY) {
        action = NIM_ADD;
        shown = Shell_NotifyIconW(NIM_ADD, &data) != FALSE;
    }
    if (shown && action == NIM_ADD) {
        data.uVersion = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, &data);
    }
    if (g_app.trayIcon) {
        DestroyIcon(g_app.trayIcon);
    }
    g_app.trayIcon = icon;
    if (g_app.trayFlyout && g_app.trayFlyout->CardVisible()) {
        ShowTrayCard();
    }
}

void RemoveTray() {
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = g_app.window;
    data.uID = kTrayId;
    Shell_NotifyIconW(NIM_DELETE, &data);
    if (g_app.trayIcon) {
        DestroyIcon(g_app.trayIcon);
        g_app.trayIcon = nullptr;
    }
}

// How the headset reaches the computer, shown beside its name: by model for a SteelSeries headset, as
// Windows tells it for other devices. Empty while that is unknown or a wireless headset is off.
std::wstring ConnectionText() {
    if (g_app.device.IsOpen()) {
        const DeviceFamily family = g_app.device.Model()->family;
        if (family == DeviceFamily::NovaProWired || family == DeviceFamily::ArctisPro ||
            family == DeviceFamily::ArctisProGameDac || family == DeviceFamily::Nova3 ||
            family == DeviceFamily::Arctis5) {
            return L"USB";
        }
        if (g_app.headset.headsetOff) {
            return {};
        }
        if (family == DeviceFamily::Nova3PWireless) {
            switch (g_app.headset.wirelessSource) {
            case WirelessSource::Bluetooth: return L"Bluetooth";
            case WirelessSource::Dongle: return T(Text::Link24Ghz);
            case WirelessSource::Unknown: return {};
            }
        }
        // The Nova Pro Wireless also plays from a Bluetooth device at the same time.
        std::wstring text = T(Text::Link24Ghz);
        if (g_app.headset.bluetooth == BluetoothState::Connected) {
            text += L" + BT";
        }
        return text;
    }
    if (g_app.outputName.empty()) {
        return {};
    }
    switch (g_app.outputLink) {
    case EndpointLink::Usb:
        return L"USB";
    case EndpointLink::Bluetooth:
        return L"Bluetooth";
    case EndpointLink::Jack:
        return T(Text::LinkJack);
    case EndpointLink::Hdmi:
        return L"HDMI";
    case EndpointLink::Spdif:
        return L"S/PDIF";
    case EndpointLink::Unknown:
        break;
    }
    return {};
}

void PublishAddOnStatus();
bool BalanceInApp();

void UpdateStatus() {
    PublishAddOnStatus();
    std::wstring detail;
    if (g_app.device.IsOpen()) {
        switch (g_app.device.CurrentDialMode()) {
        case DialMode::ChatMix:
            detail = T(Text::DialChatMix);
            break;
        case DialMode::Volume:
            detail = T(Text::DialVolume);
            break;
        case DialMode::Unknown:
            break;
        }
        // A headset without a dial (Arctis 1, 7X, 7P) takes the balance from the hotkeys and the panel, and so does one
        // whose dial the app cannot read once its balance is set to come from the app.
        const DeviceModel& model = *g_app.device.Model();
        if ((!MixesInHeadset(model) && !ReportsDial(model)) || BalanceInApp()) {
            detail = T(Text::HotkeysOnly);
        }
    }
    // Other headsets and speakers have no dial: their name shows with the hint that hotkeys drive the balance.
    const bool other = !g_app.device.IsOpen() && !g_app.outputName.empty();
    if (other) {
        detail = T(Text::HotkeysOnly);
    }
    const std::wstring device = g_app.device.IsOpen() || other ? DeviceName() : T(Text::NoHeadsetStatus);
    const bool warn = g_app.ggRunning && g_app.device.IsOpen() && g_app.settings.warnGg && !g_app.ggDismissed;
    g_app.panel->SetStatus(device, detail, ConnectionText(), g_app.device.IsOpen() || other,
                           warn ? T(Text::GgRunning) : L"");
    // Bluetooth headphones beside it take a line of their own; the dots tell which of the two plays.
    ui::CompanionView companion;
    if ((g_app.device.IsOpen() || other) && !g_app.companionName.empty()) {
        companion.name = g_app.companionName;
        companion.connection = L"Bluetooth";
        companion.battery = g_app.companionBattery;
        companion.inUse = g_app.outputId == g_app.companionId;
        companion.headsetInUse = g_app.device.IsOpen() ? g_app.outputOnHeadset : !g_app.outputId.empty();
    }
    g_app.panel->SetCompanion(companion);
    UpdateTray(NIM_MODIFY);
}

// Tray notification, once per GG session, only when GG can actually interfere with a headset.
void NotifyGg() {
    if (!g_app.ggRunning || !g_app.device.IsOpen() || !g_app.settings.warnGg || g_app.ggNotified) {
        return;
    }
    g_app.ggNotified = true;
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = g_app.window;
    data.uID = kTrayId;
    data.uFlags = NIF_INFO;
    data.dwInfoFlags = NIIF_WARNING | NIIF_RESPECT_QUIET_TIME;
    wcsncpy_s(data.szInfoTitle, T(Text::GgBalloonTitle), _TRUNCATE);
    wcsncpy_s(data.szInfo, T(Text::GgBalloonText), _TRUNCATE);
    Shell_NotifyIconW(NIM_MODIFY, &data);
}

// Reads whether the DTS effect behind the surround switch is off in Windows, which the DTS switch of GG does not change.
// Without such an effect only the base station's icon counts.
void ReadWindowsSurround() {
    bool off = false;
    bool found = false;
    if (g_app.features && g_app.features->windowsSurround && g_app.device.Model()) {
        for (const auto& endpoint : ListRenderEndpoints()) {
            if (IsModelAudio(*g_app.device.Model(), endpoint.steelSeriesProductId) &&
                AudioEnhancementName(endpoint.id).find(kSurroundEffect) != std::wstring::npos) {
                found = true;
                off = off || !AudioEnhancementsOn(endpoint.id);
            }
        }
    }
    g_app.headset.dtsEffect = found;
    if (off != g_app.windowsSurroundOff) {
        g_app.windowsSurroundOff = off;
        Log("surround: the DTS effect is %s in Windows", off ? "off" : "on");
    }
}

void PushHeadset() {
    PublishAddOnStatus();
    if (!g_app.device.IsOpen()) {
        // Without a SteelSeries headset only a Bluetooth output's battery shows.
        HeadsetState output;
        output.battery = g_app.outputBattery;
        g_app.panel->SetHeadset(L"", nullptr, output);
        return;
    }
    const bool visible = g_app.features && g_app.features->HasSettings();
    HeadsetState shown = g_app.headset;
    if (g_app.windowsSurroundOff && g_app.features && g_app.features->windowsSurround) {
        // The icon alone does not change the sound, so the switch shows off and turns both on again.
        shown.values[g_app.features->windowsSurround] = 0;
    }
    g_app.panel->SetHeadset(g_app.device.Model()->name, visible ? g_app.features : nullptr, shown);
}

void ScheduleHeadsetSave() {
    SetTimer(g_app.window, kTimerSaveHeadset, kSaveHeadsetDelayMs, nullptr);
}

void SaveHeadset() {
    if (g_app.device.IsOpen() && g_app.features) {
        SaveHeadsetState(g_app.iniPath, g_app.device.Model()->productId, *g_app.features, g_app.headset);
    }
}

void CheckIdleScreen();

// Something changed that the headset display shows; the screensaver makes way for it.
void NoteActivity() {
    g_app.lastActivityTick = GetTickCount64();
    if (g_app.display.IsPlaying()) {
        CheckIdleScreen();
    }
}

void ScheduleHeadsetVerify(UINT delayMs) {
    if (g_app.features && g_app.features->stateQuery) {
        SetTimer(g_app.window, kTimerVerifyHeadset, delayMs, nullptr);
    }
}

// Sends a native setting and asks the headset to keep it; feature: as a feature report (Nova Elite equalizer).
void SendHeadsetCommand(std::span<const uint8_t> command, bool feature = false) {
    // The screensaver gives the display back first, so the change shows on it.
    NoteActivity();
    if (feature) {
        g_app.device.SendFeature(command);
    } else {
        g_app.device.SendCommand(command);
    }
    if (g_app.features && !g_app.features->save.empty()) {
        const unsigned delay = g_app.features->saveDelayMs ? g_app.features->saveDelayMs : kCommitHeadsetDelayMs;
        SetTimer(g_app.window, kTimerCommitHeadset, delay, nullptr);
        g_app.commitPending = true;
        // A save that waits for the changes to settle is counted down on the equalizer.
        if (g_app.features->saveDelayMs && g_app.panel) {
            g_app.panel->SetHeadsetSaving(GetTickCount64() + delay, delay);
        }
    }
    ScheduleHeadsetVerify(kVerifyAfterCommandMs);
}

// Sends the balance at most every kLevelsSendGapMs; the latest value always goes out.
void SendDeviceLevels() {
    const ULONGLONG now = GetTickCount64();
    const ULONGLONG since = now - g_app.levelsSentTick;
    if (since < kLevelsSendGapMs) {
        SetTimer(g_app.window, kTimerSendLevels, static_cast<UINT>(kLevelsSendGapMs - since), nullptr);
        return;
    }
    KillTimer(g_app.window, kTimerSendLevels);
    g_app.levelsSentTick = now;
    g_app.device.SetLevels(g_app.levels);
    g_app.levelsUnverified = g_app.features && g_app.features->stateQuery;
    ScheduleHeadsetVerify(kVerifyAfterBalanceMs);
}

// A state reply shows the balance the GameDAC applied; a missed command is sent once more.
void VerifyDeviceLevels(int game, int chat) {
    if (!g_app.levelsUnverified) {
        return;
    }
    g_app.levelsUnverified = false;
    auto step = [](int value) { return std::lround((100 - value) * kBalanceSteps / 100.0); };
    if (step(game) == step(g_app.levels.game) && step(chat) == step(g_app.levels.chat)) {
        return;
    }
    Log("balance %d/%d not applied by the device (%d/%d), sent again", g_app.levels.game, g_app.levels.chat, game, chat);
    g_app.levelsSentTick = GetTickCount64();
    g_app.device.SetLevels(g_app.levels);
}

// Queues a command for a headset that takes them only HeadsetFeatures::commandGapMs apart. initialDelayMs: the wait
// before the first one when the queue is empty; 0 for that gap.
void QueueHeadsetCommand(std::vector<uint8_t> bytes, bool feature = false, UINT initialDelayMs = 0) {
    const bool wasEmpty = g_app.pacedHeadsetCommands.empty();
    g_app.pacedHeadsetCommands.push_back({std::move(bytes), feature});
    if (wasEmpty) {
        SetTimer(g_app.window, kTimerHeadsetQueue, initialDelayMs ? initialDelayMs : g_app.features->commandGapMs,
                 nullptr);
    }
}

void CommitHeadset() {
    KillTimer(g_app.window, kTimerCommitHeadset);
    g_app.commitPending = false;
    if (!g_app.features) {
        return;
    }
    for (const auto& command : g_app.features->save) {
        if (g_app.features->commandGapMs) {
            QueueHeadsetCommand(std::vector<uint8_t>(command.bytes, command.bytes + command.length));
        } else {
            g_app.device.SendCommand(std::span<const uint8_t>(command.bytes, command.length));
        }
    }
    if (g_app.features->saveDelayMs && g_app.panel) {
        g_app.panel->SetHeadsetSaved();
    }
}

// Whether popups show, warnings aside, and in which corner of the screen.
void ApplyPopupSettings() {
    const PopupCorner corner = g_app.settings.popupCorner;
    g_app.osd->SetEnabled(g_app.settings.popups);
    g_app.osd->SetPlacement(corner == PopupCorner::TopLeft || corner == PopupCorner::BottomLeft,
                            corner == PopupCorner::BottomLeft || corner == PopupCorner::BottomRight);
}

// The dongle's sound chip (EqFormat::Chip): its first curve after it forgot goes out whole, later ones with the bands
// that changed. It keeps nothing, so there is nothing to save on the headset either.
void SendChipEqualizer(const EqCurve& curve) {
    const EqualizerSpec& eq = g_app.features->equalizer;
    for (int band = 0; band < eq.Bands(); ++band) {
        if (g_app.chipCurve && (*g_app.chipCurve)[band] == curve[band]) {
            continue;
        }
        const int steps = std::clamp<int>(curve[band], -eq.range, eq.range);
        for (const std::vector<uint8_t>& command : ChipBandCommands(eq, band, steps / 2.0f)) {
            g_app.device.SendCommand(command);
        }
    }
    if (const std::vector<uint8_t> commit = ChipCommit(eq); !commit.empty()) {
        g_app.device.SendCommand(commit);
    }
    g_app.chipCurve = curve;
}

void SendEqualizerCurve(const EqCurve& curve) {
    const EqualizerSpec& eq = g_app.features->equalizer;
    // Fourteen writes a band: a drag reaches the chip at most every kEqualizerSendGapMs, the latest curve always.
    const ULONGLONG now = GetTickCount64();
    if (eq.format == EqFormat::Chip && now - g_app.equalizerSentTick < kEqualizerSendGapMs) {
        g_app.chipPending = curve;
        SetTimer(g_app.window, kTimerSendEqualizer,
                 static_cast<UINT>(kEqualizerSendGapMs - (now - g_app.equalizerSentTick)), nullptr);
        return;
    }
    // Filters still held back from a drag would undo it.
    KillTimer(g_app.window, kTimerSendEqualizer);
    g_app.equalizerPending.reset();
    g_app.chipPending.reset();
    g_app.pacedEqCommands.clear();
    g_app.equalizerSentTick = now;
    if (eq.format == EqFormat::Chip) {
        SendChipEqualizer(curve);
        return;
    }
    if (eq.curveGapMs) {
        g_app.pacedEqCommands = EqualizerCommands(eq, curve);
        if (!g_app.pacedEqCommands.empty()) {
            SendHeadsetCommand(g_app.pacedEqCommands.front(), eq.SentAsFeature());
            g_app.pacedEqCommands.erase(g_app.pacedEqCommands.begin());
            if (!g_app.pacedEqCommands.empty()) {
                SetTimer(g_app.window, kTimerSendEqualizer, eq.curveGapMs, nullptr);
            }
        }
        return;
    }
    for (const std::vector<uint8_t>& command : EqualizerCommands(eq, curve)) {
        SendHeadsetCommand(command, eq.SentAsFeature());
    }
}

// A sound chip that forgot its equalizer (a new connection, the headset switched on) gets it again; a flat curve
// needs nothing, as the chip starts without one.
void RestoreChipEqualizer() {
    g_app.chipCurve.reset();
    if (!g_app.features || g_app.features->equalizer.format != EqFormat::Chip || !g_app.device.IsOpen()) {
        return;
    }
    const EqualizerSpec& eq = g_app.features->equalizer;
    const HeadsetState& headset = g_app.headset;
    const bool preset = headset.eqPreset >= 0 && headset.eqPreset < eq.CustomIndex();
    const EqCurve curve = preset                  ? eq.presets[headset.eqPreset].curve
                          : headset.eqCurveKnown ? headset.eqCurve
                                                 : EqCurve{};
    if (std::all_of(curve.begin(), curve.end(), [](int8_t band) { return band == 0; })) {
        return;
    }
    Log("equalizer set again on the dongle's sound chip");
    g_app.equalizerSentTick = GetTickCount64();
    SendChipEqualizer(curve);
}

// Sends the filters at most every kEqualizerSendGapMs; the latest ones always go out. preset: the built-in preset
// they are, which the Nova Elite takes by name; -1 for custom filters.
void SendEqualizerFilters(const EqFilters& filters, int preset = -1) {
    const ULONGLONG now = GetTickCount64();
    const ULONGLONG since = now - g_app.equalizerSentTick;
    if (since < kEqualizerSendGapMs) {
        g_app.equalizerPending = filters;
        g_app.equalizerPendingPreset = preset;
        SetTimer(g_app.window, kTimerSendEqualizer, static_cast<UINT>(kEqualizerSendGapMs - since), nullptr);
        return;
    }
    KillTimer(g_app.window, kTimerSendEqualizer);
    g_app.equalizerPending.reset();
    g_app.equalizerSentTick = now;
    const EqualizerSpec& eq = g_app.features->equalizer;
    for (const std::vector<uint8_t>& command : EqualizerCommands(eq, filters, preset)) {
        SendHeadsetCommand(command, eq.SentAsFeature());
    }
}

// An extra equalizer (Nova Elite): a built-in preset by its index, or the custom curve (-1).
void SendExtraEqualizer(ExtraEqualizer which, const EqCurve& curve, int preset) {
    const EqualizerSpec& eq = g_app.features->Extra(which);
    for (const std::vector<uint8_t>& command : EqualizerCommands(eq, curve, preset)) {
        SendHeadsetCommand(command, eq.SentAsFeature());
    }
}

// Endpoint ID of the routing output: the chosen device or the connected SteelSeries headset.
// The connected headset mixes Game and Chat itself by its dial (the Arctis 7).
bool HeadsetMixes() {
    return g_app.device.IsOpen() && MixesInHeadset(*g_app.device.Model());
}

// The same while the sound plays on the headset's own devices. On other headphones the app mixes as for any device,
// and the dial, when the headset reports it, drives the balance there.
bool HeadsetMixesNow() {
    return HeadsetMixes() && g_app.headsetMixing;
}

// A headset that mixes by a dial the app cannot read, whose balance is set to come from the app: the slider and the
// hotkeys balance Game and Chat as on other headphones, while the apps still play on its Game and Chat devices.
bool BalanceInApp() {
    return g_app.settings.balanceInApp && HeadsetMixes() && !ReportsDial(*g_app.device.Model());
}

// The Game and Chat playback devices of a headset that mixes by its dial, such as "Arctis 7 Game" and
// "Arctis 7 Chat"; both empty while it is not connected or shows only one.
struct HeadsetSides {
    std::wstring game;
    std::wstring chat;
};

HeadsetSides MixingHeadsetSides(const std::vector<AudioEndpoint>& endpoints) {
    HeadsetSides sides;
    if (!HeadsetMixes()) {
        return sides;
    }
    for (const auto& endpoint : endpoints) {
        if (!IsModelAudio(*g_app.device.Model(), endpoint.steelSeriesProductId)) {
            continue;
        }
        // The parentheses of the Windows name hold the headset's own name for the device, which is not translated.
        const size_t open = endpoint.name.rfind(L'(');
        std::wstring own = open == std::wstring::npos ? endpoint.name : endpoint.name.substr(open);
        CharLowerBuffW(own.data(), static_cast<DWORD>(own.size()));
        std::wstring& side = own.find(L"chat") != std::wstring::npos ? sides.chat : sides.game;
        if (side.empty()) {
            side = endpoint.id;
        }
    }
    return sides.game.empty() || sides.chat.empty() ? HeadsetSides{} : sides;
}

// The same while one of the two is the Windows default output, so the headset is what plays.
HeadsetSides DefaultHeadsetSides(const std::vector<AudioEndpoint>& endpoints) {
    const HeadsetSides sides = MixingHeadsetSides(endpoints);
    const std::wstring current = DefaultRenderEndpoint(eConsole);
    return !sides.game.empty() && (current == sides.game || current == sides.chat) ? sides : HeadsetSides{};
}

// Such a headset's Game and Chat need no virtual device in virtual device mode: a channel without one plays straight
// on the headset's own device for it, with no equalizer or plugins.
bool DirectChannelsAllowed() {
    return HeadsetMixes() && !MixingHeadsetSides(ListRenderEndpoints()).game.empty();
}

std::wstring RoutingOutputId(const std::vector<AudioEndpoint>& endpoints) {
    if (!g_app.settings.routing.output.empty()) {
        return g_app.settings.routing.output;
    }
    if (g_app.device.IsOpen()) {
        // A headset with Game and Chat devices of its own takes the mix on its Game device.
        if (const HeadsetSides sides = MixingHeadsetSides(endpoints); !sides.game.empty()) {
            return sides.game;
        }
        for (const auto& endpoint : endpoints) {
            if (IsModelAudio(*g_app.device.Model(), endpoint.steelSeriesProductId)) {
                return endpoint.id;
            }
        }
    }
    return {};
}

void CheckBattery();
void ApplyLevels();
bool HasBalanceDial();

// The mixer card gives the balance over to the headset while it mixes by a dial the app cannot read and plays the
// sound; there the app's balance would not be heard.
void PushBalanceOnHeadset() {
    g_app.panel->SetBalanceOnHeadset(HeadsetMixesNow() && !HasBalanceDial() && !BalanceInApp());
    g_app.panel->SetDialUnread(HeadsetMixes() && !HasBalanceDial());
}

// A Bluetooth output's battery while no SteelSeries headset is connected, and that of Bluetooth headphones beside it,
// as Windows reports them; read again every minute while there is such a device.
void RefreshOutputBattery() {
    const bool bluetooth = !g_app.device.IsOpen() && g_app.outputLink == EndpointLink::Bluetooth;
    const int battery = bluetooth ? BluetoothBatteryOf(g_app.outputId).value_or(-1) : -1;
    const int companion = g_app.companionId.empty() ? -1 : BluetoothBatteryOf(g_app.companionId).value_or(-1);
    if (bluetooth || !g_app.companionId.empty()) {
        SetTimer(g_app.window, kTimerOutputBattery, kOutputBatteryPollMs, nullptr);
    } else {
        KillTimer(g_app.window, kTimerOutputBattery);
    }
    if (battery == g_app.outputBattery && companion == g_app.companionBattery) {
        return;
    }
    if (battery >= 0 && battery != g_app.outputBattery) {
        Log("output battery: %d%%", battery);
    }
    if (companion >= 0 && companion != g_app.companionBattery) {
        Log("second headphones battery: %d%%", companion);
    }
    g_app.outputBattery = battery;
    g_app.companionBattery = companion;
    PushHeadset();
    UpdateStatus();
    CheckBattery();
}

// The headphones' own name from a playback device's, as "QCY H3 PRO" in "Headphones (QCY H3 PRO)".
std::wstring OwnName(const std::wstring& name) {
    const size_t open = name.rfind(L'(');
    if (open == std::wstring::npos || name.empty() || name.back() != L')' || name.size() - open < 3) {
        return name;
    }
    return name.substr(open + 1, name.size() - open - 2);
}

// Bluetooth headphones connected beside the headset or output the status names: the output itself when it is such
// headphones, otherwise the first that Windows lists. Another device of the output's own headphones does not count.
void FindCompanion(const std::vector<AudioEndpoint>& endpoints) {
    const std::wstring before = g_app.companionId;
    g_app.companionId.clear();
    g_app.companionName.clear();
    const bool headset = g_app.device.IsOpen();
    const std::wstring outputKey = headset || g_app.outputId.empty() ? L"" : SoundDeviceKey(g_app.outputId);
    std::vector<const AudioEndpoint*> candidates;
    for (const auto& endpoint : endpoints) {
        if (endpoint.steelSeriesProductId || IsVirtualEndpoint(endpoint)) {
            continue;
        }
        if (endpoint.id == g_app.outputId) {
            if (headset) {
                candidates.insert(candidates.begin(), &endpoint);
            }
            continue;
        }
        candidates.push_back(&endpoint);
    }
    for (const AudioEndpoint* endpoint : candidates) {
        if (IsHeadphonesEndpoint(endpoint->id) && EndpointLinkOf(endpoint->id) == EndpointLink::Bluetooth &&
            (outputKey.empty() || SoundDeviceKey(endpoint->id) != outputKey)) {
            g_app.companionId = endpoint->id;
            g_app.companionName = OwnName(endpoint->name);
            break;
        }
    }
    if (g_app.companionId != before) {
        Log("second headphones: %s", g_app.companionName.empty() ? "none" : Utf8(g_app.companionName).c_str());
        g_app.companionBattery = -1;
    }
}

// Name of the routing output in virtual device mode, otherwise of the default playback device.
void RefreshOutputName() {
    const std::vector<AudioEndpoint> endpoints = ListRenderEndpoints();
    const std::wstring id = g_app.settings.routing.enabled ? RoutingOutputId(endpoints) : DefaultRenderEndpoint(eConsole);
    g_app.outputId.clear();
    g_app.outputName.clear();
    g_app.outputLink = EndpointLink::Unknown;
    g_app.outputOnHeadset = false;
    for (const auto& endpoint : endpoints) {
        if (endpoint.id == id && !IsVirtualEndpoint(endpoint)) {
            g_app.outputId = endpoint.id;
            g_app.outputName = endpoint.name;
            g_app.outputLink = EndpointLinkOf(endpoint.id);
            g_app.outputOnHeadset =
                g_app.device.IsOpen() && IsModelAudio(*g_app.device.Model(), endpoint.steelSeriesProductId);
        }
    }
    FindCompanion(endpoints);
    // A headset that mixes by its dial: the app's balance steps aside while the sound plays on it, and the panel shows
    // the dial again; elsewhere the balance applies.
    const bool mixing = HeadsetMixes() && g_app.outputOnHeadset;
    if (mixing != g_app.headsetMixing) {
        g_app.headsetMixing = mixing;
        Log("the headset %s", mixing ? "mixes by its dial" : "does not play, the app mixes");
        if (mixing) {
            g_app.levels = ReportsDial(*g_app.device.Model()) ? g_app.dialLevels.value_or(g_app.levels)
                           : BalanceInApp()                     ? g_app.levels
                                                                : Levels{};
            g_app.panel->SetLevels(g_app.levels);
        }
        ApplyLevels();
        UpdateTray(NIM_MODIFY);
    }
    PushBalanceOnHeadset();
    RefreshOutputBattery();
    if (!g_app.outputId.empty() && SoundDeviceKey(g_app.outputId) != g_app.settings.outputDevice) {
        SetTimer(g_app.window, kTimerOutputSound, kOutputSoundDelayMs, nullptr);
    }
}

bool IsRoutingDevice(const std::wstring& id) {
    const RoutingSettings& routing = g_app.settings.routing;
    return !id.empty() && (id == routing.game || id == routing.chat || id == routing.media || id == routing.aux);
}

// Whether a playback device is a virtual cable. Only those are ever switched off or used as a channel's
// device, so a headset or speakers can never be taken away from Windows.
bool IsVirtualDeviceId(const std::wstring& id) {
    if (id.empty()) {
        return false;
    }
    for (const auto& endpoint : ListRenderEndpoints(true)) {
        if (endpoint.id == id) {
            return IsVirtualEndpoint(endpoint) && !IsSonarEndpoint(endpoint);
        }
    }
    return false;
}

// Media gets its own bridge while the Media group is on and has a device.
bool MediaRouted() {
    const Settings& settings = g_app.settings;
    return settings.routing.enabled && settings.mediaGroup && !settings.routing.media.empty();
}

// The same for Aux.
bool AuxRouted() {
    const Settings& settings = g_app.settings;
    return settings.routing.enabled && settings.auxGroup && !settings.routing.aux.empty();
}

std::vector<AudioEndpoint> PreferredOutputs();
std::wstring ChannelDeviceId(const ChannelOutput& output, const std::vector<AudioEndpoint>& preferred);

bool AnyOwnChannelOutput() {
    const RoutingSettings& routing = g_app.settings.routing;
    return routing.gameOutput.Own() || routing.chatOutput.Own() || routing.mediaOutput.Own() || routing.auxOutput.Own();
}

// The devices virtual device mode would use now; channels that follow the output, or have none of their devices
// left, play on the shared output.
RoutingPlan CurrentRoutingPlan() {
    const RoutingSettings& routing = g_app.settings.routing;
    const std::vector<AudioEndpoint> endpoints = ListRenderEndpoints();
    const std::wstring output = RoutingOutputId(endpoints);
    const std::vector<AudioEndpoint> preferred = AnyOwnChannelOutput() ? PreferredOutputs() : std::vector<AudioEndpoint>{};
    // On a headset that mixes by its dial, Chat plays on its Chat device and the other channels on its Game device,
    // so the dial balances them.
    const HeadsetSides sides = MixingHeadsetSides(endpoints);
    const bool onHeadset = !sides.game.empty() && (output == sides.game || output == sides.chat);
    auto resolve = [&](const ChannelOutput& channel, bool chat = false) -> std::wstring {
        if (std::wstring id = ChannelDeviceId(channel, preferred); !id.empty()) {
            return id;
        }
        if (onHeadset) {
            return chat ? sides.chat : sides.game;
        }
        return output;
    };
    RoutingPlan plan{routing.game,
                     routing.chat,
                     MediaRouted() ? routing.media : L"",
                     resolve(routing.gameOutput),
                     resolve(routing.chatOutput, true),
                     resolve(routing.mediaOutput),
                     AuxRouted() ? routing.aux : L"",
                     resolve(routing.auxOutput)};
    return plan;
}

// Why a plan cannot run, or nothing: every device chosen (Game and Chat may do without one, see
// DirectChannelsAllowed), the sources apart from each other, and no channel playing into a source.
std::optional<Text> RoutingProblem(const RoutingPlan& plan) {
    if (((plan.game.empty() || plan.chat.empty()) && !DirectChannelsAllowed()) || plan.gameOutput.empty() ||
        plan.chatOutput.empty() || (!plan.media.empty() && plan.mediaOutput.empty()) ||
        (!plan.aux.empty() && plan.auxOutput.empty())) {
        return Text::RoutingNeedsDevices;
    }
    std::vector<std::wstring> sources;
    for (const std::wstring* source : {&plan.game, &plan.chat, &plan.media, &plan.aux}) {
        if (!source->empty()) {
            sources.push_back(*source);
        }
    }
    for (size_t i = 0; i < sources.size(); ++i) {
        for (size_t j = i + 1; j < sources.size(); ++j) {
            if (sources[i] == sources[j]) {
                return Text::RoutingSameDevice;
            }
        }
    }
    for (const std::wstring* output : {&plan.gameOutput, &plan.chatOutput, &plan.mediaOutput, &plan.auxOutput}) {
        if (std::find(sources.begin(), sources.end(), *output) != sources.end()) {
            return Text::RoutingSameDevice;
        }
    }
    return std::nullopt;
}

// With device management the Game and Chat devices are enabled and become the default output and
// communications device while the mode runs. Afterwards they are disabled again, so apps fall back
// to the headset instead of playing into devices nobody listens to. A channel without a virtual device hands
// its role to the headset's own device it plays on.
void AcquireRoutingDevices() {
    RoutingSettings& routing = g_app.settings.routing;
    const RoutingPlan plan = CurrentRoutingPlan();
    const std::wstring game = routing.game.empty() ? plan.gameOutput : routing.game;
    const std::wstring chat = routing.chat.empty() ? plan.chatOutput : routing.chat;
    if (g_app.routingDevicesAcquired || !routing.enabled || !routing.manageDevices || game.empty() || chat.empty() ||
        game == chat || ((routing.game.empty() || routing.chat.empty()) && !DirectChannelsAllowed())) {
        return;
    }
    // Saved before the devices are enabled: Windows may make a device that comes back the default at
    // once. A device saved by an earlier run is kept while the default still points at one of ours.
    if (const std::wstring current = DefaultRenderEndpoint(eConsole); !IsRoutingDevice(current)) {
        routing.savedDefault = current;
    }
    if (const std::wstring current = DefaultRenderEndpoint(eCommunications); !IsRoutingDevice(current)) {
        routing.savedCommunications = current;
    }
    bool ok = routing.game.empty() || SetEndpointEnabled(routing.game, true);
    ok = (routing.chat.empty() || SetEndpointEnabled(routing.chat, true)) && ok;
    if (MediaRouted() && routing.media != routing.game && routing.media != routing.chat) {
        ok = SetEndpointEnabled(routing.media, true) && ok;
    }
    if (AuxRouted() && routing.aux != routing.game && routing.aux != routing.chat && routing.aux != routing.media) {
        ok = SetEndpointEnabled(routing.aux, true) && ok;
    }
    ok = SetDefaultRenderEndpoint(game, eConsole) && ok;
    ok = SetDefaultRenderEndpoint(game, eMultimedia) && ok;
    ok = SetDefaultRenderEndpoint(chat, eCommunications) && ok;
    g_app.routingDevicesAcquired = true;
    g_app.routingDeviceError = !ok;
    Log("routing devices switched on%s", ok ? "" : " with errors");
    Save();
}

// Restores the previous default devices; disable also switches the Game and Chat devices off.
void ReleaseRoutingDevices(bool disable) {
    if (!g_app.routingDevicesAcquired) {
        return;
    }
    g_app.routingDevicesAcquired = false;
    const RoutingSettings& routing = g_app.settings.routing;
    const std::vector<AudioEndpoint> endpoints = ListRenderEndpoints();
    const std::wstring fallback = RoutingOutputId(endpoints);
    auto usable = [&](const std::wstring& id) {
        return !IsRoutingDevice(id) && std::any_of(endpoints.begin(), endpoints.end(),
                                                   [&](const AudioEndpoint& endpoint) { return endpoint.id == id; });
    };
    bool ok = true;
    auto restore = [&](const std::wstring& saved, ERole role) {
        // A default the user picked while the mode ran stays.
        if (!IsRoutingDevice(DefaultRenderEndpoint(role))) {
            return;
        }
        const std::wstring target = usable(saved) ? saved : fallback;
        if (!target.empty()) {
            ok = SetDefaultRenderEndpoint(target, role) && ok;
        }
    };
    restore(routing.savedDefault, eConsole);
    restore(routing.savedDefault, eMultimedia);
    restore(routing.savedCommunications, eCommunications);
    if (disable) {
        for (const std::wstring* id : {&routing.game, &routing.chat, &routing.media, &routing.aux}) {
            // A device shared with a channel before it is that channel's.
            const bool shared =
                (id == &routing.media && (routing.media == routing.game || routing.media == routing.chat)) ||
                (id == &routing.aux &&
                 (routing.aux == routing.game || routing.aux == routing.chat || routing.aux == routing.media));
            if (id->empty() || shared) {
                continue;
            }
            if (IsVirtualDeviceId(*id)) {
                ok = SetEndpointEnabled(*id, false) && ok;
            } else {
                Log("routing: a channel device is not a virtual cable and stays on");
            }
        }
    }
    g_app.routingDeviceError = !ok;
    Log("routing devices %s%s", disable ? "switched off" : "released", ok ? "" : " with errors");
}

// Earlier builds could pick the SteelSeries Sonar devices (see IsSonarEndpoint). They are handed back:
// the headset becomes the default output again and the devices return to the disabled state GG keeps
// them in while Sonar is off.
void DropSonarDevices() {
    RoutingSettings& routing = g_app.settings.routing;
    const std::vector<AudioEndpoint> endpoints = ListRenderEndpoints(true);
    bool changed = false;
    for (std::wstring* slot : {&routing.game, &routing.chat}) {
        const auto endpoint = std::find_if(endpoints.begin(), endpoints.end(),
                                           [&](const AudioEndpoint& candidate) { return candidate.id == *slot; });
        if (slot->empty() || endpoint == endpoints.end() || !IsSonarEndpoint(*endpoint)) {
            continue;
        }
        const std::wstring fallback = RoutingOutputId(ListRenderEndpoints());
        for (const ERole role : {eConsole, eMultimedia, eCommunications}) {
            if (DefaultRenderEndpoint(role) == *slot && !fallback.empty()) {
                SetDefaultRenderEndpoint(fallback, role);
            }
        }
        SetEndpointEnabled(*slot, false);
        Log("dropped Sonar device: %s", Utf8(endpoint->name).c_str());
        slot->clear();
        changed = true;
    }
    if (changed) {
        g_app.routingDevicesAcquired = false;
        routing.savedDefault.clear();
        routing.savedCommunications.clear();
        Save();
    }
}

// Chooses the Game and Chat devices on its own when none are selected, see FindVirtualDevices().
// A headset with Game and Chat devices of its own gets none: virtual devices are chosen for it by hand, for the
// equalizer and plugins, and none are chosen while it is away either.
void AssignVirtualDevices() {
    RoutingSettings& routing = g_app.settings.routing;
    if (!routing.game.empty() || !routing.chat.empty()) {
        return;
    }
    if (!routing.headsetDevices && DirectChannelsAllowed()) {
        routing.headsetDevices = true;
        Save();
    }
    if (routing.headsetDevices) {
        return;
    }
    const std::optional<VirtualDevicePair> pair = FindVirtualDevices(ListRenderEndpoints(true));
    if (!pair) {
        return;
    }
    routing.game = pair->game.id;
    routing.chat = pair->chat.id;
    Log("virtual devices assigned: %s / %s", Utf8(pair->game.name).c_str(), Utf8(pair->chat.name).c_str());
    Save();
}

std::vector<AudioEndpoint> ChannelCandidates(const ChannelOutput& output, const std::vector<AudioEndpoint>& preferred);
std::wstring DirectTarget(AppGroup group, const std::vector<AudioEndpoint>& connected);

void UpdateRouting() {
    const std::vector<AudioEndpoint> endpoints = ListRenderEndpoints(true);
    auto nameOf = [&](const std::wstring& id) -> std::wstring {
        for (const auto& endpoint : endpoints) {
            if (endpoint.id == id) {
                return endpoint.name;
            }
        }
        return {};
    };
    const RoutingSettings& routing = g_app.settings.routing;
    ui::RoutingView view;
    view.enabled = routing.enabled;
    auto set = [&](ui::RoutingSlot slot, const std::wstring& id, const std::wstring& name) {
        view.ids[static_cast<int>(slot)] = id;
        view.names[static_cast<int>(slot)] = name;
    };
    const std::wstring outputId = RoutingOutputId(ListRenderEndpoints());
    set(ui::RoutingSlot::Game, routing.game, nameOf(routing.game));
    set(ui::RoutingSlot::Chat, routing.chat, nameOf(routing.chat));
    set(ui::RoutingSlot::Media, routing.media, routing.media.empty() ? L"" : nameOf(routing.media));
    set(ui::RoutingSlot::Aux, routing.aux, routing.aux.empty() ? L"" : nameOf(routing.aux));
    set(ui::RoutingSlot::Output, routing.output,
        routing.output.empty()
            ? std::wstring(T(Text::AutomaticHeadset)) + (outputId.empty() ? L"" : L" · " + nameOf(outputId))
            : nameOf(routing.output));
    // Where each channel plays: a channel with an order of its own names the device it plays on now, one that follows
    // the output names the mode's output with virtual devices and the Windows default without them.
    const RoutingPlan plan = CurrentRoutingPlan();
    const std::vector<AudioEndpoint> preferred = PreferredOutputs();
    const std::vector<AudioEndpoint> connected = routing.enabled ? std::vector<AudioEndpoint>{} : ListRenderEndpoints();
    constexpr ui::RoutingSlot kChannelSlots[] = {ui::RoutingSlot::GameOutput, ui::RoutingSlot::ChatOutput,
                                                 ui::RoutingSlot::MediaOutput, ui::RoutingSlot::AuxOutput};
    const ChannelOutput* const channelOutputs[] = {&routing.gameOutput, &routing.chatOutput, &routing.mediaOutput,
                                                   &routing.auxOutput};
    const std::wstring* const planOutputs[] = {&plan.gameOutput, &plan.chatOutput, &plan.mediaOutput, &plan.auxOutput};
    for (int channel = 0; channel < 4; ++channel) {
        const ChannelOutput& output = *channelOutputs[channel];
        std::wstring current = *planOutputs[channel];
        if (!routing.enabled) {
            current = DirectTarget(static_cast<AppGroup>(channel), connected);
            if (current.empty()) {
                current = DefaultRenderEndpoint(eConsole);
            }
        }
        if (output.Own()) {
            set(kChannelSlots[channel], current, nameOf(current));
        } else {
            set(kChannelSlots[channel], L"", T(routing.enabled ? Text::SameAsOutput : Text::WindowsDefaultOutput));
        }
        std::vector<ui::DeviceView>& devices = view.channelDevices[channel];
        for (const auto& endpoint : ChannelCandidates(output, preferred)) {
            devices.push_back({endpoint.id, endpoint.name, endpoint.id == current, false});
        }
        for (const auto& endpoint : preferred) {
            if (std::find(output.excluded.begin(), output.excluded.end(), endpoint.id) != output.excluded.end()) {
                devices.push_back({endpoint.id, endpoint.name, endpoint.id == current, true});
            }
        }
    }
    view.mediaRouted = MediaRouted();
    view.auxRouted = AuxRouted();
    view.manageDevices = routing.manageDevices;
    view.ownDevices = DirectChannelsAllowed();
    if (view.ownDevices) {
        view.directNames[0] = routing.game.empty() ? nameOf(plan.gameOutput) : L"";
        view.directNames[1] = routing.chat.empty() ? nameOf(plan.chatOutput) : L"";
    }
    view.cablesMissing =
        !view.ownDevices && (routing.game.empty() || routing.chat.empty()) && !FindVirtualDevices(endpoints);
    if (routing.enabled) {
        if (g_app.router.IsPaused()) {
            view.status = T(Text::RoutingPaused);
        } else if (g_app.router.IsRunning()) {
            view.status = T(Text::RoutingRunning);
            if (const int latency = g_app.router.LatencyMs(); latency > 0) {
                view.status += std::wstring(L" · ") + T(Text::AddsLatency) + L" ~" + std::to_wstring(latency) + L" " +
                               T(Text::MillisecondsShort);
            }
        } else {
            view.error = true;
            const std::optional<Text> problem = RoutingProblem(CurrentRoutingPlan());
            view.status = T(problem.value_or(Text::RoutingDeviceMissing));
        }
        if (g_app.routingDeviceError) {
            view.status += std::wstring(L" · ") + T(Text::RoutingManageFailed);
            view.error = true;
        }
    }
    g_app.panel->SetRouting(view);
}

Levels EffectiveLevels();
void ApplyLevels();
std::vector<AudioEndpoint> PreferredOutputs();
std::vector<AudioEndpoint> PreferredMics();
std::wstring CurrentOutput();
std::wstring CurrentMic();
void PushMics();
void MaybeCheckForUpdate();
void ShowTrayNotice(const std::wstring& title, const std::wstring& text, DWORD icon);
void PushEqualizers();
void UpdateMixerEndpoints();
void RouteApps();
void SyncOutputPlugins();

void StartRouting() {
    g_app.router.Stop();
    const RoutingSettings& routing = g_app.settings.routing;
    if (routing.enabled) {
        DropSonarDevices();
        AssignVirtualDevices();
        AcquireRoutingDevices();
        // The Media and Aux devices may come into use after the others were taken over, with their groups.
        if (MediaRouted() && routing.manageDevices) {
            SetEndpointEnabled(routing.media, true);
        }
        if (AuxRouted() && routing.manageDevices) {
            SetEndpointEnabled(routing.aux, true);
        }
        UpdateMixerEndpoints();
        const RoutingPlan plan = CurrentRoutingPlan();
        if (!RoutingProblem(plan) && g_app.router.Start(plan, g_app.window)) {
            // A start counts as use, so Let the computer sleep gives the bridges their minute before pausing them.
            g_app.bridgeUseTick = GetTickCount64();
            // App volumes may carry the balance from the time the streams were not running; a channel without a
            // bridge gets it back on its apps.
            g_app.mixer.ResetVolumes();
            ApplyLevels();
            PushEqualizers();
            Log("routing started");
        } else {
            Log("routing not started");
        }
        RouteApps();
    }
    SyncOutputPlugins();
    UpdateRouting();
    RefreshOutputName();
    UpdateStatus();
}

// Whether OpenChatMix starts with Windows. Elevated, the answer comes from the Task Scheduler, which takes tens of
// milliseconds: too long for every settings edit, and a dragged equalizer band makes one each move. So it is kept,
// and asked again after a change and when the tray menu opens.
bool AutostartOn() {
    if (!g_app.autostart) {
        g_app.autostart = IsAutostartEnabled();
    }
    return *g_app.autostart;
}

void ChangeAutostart(bool enable) {
    SetAutostart(enable);
    g_app.autostart.reset();
}

void PushSettings() {
    g_app.panel->SetAutostart(AutostartOn());
    g_app.panel->SetSettings(g_app.settings);
}

void ApplyAppearance() {
    const AppearanceSettings& appearance = g_app.settings.appearance;
    ui::SetTheme(appearance.theme, AccentSeed(), appearance.chatAccent, appearance.contrast);
    if (g_app.osd) {
        g_app.osd->SetReduceMotion(appearance.reduceMotion);
        g_app.trayFlyout->SetReduceMotion(appearance.reduceMotion);
    }
    if (g_app.panel) {
        g_app.panel->Refresh();
    }
    // Switched on, the icon comes back; once the main window is there, as at start it comes with it.
    if (g_app.trayIcon || (g_app.window && appearance.trayIcon)) {
        UpdateTray(g_app.trayIcon ? NIM_MODIFY : NIM_ADD);
    }
}

void PushEqualizers() {
    auto equalizer = [](const EqChannelSettings& channel) {
        return g_app.settings.equalizer && channel.enabled ? std::make_shared<const ParametricEq>(channel.eq) : nullptr;
    };
    g_app.router.SetEqualizers(equalizer(g_app.settings.gameEq), equalizer(g_app.settings.chatEq),
                               equalizer(g_app.settings.mediaEq), equalizer(g_app.settings.auxEq));
}

// ---- Microphone chain -------------------------------------------------------------------------------

std::wstring PluginStatePath(const ChainPlugin& plugin) {
    const std::wstring directory = ConfigDirectory() + L"\\PluginStates";
    CreateDirectoryW(directory.c_str(), nullptr);
    return directory + L"\\" + plugin.id + L".bin";
}

std::vector<uint8_t> ReadFileBytes(const std::wstring& path) {
    std::vector<uint8_t> data;
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return data;
    }
    LARGE_INTEGER size{};
    if (GetFileSizeEx(file, &size) && size.QuadPart > 0 && size.QuadPart < 256 * 1024 * 1024) {
        data.resize(static_cast<size_t>(size.QuadPart));
        DWORD read = 0;
        if (!ReadFile(file, data.data(), static_cast<DWORD>(data.size()), &read, nullptr) || read != data.size()) {
            data.clear();
        }
    }
    CloseHandle(file);
    return data;
}

void WriteFileBytes(const std::wstring& path, const std::vector<uint8_t>& data) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return;
    }
    DWORD written = 0;
    WriteFile(file, data.data(), static_cast<DWORD>(data.size()), &written, nullptr);
    CloseHandle(file);
}

std::wstring NewPluginId() {
    GUID guid{};
    wchar_t text[64] = {};
    if (FAILED(CoCreateGuid(&guid)) || !StringFromGUID2(guid, text, ARRAYSIZE(text))) {
        return std::to_wstring(GetTickCount64());
    }
    std::wstring id = text;
    return id.substr(1, id.size() - 2);  // Without the braces.
}

MicDspSettings MicDsp() {
    MicDspSettings dsp;
    dsp.noise = g_app.settings.mic.noise;
    dsp.compressor = g_app.settings.mic.compressor;
    dsp.order = g_app.settings.mic.order;
    if (g_app.settings.equalizer && g_app.settings.micEq.enabled) {
        // Older versions offered Smart volume here too; the compressor does its work.
        ParametricEq eq = g_app.settings.micEq.eq;
        eq.effects.smartVolume = SmartVolume::Off;
        dsp.eq = std::make_shared<const ParametricEq>(eq);
    }
    return dsp;
}

// The volume ChatMix plays an app at, as ApplyLevels() sets it; the devices of virtual device mode take their apps at
// full volume.
float AppVolume(const std::wstring& exe) {
    const Settings& settings = g_app.settings;
    if (settings.IsIgnored(exe)) {
        return 1.0f;
    }
    const AppGroup group = settings.EffectiveGroupOf(exe);
    const bool bridged = settings.routing.enabled && g_app.router.IsRunning();
    const Levels levels = EffectiveLevels();
    switch (group) {
    case AppGroup::Game: return bridged && g_app.router.Routes(EqChannel::Game) ? 1.0f : levels.game / 100.0f;
    case AppGroup::Chat: return bridged && g_app.router.Routes(EqChannel::Chat) ? 1.0f : levels.chat / 100.0f;
    case AppGroup::Media: return bridged ? 1.0f : g_app.mediaMuted ? 0.0f : settings.mediaVolume / 100.0f;
    case AppGroup::Aux: return bridged ? 1.0f : g_app.auxMuted ? 0.0f : settings.auxVolume / 100.0f;
    }
    return 1.0f;
}

AppSoundMix MicAppMix() {
    const MicSettings& mic = g_app.settings.mic;
    return {mic.appLevel / 100.0f, mic.appDuck, mic.appSound ? AppVolume(mic.appExe) : 1.0f};
}

// The app whose sound the microphone chain adds, and how.
void PushMicApp() {
    const MicSettings& mic = g_app.settings.mic;
    g_app.mic.SetApp(mic.appSound ? mic.appExe : L"", MicAppMix());
}

// The playback side of the cable the microphone plays into.
std::wstring MicOutputId(const std::vector<AudioEndpoint>& endpoints) {
    if (!g_app.settings.mic.output.empty()) {
        return g_app.settings.mic.output;
    }
    const std::optional<AudioEndpoint> cable = FindMicCable(endpoints);
    return cable ? cable->id : L"";
}

void PushPluginViews(EqChannel channel);

void PushMic() {
    const MicSettings& settings = g_app.settings.mic;
    ui::MicView view;
    const std::vector<AudioEndpoint> renders = ListRenderEndpoints();
    const std::wstring outputId = MicOutputId(renders);
    for (const auto& endpoint : renders) {
        if (endpoint.id == outputId) {
            view.outputName = endpoint.name;
        }
    }
    if (!settings.input.empty()) {
        for (const auto& endpoint : ListCaptureEndpoints()) {
            if (endpoint.id == settings.input) {
                view.inputName = endpoint.name;
            }
        }
        if (view.inputName.empty()) {
            view.inputName = T(Text::NotSelected);
        }
    }
    if (settings.enabled) {
        if (g_app.micPaused) {
            view.status = T(Text::MicPaused);
        } else if (g_app.mic.IsRunning()) {
            view.status = T(Text::RoutingRunning);
            if (const int latency = g_app.mic.LatencyMs(); latency > 0) {
                view.status += std::wstring(L" · ") + T(Text::AddsLatency) + L" ~" + std::to_wstring(latency) + L" " +
                               T(Text::MillisecondsShort);
            }
        } else {
            view.error = true;
            view.status = outputId.empty() ? T(Text::MicNoCable) : T(Text::RoutingDeviceMissing);
        }
    }
    if (!settings.appExe.empty()) {
        view.appName = DisplayName(settings.appPath, settings.appExe);
    }
    view.appUnavailable = settings.appSound && g_app.mic.AppUnavailable();
    g_app.panel->SetMic(view);
    PushPluginViews(EqChannel::Mic);
}

// ---- Plugin chains ----------------------------------------------------------------------------------

LoadedPlugins& LoadedOf(EqChannel channel) {
    return g_app.plugins[static_cast<size_t>(channel)];
}

void PushPluginViews(EqChannel channel) {
    const LoadedPlugins& loaded = LoadedOf(channel);
    const std::vector<ChainPlugin>& plugins = PluginsOf(g_app.settings, channel);
    ui::PluginChainView view;
    int latency = 0;
    for (size_t index = 0; index < plugins.size(); ++index) {
        ui::PluginView plugin;
        plugin.path = plugins[index].path;
        plugin.enabled = plugins[index].enabled;
        if (index < loaded.plugins.size() && loaded.plugins[index]) {
            const AudioPlugin& instance = *loaded.plugins[index];
            plugin.name = instance.Name();
            plugin.loaded = true;
            plugin.hasEditor = instance.HasEditor();
            plugin.deepFilter = instance.DeepFilter();
            plugin.nvidiaAfx = instance.NvidiaAfx();
            if (plugin.enabled) {
                latency += instance.LatencySamples();
            }
        } else {
            const auto name = g_app.pluginNames.find(plugin.path);
            const std::wstring file = FileNameOf(plugin.path);
            plugin.name = name != g_app.pluginNames.end() ? name->second : file.substr(0, file.find_last_of(L'.'));
            // Not loaded while it or the chain is off; only a failed load counts as an error.
            plugin.loaded = !loaded.loaded || !plugin.enabled;
        }
        view.plugins.push_back(std::move(plugin));
    }
    if (loaded.rate > 0) {
        view.latencyMs = static_cast<int>(std::lround(latency * 1000.0 / loaded.rate));
    }
    g_app.panel->SetPlugins(channel, view);
}

// The enabled plugins that loaded, in order, to the audio thread.
void PushPlugins(EqChannel channel) {
    const LoadedPlugins& loaded = LoadedOf(channel);
    const std::vector<ChainPlugin>& plugins = PluginsOf(g_app.settings, channel);
    PluginList list;
    for (size_t index = 0; index < loaded.plugins.size() && index < plugins.size(); ++index) {
        if (loaded.plugins[index] && plugins[index].enabled) {
            list.push_back(loaded.plugins[index].get());
        }
    }
    if (channel == EqChannel::Mic) {
        g_app.mic.SetPlugins(std::move(list));
    } else {
        g_app.router.SetPlugins(channel, std::move(list), loaded.rate);
    }
}

// Mono in the microphone chain's blocks, stereo in the bridge's.
std::unique_ptr<AudioPlugin> LoadPlugin(EqChannel channel, const ChainPlugin& plugin) {
    const UINT32 rate = LoadedOf(channel).rate;
    const bool mic = channel == EqChannel::Mic;
    const int block = static_cast<int>(mic ? MicProcessor::kBlock : AudioBridge::PluginBlock(rate));
    std::unique_ptr<AudioPlugin> loaded;
    g_app.pluginThread.Run([&] {
        loaded = LoadAudioPlugin(plugin.path, rate, block, mic ? 1 : 2);
        if (loaded) {
            loaded->LoadState(ReadFileBytes(PluginStatePath(plugin)));
        }
    });
    if (loaded) {
        g_app.pluginNames[plugin.path] = loaded->Name();
    } else {
        Log("plugin not loaded: %s", Utf8(plugin.path).c_str());
    }
    return loaded;
}

void SavePluginStates(EqChannel channel) {
    const LoadedPlugins& loaded = LoadedOf(channel);
    const std::vector<ChainPlugin>& plugins = PluginsOf(g_app.settings, channel);
    for (size_t index = 0; index < loaded.plugins.size() && index < plugins.size(); ++index) {
        if (AudioPlugin* plugin = loaded.plugins[index].get()) {
            const std::wstring path = PluginStatePath(plugins[index]);
            g_app.pluginThread.Run([&] { WriteFileBytes(path, plugin->SaveState()); });
        }
    }
}

void SaveAllPluginStates() {
    for (const EqChannel channel : kPluginChains) {
        SavePluginStates(channel);
    }
}

void UnloadPlugins(EqChannel channel) {
    LoadedPlugins& loaded = LoadedOf(channel);
    if (!loaded.loaded) {
        return;
    }
    SavePluginStates(channel);
    // The audio thread lets go of them before they are destroyed on their own thread.
    if (channel == EqChannel::Mic) {
        g_app.mic.SetPlugins({});
    } else {
        g_app.router.SetPlugins(channel, {}, loaded.rate);
    }
    g_app.pluginThread.Run([&loaded] { loaded.plugins.clear(); });
    loaded.loaded = false;
    loaded.rate = 0;
    if (std::none_of(g_app.plugins.begin(), g_app.plugins.end(), [](const LoadedPlugins& chain) { return chain.loaded; })) {
        KillTimer(g_app.window, kTimerSavePlugins);
    }
}

// Loads a chain's enabled plugins for rate, or again with their saved settings when they were loaded for another
// rate.
void LoadPlugins(EqChannel channel, UINT32 rate) {
    LoadedPlugins& loaded = LoadedOf(channel);
    if (loaded.loaded && loaded.rate == rate) {
        return;
    }
    UnloadPlugins(channel);
    if (!g_app.pluginThread.Start()) {
        return;
    }
    loaded.loaded = true;
    loaded.rate = rate;
    for (const ChainPlugin& plugin : PluginsOf(g_app.settings, channel)) {
        loaded.plugins.push_back(plugin.enabled ? LoadPlugin(channel, plugin) : nullptr);
    }
    SetTimer(g_app.window, kTimerSavePlugins, kSavePluginsMs, nullptr);
}

// Closes the plugins of a loaded chain that were switched off since before, their settings saved, and loads those that
// were switched on.
void SwitchPlugins(EqChannel channel, const std::vector<ChainPlugin>& before) {
    LoadedPlugins& loaded = LoadedOf(channel);
    const std::vector<ChainPlugin>& plugins = PluginsOf(g_app.settings, channel);
    std::vector<std::pair<std::unique_ptr<AudioPlugin>, std::wstring>> closing;  // With the paths of their settings.
    for (size_t index = 0; index < loaded.plugins.size() && index < plugins.size() && index < before.size(); ++index) {
        const ChainPlugin& plugin = plugins[index];
        if (plugin.enabled == before[index].enabled) {
            continue;
        }
        if (plugin.enabled) {
            loaded.plugins[index] = LoadPlugin(channel, plugin);
        } else if (loaded.plugins[index]) {
            Log("plugin closed: %s", Utf8(loaded.plugins[index]->Name()).c_str());
            closing.emplace_back(std::move(loaded.plugins[index]), PluginStatePath(plugin));
        }
    }
    // The audio thread lets go of them before they are destroyed on their own thread.
    PushPlugins(channel);
    if (!closing.empty()) {
        g_app.pluginThread.Run([&closing] {
            for (auto& [plugin, path] : closing) {
                WriteFileBytes(path, plugin->SaveState());
                plugin.reset();
            }
        });
    }
}

// Plugins of the virtual device channels run with the equalizer. A chain loads at its bridge's rate once the
// bridge runs and stays loaded while bridges restart; a channel without plugins loads nothing.
void SyncOutputPlugins() {
    const bool active = g_app.settings.routing.enabled && g_app.settings.equalizer;
    for (const EqChannel channel : kOutputChains) {
        const UINT32 rate = g_app.router.Rate(channel);
        if (!active || PluginsOf(g_app.settings, channel).empty()) {
            UnloadPlugins(channel);
        } else if (rate > 0) {
            LoadPlugins(channel, rate);
            PushPlugins(channel);
        }
        PushPluginViews(channel);
    }
}

// The processing belongs to the microphone: another one brings its own, or starts with none. The first microphone seen
// takes the processing as it is.
void FollowMicSound() {
    Settings& settings = g_app.settings;
    const std::wstring key = SoundDeviceKey(g_app.micInputId);
    if (key.empty() || key == settings.micDevice) {
        return;
    }
    std::wstring name;
    for (const auto& endpoint : ListCaptureEndpoints()) {
        if (endpoint.id == g_app.micInputId) {
            name = endpoint.name;
        }
    }
    if (!settings.micDevice.empty()) {
        // The previous microphone's plugins close, their settings saved.
        UnloadPlugins(EqChannel::Mic);
        settings.otherMics[settings.micDevice] = {settings.micDeviceName, TakeMicSound(settings)};
        const auto kept = settings.otherMics.find(key);
        const bool known = kept != settings.otherMics.end();
        Log("microphone processing: %s for %s", known ? "kept" : "new", Utf8(key).c_str());
        PutMicSound(settings, known ? kept->second.sound : MicSound{});
        if (known) {
            settings.otherMics.erase(kept);
        }
        g_app.panel->ForgetEqualizerUndo(true);
    }
    if (settings.micDevice.empty()) {
        Log("microphone processing belongs to %s", Utf8(key).c_str());
    }
    settings.micDevice = key;
    settings.micDeviceName = name;
    Save();
    PushSettings();
}

void StartMic() {
    g_app.mic.Stop();
    g_app.micLevels.Stop();
    KillTimer(g_app.window, kTimerMicRetry);
    // A start counts as use, so Let the computer sleep gives the chain its minute before pausing it.
    g_app.micPaused = false;
    g_app.micUseTick = GetTickCount64();
    const MicSettings& settings = g_app.settings.mic;
    if (!settings.enabled) {
        UnloadPlugins(EqChannel::Mic);
        PushMic();
        return;
    }
    g_app.micInputId = settings.input.empty() ? DefaultCaptureEndpoint(eCommunications) : settings.input;
    FollowMicSound();
    LoadPlugins(EqChannel::Mic, MicProcessor::kRate);
    const std::vector<AudioEndpoint> renders = ListRenderEndpoints();
    const std::wstring output = MicOutputId(renders);
    g_app.micCableId.clear();
    for (const auto& endpoint : renders) {
        if (!output.empty() && endpoint.id == output) {
            g_app.micCableId = PairedCaptureEndpoint(endpoint, ListCaptureEndpoints());
        }
    }
    g_app.mic.SetSettings(MicDsp());
    PushMicApp();
    PushPlugins(EqChannel::Mic);
    // Listening goes where ChatMix plays: the routing output, or the Windows default device.
    const std::wstring monitor = settings.monitor ? CurrentOutput() : L"";
    g_app.micMonitorId = monitor;
    if (!output.empty() && g_app.mic.Start(settings.input, output, monitor, g_app.window)) {
        Log("mic chain started");
    } else {
        Log("mic chain not started");
        // A missing cable comes back through an endpoint change; a busy or unplugged device is retried.
        if (!output.empty()) {
            SetTimer(g_app.window, kTimerMicRetry, kMicRetryMs, nullptr);
        }
    }
    if (settings.keepLevels) {
        std::vector<LevelKeeper::Kept> kept{{g_app.micInputId, settings.level / 100.0f}};
        if (!output.empty()) {
            kept.push_back({output});
            kept.push_back({g_app.micCableId});
        }
        g_app.micLevels.Start(kept, g_app.window, WM_APP_MIC_LEVEL);
    }
    PushMic();
}

// Let the computer sleep: an open audio stream keeps Windows awake, so the bridges of virtual device mode run only
// while an app plays into one of their devices, and the microphone processing only while an app records the cable
// or the microphone is listened to. A minute after the last of them stopped the streams close; the next one opens
// them again. The levels, equalizers and plugins stay loaded meanwhile.
void CheckAudioUse() {
    const ULONGLONG now = GetTickCount64();
    const bool allow = g_app.settings.allowSleep;
    if (g_app.settings.routing.enabled && g_app.router.IsRunning()) {
        const RoutingPlan& plan = g_app.router.Plan();
        const bool used = !allow || g_app.streamWatch.InUse(plan.game) || g_app.streamWatch.InUse(plan.chat) ||
                          g_app.streamWatch.InUse(plan.media) || g_app.streamWatch.InUse(plan.aux);
        if (used) {
            g_app.bridgeUseTick = now;
        }
        if (used && g_app.router.IsPaused()) {
            if (g_app.router.Resume()) {
                Log("routing resumed");
                SyncOutputPlugins();
                ApplyLevels();
                UpdateRouting();
            } else {
                PostMessageW(g_app.window, WM_APP_ROUTING, 0, 0);
            }
        } else if (!used && !g_app.router.IsPaused() && now - g_app.bridgeUseTick >= kAudioIdleMs) {
            g_app.router.Pause();
            Log("routing paused: no app plays into its devices");
            UpdateRouting();
        }
    }
    if (g_app.settings.mic.enabled && (g_app.mic.IsRunning() || g_app.micPaused)) {
        // Without the cable's recording side nobody can be seen recording, so the chain keeps running.
        const bool used = !allow || g_app.settings.mic.monitor || g_app.micCableId.empty() ||
                          g_app.streamWatch.InUse(g_app.micCableId);
        if (used) {
            g_app.micUseTick = now;
        }
        if (used && g_app.micPaused) {
            Log("mic chain resumed");
            StartMic();
        } else if (!used && !g_app.micPaused && now - g_app.micUseTick >= kAudioIdleMs) {
            g_app.mic.Stop();
            KillTimer(g_app.window, kTimerMicRetry);
            g_app.micPaused = true;
            Log("mic chain paused: no app records the cable");
            PushMic();
        }
    }
}

// The check runs only while the setting is on, or while something it paused waits to start again.
void UpdateAudioUseWatch() {
    const bool paused = g_app.router.IsPaused() || g_app.micPaused;
    if (g_app.settings.allowSleep || paused) {
        SetTimer(g_app.window, kTimerAudioUse, paused ? kAudioResumeCheckMs : kAudioUseCheckMs, nullptr);
    } else {
        KillTimer(g_app.window, kTimerAudioUse);
        g_app.streamWatch.Clear();
    }
}

// Apps on the Game and Chat devices are listed (and routed) in virtual device mode, and those on the device a
// channel without one plays on.
void UpdateMixerEndpoints() {
    const RoutingSettings& routing = g_app.settings.routing;
    std::vector<std::wstring> extra;
    if (routing.enabled) {
        for (const std::wstring* id : {&routing.game, &routing.chat, &routing.media, &routing.aux}) {
            if (!id->empty()) {
                extra.push_back(*id);
            }
        }
        if ((routing.game.empty() || routing.chat.empty()) && DirectChannelsAllowed()) {
            const RoutingPlan plan = CurrentRoutingPlan();
            if (routing.game.empty()) {
                extra.push_back(plan.gameOutput);
            }
            if (routing.chat.empty()) {
                extra.push_back(plan.chatOutput);
            }
        }
        g_app.mixer.SetExtraEndpoints(std::move(extra));
        return;
    }
    // Devices the groups play on directly: their apps are listed and get the balance there.
    const std::vector<AudioEndpoint> preferred = AnyOwnChannelOutput() ? PreferredOutputs() : std::vector<AudioEndpoint>{};
    for (const ChannelOutput* output :
         {&routing.gameOutput, &routing.chatOutput, &routing.mediaOutput, &routing.auxOutput}) {
        const std::wstring id = ChannelDeviceId(*output, preferred);
        if (!id.empty() && std::find(extra.begin(), extra.end(), id) == extra.end()) {
            extra.push_back(id);
        }
    }
    // The mixer works on a SteelSeries headset's own devices; the default output gets the balance as well, for the
    // sound that plays elsewhere meanwhile, such as on Bluetooth headphones.
    if (g_app.device.IsOpen()) {
        if (const std::wstring output = DefaultRenderEndpoint(eConsole);
            !output.empty() && std::find(extra.begin(), extra.end(), output) == extra.end()) {
            extra.push_back(output);
        }
    }
    g_app.mixer.SetExtraEndpoints(std::move(extra), false);
}

// Without virtual devices, a group with devices of its own plays on the first one left through the per-app device of
// Windows; the others follow the Windows default, and so does a group none of whose devices is left.
// A headset that mixes by its dial gets Game and Chat on its own devices while it is the default output.
bool DirectGroupOutputs() {
    return !g_app.settings.routing.enabled &&
           (AnyOwnChannelOutput() || (HeadsetMixes() && !DefaultHeadsetSides(ListRenderEndpoints()).game.empty()));
}

std::vector<AudioEndpoint> PreferredAmong(std::vector<AudioEndpoint> endpoints);

// connected: ListRenderEndpoints().
std::wstring DirectTarget(AppGroup group, const std::vector<AudioEndpoint>& connected) {
    const RoutingSettings& routing = g_app.settings.routing;
    const ChannelOutput& output = group == AppGroup::Chat    ? routing.chatOutput
                                  : group == AppGroup::Media ? routing.mediaOutput
                                  : group == AppGroup::Aux   ? routing.auxOutput
                                                             : routing.gameOutput;
    if (std::wstring id = ChannelDeviceId(output, output.Own() ? PreferredAmong(connected) : std::vector<AudioEndpoint>{});
        !id.empty()) {
        return id;
    }
    // A headset that mixes by its dial, while it plays: Chat on its Chat device, the others on its Game device.
    const HeadsetSides sides = DefaultHeadsetSides(connected);
    if (!sides.game.empty()) {
        return group == AppGroup::Chat ? sides.chat : sides.game;
    }
    return {};
}

void RememberRouted(const std::wstring& exe, bool routed) {
    std::vector<std::wstring>& list = g_app.settings.routing.routedApps;
    const auto found = std::find_if(list.begin(), list.end(),
                                    [&](const std::wstring& item) { return _wcsicmp(item.c_str(), exe.c_str()) == 0; });
    if (routed && found == list.end()) {
        list.push_back(exe);
    } else if (!routed && found != list.end()) {
        list.erase(found);
    }
}

// Chat apps play on the Chat device and Media apps on the Media device when it has one; the others follow
// the default device, which is the Game device while devices are managed, or get the Game device
// explicitly otherwise. Game or Chat without a device plays on the headset's own device instead.
void RouteApps() {
    const RoutingSettings& routing = g_app.settings.routing;
    const bool direct = DirectGroupOutputs();
    const bool channels = (!routing.game.empty() && !routing.chat.empty()) || DirectChannelsAllowed();
    if (!g_app.appRouting.Available() || (!direct && (!routing.enabled || !routing.autoRoute || !channels))) {
        return;
    }
    const std::vector<AudioEndpoint> connected = direct ? ListRenderEndpoints() : std::vector<AudioEndpoint>{};
    const RoutingPlan plan = direct ? RoutingPlan{} : CurrentRoutingPlan();
    const std::wstring& gameDevice = routing.game.empty() ? plan.gameOutput : routing.game;
    const std::wstring& chatDevice = routing.chat.empty() ? plan.chatOutput : routing.chat;
    // Apps left out of ChatMix play where the mix goes, past the virtual devices; without them, on the default.
    const std::wstring& outside = plan.gameOutput;
    bool changed = false;
    for (const auto& app : g_app.mixer.ActiveApps()) {
        if (app.pid == 0) {
            continue;
        }
        const bool ignored = g_app.settings.IsIgnored(app.exe);
        const AppGroup group = g_app.settings.EffectiveGroupOf(app.exe);
        const bool chat = !ignored && group == AppGroup::Chat;
        const bool media = !ignored && group == AppGroup::Media && (direct || MediaRouted());
        const bool aux = !ignored && group == AppGroup::Aux && (direct || AuxRouted());
        const std::wstring target = ignored ? outside
                                    : direct ? DirectTarget(group, connected)
                                    : chat   ? chatDevice
                                    : media  ? routing.media
                                    : aux    ? routing.aux
                                             : (routing.manageDevices ? L"" : gameDevice);
        const auto now = g_app.routedNow.find(app.exe);
        const bool listed = std::any_of(routing.routedApps.begin(), routing.routedApps.end(), [&](const std::wstring& exe) {
            return _wcsicmp(exe.c_str(), app.exe.c_str()) == 0;
        });
        if (now != g_app.routedNow.end() ? now->second == target : (target.empty() && !listed)) {
            continue;
        }
        if (g_app.appRouting.Route(app.pid, target)) {
            g_app.routedNow[app.exe] = target;
            RememberRouted(app.exe, !target.empty());
            changed = true;
            Log("routed %s to %s", Utf8(app.exe).c_str(),
                target.empty() ? "the default device"
                : ignored      ? "the output"
                : chat         ? "Chat"
                : media        ? "Media"
                : aux          ? "Aux"
                               : "Game");
        }
    }
    if (changed) {
        ScheduleSave();
    }
}

// Returns running apps that OpenChatMix routed to the default device again.
void UnrouteApps() {
    if (!g_app.appRouting.Available() || g_app.settings.routing.routedApps.empty()) {
        g_app.routedNow.clear();
        return;
    }
    bool changed = false;
    for (const auto& app : g_app.mixer.ActiveApps()) {
        const std::vector<std::wstring>& list = g_app.settings.routing.routedApps;
        const bool listed = std::any_of(list.begin(), list.end(), [&](const std::wstring& exe) {
            return _wcsicmp(exe.c_str(), app.exe.c_str()) == 0;
        });
        if (listed && app.pid && g_app.appRouting.Route(app.pid, L"")) {
            RememberRouted(app.exe, false);
            changed = true;
            Log("routing of %s cleared", Utf8(app.exe).c_str());
        }
    }
    g_app.routedNow.clear();
    if (changed) {
        ScheduleSave();
    }
}

void SyncAppRouting() {
    const RoutingSettings& routing = g_app.settings.routing;
    if ((routing.enabled && routing.autoRoute) || DirectGroupOutputs()) {
        RouteApps();
    } else if (!routing.routedApps.empty()) {
        UnrouteApps();
    }
}

void RefreshApps() {
    std::vector<ui::AppItem> items;
    bool pathsChanged = false;
    for (const auto& app : g_app.mixer.ActiveApps()) {
        if (g_app.settings.IsIgnored(app.exe)) {
            continue;
        }
        items.push_back({app.exe, app.path, DisplayName(app.path, app.exe), g_app.settings.GroupOf(app.exe), true});
        // Remember where configured apps live so their icons show while they are closed.
        const auto rule = g_app.settings.apps.find(app.exe);
        if (rule != g_app.settings.apps.end() && !app.path.empty() && rule->second.path != app.path) {
            rule->second.path = app.path;
            pathsChanged = true;
        }
    }
    for (const auto& [exe, rule] : g_app.settings.apps) {
        const bool listed = std::any_of(items.begin(), items.end(), [&](const ui::AppItem& item) {
            return _wcsicmp(item.exe.c_str(), exe.c_str()) == 0;
        });
        if (listed) {
            continue;
        }
        // A default chat app is listed only while it is installed; its rule still applies when it first runs.
        std::wstring path = rule.path;
        if (IsDefaultChatApp(exe) && (path.empty() || GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES)) {
            path = InstalledAppPath(exe);
            if (path.empty()) {
                continue;
            }
        }
        items.push_back({exe, path, DisplayName(path, exe), rule.group, false});
    }
    if (pathsChanged) {
        Save();
    }

    // Chat first, then Game, Media and Aux; running apps before closed ones.
    auto order = [](AppGroup group) {
        return group == AppGroup::Chat ? 0 : group == AppGroup::Game ? 1 : group == AppGroup::Media ? 2 : 3;
    };
    std::sort(items.begin(), items.end(), [&](const ui::AppItem& a, const ui::AppItem& b) {
        if (order(a.group) != order(b.group)) {
            return order(a.group) < order(b.group);
        }
        if (a.running != b.running) {
            return a.running;
        }
        return _wcsicmp(a.name.c_str(), b.name.c_str()) < 0;
    });
    g_app.panel->SetApps(std::move(items));
}

// A connected headset has a ChatMix dial; the balance then keeps to its positions, otherwise any
// percent is possible.
bool HasBalanceDial() {
    return g_app.device.IsOpen() && ReportsDial(*g_app.device.Model());
}

int BalanceGrid() {
    return HasBalanceDial() ? kBalanceSteps : kCoarseSteps;
}

Levels DialLevels(Levels levels) {
    return HasBalanceDial() ? LevelsFromBalance(SnapBalance(BalanceFromLevels(levels), kBalanceSteps)) : levels;
}

// The balance with chat mute and ducking applied; the dial and the panel keep showing the balance itself.
Levels EffectiveLevels() {
    // The dial of a headset that mixes by itself is already heard; the app's balance stays out of the way.
    Levels levels = HeadsetMixesNow() && !BalanceInApp() ? Levels{} : g_app.levels;
    // Each side's own volume scales its ChatMix level; Windows volumes stay at 100%.
    levels.game = static_cast<int>(std::lround(levels.game * g_app.settings.gameVolume / 100.0f));
    levels.chat = static_cast<int>(std::lround(levels.chat * g_app.settings.chatVolume / 100.0f));
    if (g_app.chatMuted) {
        levels.chat = 0;
    }
    if (g_app.gameMuted) {
        levels.game = 0;
    }
    if (g_app.duck > 0.0f) {
        const float reduction = g_app.settings.ducking.amount / 100.0f * g_app.duck;
        levels.game = static_cast<int>(std::lround(levels.game * (1.0f - reduction)));
    }
    return levels;
}

void ApplyLevels() {
    g_app.mic.SetAppMix(MicAppMix());
    const Levels levels = EffectiveLevels();
    // Virtual device mode mixes the streams itself; until it runs, app volumes keep ChatMix working.
    const float media = g_app.mediaMuted ? 0.0f : g_app.settings.mediaVolume / 100.0f;
    const float aux = g_app.auxMuted ? 0.0f : g_app.settings.auxVolume / 100.0f;
    if (g_app.settings.routing.enabled && g_app.router.IsRunning()) {
        g_app.router.SetLevels(levels);
        g_app.router.SetMediaLevel(media);
        g_app.router.SetAuxLevel(aux);
        // Game or Chat without a bridge plays straight on the headset, so its apps get its level; the bridged
        // channels' apps keep full volume.
        const bool game = g_app.router.Routes(EqChannel::Game);
        const bool chat = g_app.router.Routes(EqChannel::Chat);
        if (!game || !chat) {
            g_app.mixer.Apply({game ? 100 : levels.game, chat ? 100 : levels.chat}, g_app.settings);
        }
        return;
    }
    g_app.mixer.Apply(levels, g_app.settings, media, aux);
}

void UpdateDucking() {
    if (g_app.settings.ducking.enabled) {
        SetTimer(g_app.window, kTimerDucking, kDuckingTickMs, nullptr);
        return;
    }
    KillTimer(g_app.window, kTimerDucking);
    if (g_app.duck != 0.0f) {
        g_app.duck = 0.0f;
        ApplyLevels();
    }
}

void TickDucking() {
    const bool bridged =
        g_app.settings.routing.enabled && g_app.router.IsRunning() && g_app.router.Routes(EqChannel::Chat);
    const float peak = bridged ? g_app.router.TakeChatPeak() : g_app.mixer.GroupPeak(g_app.settings, AppGroup::Chat);
    const ULONGLONG now = GetTickCount64();
    if (peak > kChatActivePeak && !g_app.chatMuted) {
        g_app.chatActiveTick = now;
    }
    const float target = g_app.chatActiveTick && now - g_app.chatActiveTick < kDuckingHoldMs ? 1.0f : 0.0f;
    // Quick to duck, slow to come back.
    float next = g_app.duck + (target - g_app.duck) * (target > g_app.duck ? 0.6f : 0.15f);
    if (std::fabs(target - next) < 0.01f) {
        next = target;
    }
    const int before = EffectiveLevels().game;
    g_app.duck = next;
    if (EffectiveLevels().game != before) {
        ApplyLevels();
    }
}

// fromDevice: the change came from the headset dial and must not be echoed back to it.
void SetLevels(Levels levels, bool fromDevice) {
    // Only the dial moves the balance of a headset that mixes by itself; the panel goes back to it.
    if (!fromDevice && HeadsetMixesNow() && !BalanceInApp()) {
        g_app.panel->SetLevels(g_app.levels);
        return;
    }
    if (fromDevice) {
        g_app.dialLevels = levels;
    }
    if (levels == g_app.levels) {
        return;
    }
    g_app.levels = levels;
    ApplyLevels();
    if (fromDevice) {
        g_app.levelsUnverified = false;
    } else {
        // The screensaver gives the display back first, so the GameDAC shows the change.
        NoteActivity();
        SendDeviceLevels();
    }
    UpdateTray(NIM_MODIFY);
    g_app.panel->SetLevels(levels);
}

void ApplyHotkey(Levels levels) {
    SetLevels(levels, false);
    if (g_app.settings.showPopup) {
        g_app.osd->Show(g_app.levels);
    }
}

// Modifier keys held right now; GetKeyState lags behind in a low-level hook.
UINT AsyncModifiers() {
    UINT modifiers = 0;
    auto held = [](int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; };
    if (held(VK_CONTROL)) {
        modifiers |= MOD_CONTROL;
    }
    if (held(VK_MENU)) {
        modifiers |= MOD_ALT;
    }
    if (held(VK_SHIFT)) {
        modifiers |= MOD_SHIFT;
    }
    if (held(VK_LWIN) || held(VK_RWIN)) {
        modifiers |= MOD_WIN;
    }
    return modifiers;
}

// Takes the wheel and the wheel click while exactly the chosen keys are held; everything else passes on.
// The work happens in WM_APP_WHEEL, since Windows drops hooks that do not return quickly.
LRESULT CALLBACK MouseHookProc(int code, WPARAM wParam, LPARAM lParam) {
    static bool clickTaken = false;  // The button-up of a taken click is taken too.
    if (code == HC_ACTION && !g_app.hotkeysSuspended) {
        const auto* info = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        const bool chosen = g_app.settings.wheelModifiers != 0 && AsyncModifiers() == g_app.settings.wheelModifiers;
        switch (wParam) {
        case WM_MOUSEWHEEL:
            if (chosen) {
                PostMessageW(g_app.window, WM_APP_WHEEL, 0, static_cast<SHORT>(HIWORD(info->mouseData)));
                return 1;
            }
            break;
        case WM_MBUTTONDOWN:
            if (chosen) {
                clickTaken = true;
                PostMessageW(g_app.window, WM_APP_WHEEL, 0, 0);
                return 1;
            }
            break;
        case WM_MBUTTONUP:
            if (clickTaken) {
                clickTaken = false;
                return 1;
            }
            break;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

void UpdateMouseHook() {
    const bool wanted = g_app.settings.wheelModifiers != 0;
    if (wanted && !g_app.mouseHook) {
        g_app.mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc, g_app.instance, 0);
        if (!g_app.mouseHook) {
            Log("mouse hook failed, error %lu", GetLastError());
        }
    } else if (!wanted && g_app.mouseHook) {
        UnhookWindowsHookEx(g_app.mouseHook);
        g_app.mouseHook = nullptr;
    }
    g_app.wheelRemainder = 0;
}

// A wheel notch moves the balance by one position, like the hotkeys; a click centers it.
void OnChatMixWheel(int delta) {
    // Held keys without a key press in between would open the Start menu (Win) or the menu bar (Alt)
    // once they are released; an unassigned key in between prevents that.
    INPUT mask[2]{};
    mask[0].type = mask[1].type = INPUT_KEYBOARD;
    mask[0].ki.wVk = mask[1].ki.wVk = 0xE8;
    mask[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, mask, sizeof(INPUT));
    if (delta == 0) {
        ApplyHotkey(Levels{});
        return;
    }
    g_app.wheelRemainder += delta;
    const int notches = g_app.wheelRemainder / WHEEL_DELTA;
    g_app.wheelRemainder -= notches * WHEEL_DELTA;
    if (notches != 0) {
        // Wheel up gives more chat, as on the panel's balance card.
        ApplyHotkey(LevelsFromBalance(StepBalance(BalanceFromLevels(g_app.levels), notches, BalanceGrid())));
    }
}

void RegisterHotkeys() {
    for (int action = 0; action < kHotkeyCount; ++action) {
        UnregisterHotKey(g_app.window, kHotkeyIdBase + action);
        g_app.hotkeyFailed[action] = false;
        const Hotkey& hotkey = g_app.settings.hotkeys[action];
        if (g_app.hotkeysSuspended || hotkey.IsEmpty()) {
            continue;
        }
        if (!RegisterHotKey(g_app.window, kHotkeyIdBase + action, hotkey.modifiers, hotkey.key)) {
            g_app.hotkeyFailed[action] = true;
            Log("hotkey %s is taken, error %lu", Utf8(HotkeyText(hotkey)).c_str(), GetLastError());
        }
    }
    g_app.panel->SetHotkeys(g_app.settings.hotkeys, g_app.hotkeyFailed);
}

void PushIdleScreen() {
    const IdleScreenSettings& idle = g_app.settings.idleScreen;
    ui::IdleScreenView view;
    view.animation = idle.animation;
    view.delaySeconds = idle.delaySeconds;
    view.imageName = idle.image.empty() ? L"" : FileNameOf(idle.image);
    view.showing = g_app.idleShowing;
    view.ggApps = g_app.ggScreen.names;
    view.bluetooth = g_app.features && g_app.features->bluetooth;
    view.bluetoothIcon = idle.bluetoothIcon;
    view.addOnScreen = g_app.addOnIdle;
    g_app.panel->SetIdleScreen(view);
}

// The base station's Bluetooth on the screensaver, in the chosen corner, while it is on. Like the headset's LED it
// stays steady with a device connected, blinks slowly while it waits for one and fast while it pairs.
void UpdateIdleBadge() {
    const IconCorner corner = g_app.settings.idleScreen.bluetoothIcon;
    const BluetoothState bluetooth = g_app.headset.bluetooth;
    const bool on = bluetooth == BluetoothState::On || bluetooth == BluetoothState::Connected ||
                    bluetooth == BluetoothState::Pairing;
    const bool shown = corner != IconCorner::Off && on && g_app.features && g_app.features->bluetooth;
    const OledCorner place = corner == IconCorner::TopLeft      ? OledCorner::TopLeft
                             : corner == IconCorner::BottomLeft  ? OledCorner::BottomLeft
                             : corner == IconCorner::BottomRight ? OledCorner::BottomRight
                                                                 : OledCorner::TopRight;
    const OledBlink blink = bluetooth == BluetoothState::Pairing ? OledBlink::Fast
                            : bluetooth == BluetoothState::On    ? OledBlink::Slow
                                                                 : OledBlink::None;
    g_app.display.SetBluetoothIcon(shown, blink, place);
}

const char* BluetoothName(BluetoothState state) {
    switch (state) {
    case BluetoothState::Unknown: return "unknown";
    case BluetoothState::Off: return "off";
    case BluetoothState::Pairing: return "pairing";
    case BluetoothState::On: return "on";
    case BluetoothState::Connected: return "connected";
    }
    return "";
}

// GG's helpers are watched only while the screensaver is on and one of them runs, and closely only while the
// screensaver plays. Without GG or its apps for the display nothing is checked.
void UpdateGgWatch() {
    const bool needed = g_app.display.IsOpen() && g_app.ggRunning && !g_app.ggHelpers.empty();
    g_app.ggWatch.Watch(needed ? g_app.ggHelpers : std::vector<GgHelperProcess>{});
    g_app.ggWatch.SetFast(needed && g_app.display.IsPlaying());
}

// Runs on the GG watch thread the moment a helper hands GG something: the screensaver stops drawing before its
// next report, and CheckIdleScreen then decides how long the hold lasts.
void OnGgEventNow() {
    if (g_app.display.IsPlaying()) {
        g_app.display.HoldNow();
    }
}

// How long GG shows what a helper of the app handed it.
ULONGLONG GgShowMs(GgScreenApp app) {
    switch (app) {
    case GgScreenApp::Discord: return kGgMessageMs;
    case GgScreenApp::Track: return kGgTrackMs;
    case GgScreenApp::Visualizer: return kGgFrameMs;
    }
    return 0;
}

const char* GgAppName(GgScreenApp app) {
    switch (app) {
    case GgScreenApp::Discord: return "Discord";
    case GgScreenApp::Track: return "Now Playing";
    case GgScreenApp::Visualizer: return "Audio Visualizer";
    }
    return "";
}

// Holds the screensaver still until the given tick, for what SteelSeries GG may show meanwhile.
void HoldIdleScreen(ULONGLONG now, ULONGLONG until, const char* reason) {
    if (!g_app.idleHoldUntil) {
        g_app.idleHoldStart = now;
        Log("screensaver gives way to SteelSeries GG: %s", reason);
    }
    g_app.idleHoldUntil = std::max(g_app.idleHoldUntil, until);
}

// What the visualizer hears. For music and video only the apps that play it, so voices on Chat, the game and
// notification sounds stay out of the bars. When none of them is found, the Game device while virtual devices run,
// since Chat plays into a device of its own, else the headset. For any sound the headset, which hears all of it.
void ListenForVisualizer() {
    const bool media = g_app.settings.visualizer.mediaOnly;
    const RoutingSettings& routing = g_app.settings.routing;
    const bool game = media && routing.enabled && g_app.router.IsRunning() && !routing.game.empty();
    const std::wstring endpoint = game ? routing.game : g_app.mixer.OutputEndpointId();
    const std::vector<DWORD> processes = media ? g_app.media.PlayingProcesses() : std::vector<DWORD>{};
    if (g_app.audioTap->Listens(endpoint, processes)) {
        return;
    }
    g_app.audioTap->Start(endpoint, processes);
    std::string hears = processes.empty() ? (game ? "the Game device" : "the output device") : "processes";
    for (const DWORD pid : processes) {
        hears += " " + std::to_string(pid);
    }
    if (hears != g_app.audioTapHears) {
        g_app.audioTapHears = hears;
        Log("visualizer hears %s", hears.c_str());
    }
}

// What goes on the display when no add-on screen is over it.
void ShowOnDisplay(App::DisplayShows shows) {
    if (shows == g_app.displayShows) {
        return;
    }
    g_app.displayShows = shows;
    if (shows == App::DisplayShows::Visualizer) {
        ListenForVisualizer();
        if (!g_app.visualizer) {
            g_app.visualizer = CreateVisualizer(g_app.audioTap);
        }
        g_app.display.Play(g_app.visualizer);
        Log("visualizer on");
        return;
    }
    g_app.audioTap->Stop();
    if (shows == App::DisplayShows::Screensaver) {
        g_app.display.Play(g_app.idleAnimation);
        Log("screensaver on");
    } else if (shows == App::DisplayShows::AddOn) {
        g_app.display.Play(g_app.addOnIdleScreen);
        Log("add-on idle screen on");
    } else {
        g_app.display.Pause();
        Log("display back to the headset");
    }
}

// Something plays that the visualizer shows for, or an add-on's idle screen in its place while the visualizer is
// off: any sound, or media an app tells Windows about. For a moment after the headset or the app is used it gives
// way to the GameDAC's own screen, so a volume change shows there.
bool PlaybackWanted(ULONGLONG now, ULONGLONG deviceEvent, bool addOn) {
    const VisualizerSettings& visualizer = g_app.settings.visualizer;
    if (!(visualizer.enabled || addOn) || !g_app.features || !g_app.features->oled) {
        return false;
    }
    if (visualizer.mediaOnly && now - g_app.mediaCheckTick >= kMediaCheckMs) {
        g_app.mediaCheckTick = now;
        if (g_app.media.AnyPlaying()) {
            g_app.mediaPlayingTick = now;
        }
    }
    const ULONGLONG used = std::max(deviceEvent, g_app.lastActivityTick);
    if (used && now - used < kDisplayYieldMs) {
        return false;
    }
    const ULONGLONG playing = visualizer.mediaOnly ? g_app.mediaPlayingTick : g_app.lastSoundTick;
    return playing && now - playing < kVisualizerLingerMs;
}

void StopIdleScreen() {
    KillTimer(g_app.window, kTimerIdleScreen);
    g_app.audioTap->Stop();
    g_app.displayShows = App::DisplayShows::Device;
    g_app.playbackShown = false;
    g_app.addOns.SetIdleShown(false);
    g_app.display.Close();
    UpdateGgWatch();
    g_app.idleAnimation.reset();
    if (g_app.idleShowing) {
        g_app.idleShowing = false;
        PushIdleScreen();
    }
}

// Plays the screensaver on the headset display while nothing plays and nobody uses the headset.
void CheckIdleScreen() {
    if (!g_app.display.IsOpen()) {
        return;
    }
    const ULONGLONG now = GetTickCount64();
    const bool sound = g_app.mixer.PeakLevel() > kSilencePeak;
    if (sound) {
        g_app.lastSoundTick = now;
        if (!g_app.soundRun) {
            g_app.soundRun = true;
            g_app.heardBeforeRun = g_app.lastHeardSoundTick;
        }
    } else {
        g_app.soundRun = false;
    }
    // An add-on that stopped sending its idle screen leaves the display to the rest.
    if (g_app.addOnIdle && !g_app.addOnScreens.IdleCard(now)) {
        g_app.addOnIdle = false;
        PushIdleScreen();
    }
    const ULONGLONG deviceEvent = g_app.device.LastEventTick();
    // While one of SteelSeries GG's apps may show something, the screensaver holds still instead of drawing
    // over it; GG's frames, animated or not, stay on the display. After the hold the screensaver goes on or
    // gives the display back as usual. Using the headset or the app ends the hold.
    if (g_app.display.IsPlaying() && g_app.ggScreen.Any()) {
        // What a helper handed GG, with or without sound, since the headset or the app was last used.
        for (const GgScreenApp app : {GgScreenApp::Discord, GgScreenApp::Track, GgScreenApp::Visualizer}) {
            const ULONGLONG tick = g_app.ggWatch.LastEvent(app);
            if (tick > deviceEvent && tick > g_app.lastActivityTick && now < tick + GgShowMs(app)) {
                HoldIdleScreen(now, tick + GgShowMs(app), GgAppName(app));
            }
        }
        // Someone talking in a Discord voice channel stays on the display as long as they talk.
        if (g_app.ggScreen.discord && g_app.mixer.AppPeak(IsDiscordApp) > kChatActivePeak) {
            HoldIdleScreen(now, now + kGgMessageMs, "Discord sound");
        }
    }
    if (g_app.idleHoldUntil &&
        (now >= g_app.idleHoldUntil || deviceEvent > g_app.idleHoldStart || g_app.lastActivityTick > g_app.idleHoldStart)) {
        g_app.idleHoldUntil = 0;
    }
    g_app.display.Hold(g_app.idleHoldUntil != 0);
    if (g_app.idleHoldUntil) {
        UpdateGgWatch();
        return;
    }
    const bool used = deviceEvent >= g_app.idlePreviewStart || g_app.lastActivityTick > g_app.idlePreviewStart;
    if (sound || used) {
        g_app.idlePreviewUntil = 0;
    }
    if (used || (g_app.idleManualUntil && now >= g_app.idleManualUntil)) {
        if (g_app.idleManualUntil && now >= g_app.idleManualUntil && !g_app.idlePinned) {
            // After a test the screensaver waits its whole delay again.
            g_app.lastActivityTick = now;
        }
        g_app.idleManual = false;
        g_app.idleManualUntil = 0;
    }
    // With the screensaver kept on while sound plays, sound does not delay it; only using the headset or the app does.
    const ULONGLONG activity = g_app.settings.idleScreen.whileSound
                                   ? std::max({g_app.whileSoundTick, g_app.lastActivityTick, deviceEvent})
                                   : std::max({g_app.lastSoundTick, g_app.lastActivityTick, deviceEvent});
    const ULONGLONG delay = static_cast<ULONGLONG>(g_app.settings.idleScreen.delaySeconds) * 1000;
    // Turned on by the hotkey, the screensaver stays; using the headset or the app shows the GameDAC's own screen
    // for a moment, so a volume change shows there.
    const ULONGLONG lastUse = std::max(deviceEvent, g_app.lastActivityTick);
    const bool pinned = g_app.idlePinned && !(lastUse && now - lastUse < kDisplayYieldMs);
    // SteelSeries GG may draw on the same display too; the screensaver runs regardless.
    const bool byHand = g_app.idleManual || pinned || now < g_app.idlePreviewUntil;
    // An add-on's idle screen takes the screensaver's place, except while the animation is tested.
    const bool testing = g_app.idleAnimation && (g_app.idleManual || now < g_app.idlePreviewUntil);
    const bool addOn = g_app.addOnIdle && !testing;
    const bool idle = g_app.idleAnimation && (byHand || now - activity >= delay);
    // While something plays the visualizer shows, or with the visualizer off the add-on's screen; a screensaver
    // started by hand goes first.
    const bool playback = !byHand && PlaybackWanted(now, deviceEvent, addOn);
    const bool visualize = playback && g_app.settings.visualizer.enabled;
    const bool addOnPlayback = playback && !visualize && addOn;
    // Once what they showed for ends, the add-on's screen comes back without waiting the delay again: sound counts
    // for it only while the display showed nothing for it, and the sound that led up to the music, before Windows
    // told it plays, counts as the music.
    if ((visualize || addOnPlayback) && !g_app.playbackShown && g_app.soundRun) {
        g_app.lastHeardSoundTick = g_app.heardBeforeRun;
    } else if (sound && !visualize && !addOnPlayback) {
        g_app.lastHeardSoundTick = now;
    }
    const ULONGLONG addOnActivity = g_app.settings.idleScreen.whileSound
                                        ? std::max({g_app.whileSoundTick, g_app.lastActivityTick, deviceEvent})
                                        : std::max({g_app.lastHeardSoundTick, g_app.lastActivityTick, deviceEvent});
    const bool addOnIdle = addOn && (byHand || now - addOnActivity >= delay);
    const App::DisplayShows shows = visualize                    ? App::DisplayShows::Visualizer
                                    : addOnPlayback || addOnIdle ? App::DisplayShows::AddOn
                                    : idle && !addOn             ? App::DisplayShows::Screensaver
                                                                 : App::DisplayShows::Device;
    g_app.playbackShown = visualize || addOnPlayback;
    ShowOnDisplay(shows);
    if (shows == App::DisplayShows::Visualizer) {
        // Another app may start playing, or the devices change, while the visualizer shows.
        ListenForVisualizer();
    }
    g_app.addOns.SetIdleShown(shows == App::DisplayShows::AddOn);
    const bool animation = idle && !addOn;
    if (animation != g_app.idleShowing) {
        g_app.idleShowing = animation;
        PushIdleScreen();
    }
    UpdateGgWatch();
}

// Gives the display the add-on's latest idle screen; when one comes or goes, the display follows.
void UpdateAddOnIdle() {
    const std::optional<AddOnCard> card = g_app.addOnScreens.IdleCard(GetTickCount64());
    if (card) {
        g_app.addOnIdleScreen->Show(*card);
    }
    if (card.has_value() != g_app.addOnIdle) {
        g_app.addOnIdle = card.has_value();
        PushIdleScreen();
        CheckIdleScreen();
    }
}

// Discord flashing on the taskbar has a message that GG's Discord app puts on the display: the screensaver
// holds still meanwhile, as it does for Discord's sound.
void OnWindowFlash(HWND window) {
    if (!g_app.display.IsPlaying() || !g_app.ggScreen.discord) {
        return;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    HANDLE process = pid ? OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid) : nullptr;
    if (!process) {
        return;
    }
    wchar_t path[MAX_PATH];
    DWORD length = MAX_PATH;
    const bool known = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);
    if (!known) {
        return;
    }
    if (IsDiscordApp(FileNameOf(path))) {
        const ULONGLONG now = GetTickCount64();
        HoldIdleScreen(now, now + kGgMessageMs, "Discord flashes");
        CheckIdleScreen();
    }
}

// The screensaver hotkey: turns it on until the hotkey is pressed again, or off when it is on or shows.
// Without a chosen animation the popup says where to pick one.
void ToggleScreensaver() {
    if (!g_app.display.IsOpen() || (!g_app.idleAnimation && !g_app.addOnIdle)) {
        if (g_app.settings.showPopup) {
            g_app.osd->ShowMessage(kGlyphScreensaver, T(Text::ScreensaverOffTitle), T(Text::ScreensaverOffText));
        }
        return;
    }
    const ULONGLONG now = GetTickCount64();
    if (g_app.idlePinned || g_app.displayShows == App::DisplayShows::Screensaver ||
        g_app.displayShows == App::DisplayShows::AddOn) {
        g_app.idlePinned = false;
        g_app.idleManual = false;
        g_app.idleManualUntil = 0;
        g_app.idlePreviewUntil = 0;
        g_app.lastActivityTick = now;
    } else {
        g_app.idlePinned = true;
        g_app.idleManual = false;
        g_app.idleManualUntil = 0;
        g_app.idlePreviewStart = now;
    }
    Log("screensaver %s by the hotkey", g_app.idlePinned ? "on" : "off");
    CheckIdleScreen();
}

void StartIdleScreen(bool preview);

// The Test button: the chosen screensaver for a few seconds, also while sound plays.
void TestScreensaver() {
    StartIdleScreen(false);
    if (!g_app.display.IsOpen() || !g_app.idleAnimation) {
        return;
    }
    const ULONGLONG now = GetTickCount64();
    g_app.idleManual = true;
    g_app.idleManualUntil = now + kIdlePreviewMs;
    g_app.idlePreviewStart = now;
    CheckIdleScreen();
    PushIdleScreen();
}

// The add-on screen that belongs on the display now; force puts it there again, e.g. after the display reopened.
void UpdateAddOnScreen(bool force = false) {
    const ULONGLONG now = GetTickCount64();
    ULONGLONG next = 0;
    std::optional<AddOnCard> card = g_app.addOnScreens.Current(now, next);
    // A notice of the app's own goes over the add-ons' screens for its moment.
    if (g_app.noticeUntil > now) {
        card = g_app.noticeCard;
        next = next > now ? std::min(next, g_app.noticeUntil) : g_app.noticeUntil;
    }
    if (force || card != g_app.addOnCard) {
        g_app.addOnCard = card;
        g_app.display.SetOverlay(card ? CreateAddOnScreen(*card) : nullptr);
    }
    if (next > now) {
        SetTimer(g_app.window, kTimerAddOnScreen, static_cast<UINT>(next - now + 1), nullptr);
    } else {
        KillTimer(g_app.window, kTimerAddOnScreen);
    }
}

void UpdateDisplayUse();

// Noise control was switched on the headset: a popup and, on base stations with a display, the screen say which
// mode it is now.
void ShowNoiseControl(int mode) {
    const Text title = mode == 2 ? Text::NoiseCancellingOn : mode == 1 ? Text::TransparencyOn : Text::NoiseControlOff;
    if (g_app.settings.noisePopup) {
        g_app.osd->ShowMessage(kGlyphHeadset, T(title), DeviceName());
    }
    if (g_app.settings.noiseScreen && g_app.features && g_app.features->oled && !g_app.ggRunning &&
        g_app.device.Display()) {
        const Text option = mode == 2 ? Text::OptNoiseCancelling : mode == 1 ? Text::OptTransparency : Text::OptOff;
        g_app.noticeCard = {kIconHeadset, T(Text::NoiseControl), T(option), {}};
        g_app.noticeUntil = GetTickCount64() + kNoiseNoticeMs;
        if (g_app.display.IsOpen()) {
            UpdateAddOnScreen();
        } else {
            UpdateDisplayUse();
        }
    }
}

// The mode the app sets in place of the ANC a press of the headset's button just turned on (Settings::noiseButton):
// transparency toggled from the mode before, or that mode again; -1 leaves the headset's own.
int NoiseButtonMode(int before, int after, ULONGLONG now) {
    if (!g_app.features || !g_app.features->noiseButton || after != kNoiseCancelling ||
        before == kNoiseCancelling || now - g_app.noiseLevelTick > kNoiseButtonMs) {
        return -1;
    }
    switch (g_app.settings.noiseButton) {
    case NoiseButton::Transparency: return before == kNoiseTransparent ? 0 : kNoiseTransparent;
    case NoiseButton::Nothing: return before;
    case NoiseButton::Headset: break;
    }
    return -1;
}

// The display is open for the screensaver, for the visualizer, for add-on screens while the add-ons run and for
// the app's own notices; its regular check runs while it is open.
void UpdateDisplayUse() {
    const bool wanted = g_app.idleAnimation || g_app.addOns.ServesScreens() || g_app.settings.visualizer.enabled ||
                        g_app.noticeUntil > GetTickCount64();
    if (!g_app.display.IsOpen() && wanted) {
        const std::optional<DisplayCollection> collection =
            g_app.device.IsOpen() ? g_app.device.Display() : std::nullopt;
        if (collection && g_app.display.Open(*collection)) {
            UpdateIdleBadge();
            UpdateAddOnScreen(true);
        }
    } else if (g_app.display.IsOpen() && !wanted) {
        g_app.audioTap->Stop();
        g_app.displayShows = App::DisplayShows::Device;
        g_app.playbackShown = false;
        g_app.addOns.SetIdleShown(false);
        g_app.display.Close();
    }
    if (g_app.display.IsOpen()) {
        SetTimer(g_app.window, kTimerIdleScreen, kIdleCheckMs, nullptr);
    } else {
        KillTimer(g_app.window, kTimerIdleScreen);
    }
}

std::wstring AddOnNoteKey(const std::wstring& path) {
    std::wstring key = path;
    CharLowerBuffW(key.data(), static_cast<DWORD>(key.size()));
    return key;
}

void PushAddOns() {
    ui::AddOnsView view;
    view.display = g_app.device.IsOpen() && g_app.device.Display().has_value();
    view.state = g_app.addOns.IsServing() ? ui::AddOnsView::State::Running
                 : g_app.ggRunning        ? ui::AddOnsView::State::GgRunning
                 : !view.display          ? ui::AddOnsView::State::NoDisplay
                                          : ui::AddOnsView::State::Off;
    for (const AddOnSettings& addOn : g_app.settings.addOns) {
        const bool running = g_app.addOns.IsRunning(addOn.path);
        view.running.push_back(running);
        // A program that stopped takes its status line with it.
        const auto note = g_app.addOnNotes.find(AddOnNoteKey(addOn.path));
        if (note != g_app.addOnNotes.end() && !running) {
            g_app.addOnNotes.erase(note);
        }
        view.notes.push_back(running && note != g_app.addOnNotes.end() ? AddOnText(&note->second) : std::wstring{});
    }
    g_app.panel->SetAddOns(view);
}

// Third-party add-ons run while SteelSeries GG is closed; those that draw also need a headset display.
void UpdateAddOns() {
    const std::optional<DisplayCollection> display = g_app.device.IsOpen() ? g_app.device.Display() : std::nullopt;
    const int displayRows = display ? display->spec.height : 0;
    if (displayRows > 0) {
        g_app.addOnScreens.SetDisplayRows(displayRows);
    }
    const bool screens = g_app.addOns.ServesScreens();
    g_app.addOns.Update(!g_app.ggRunning, displayRows, g_app.settings.addOns, g_app.window, WM_APP_GAMESENSE);
    if (screens != g_app.addOns.ServesScreens()) {
        if (!g_app.addOns.ServesScreens()) {
            g_app.addOnScreens.Clear();
            UpdateAddOnIdle();
        }
        UpdateDisplayUse();
    }
    UpdateAddOnScreen();
    PushAddOns();
}

// The headset's status for the add-ons that read it (the MQTT add-on): a JSON object in which a field is null while
// unknown and missing where the headset has no such thing.
void PublishAddOnStatus() {
    std::string json;
    auto field = [&json](const char* name, const std::string& value) {
        json += (json.empty() ? "{\"" : ",\"") + std::string(name) + "\":" + value;
    };
    auto quoted = [](std::wstring_view text) {
        std::string out = "\"";
        for (const char c : Utf8(text)) {
            if (c == '"' || c == '\\') {
                out += '\\';
                out += c;
            } else if (static_cast<unsigned char>(c) >= 0x20) {
                out += c;
            }
        }
        return out + "\"";
    };
    const bool open = g_app.device.IsOpen() && g_app.features;
    const HeadsetState& state = g_app.headset;
    field("connected", open && !state.headsetOff ? "true" : "false");
    field("model", open ? quoted(g_app.device.Model()->name) : "null");
    if (open) {
        const HeadsetFeatures& features = *g_app.features;
        if (features.batteryQuery || state.battery >= 0) {
            field("battery", state.battery >= 0 ? std::to_string(state.battery) : "null");
            field("charging", state.battery < 0 ? "null" : state.charging ? "true" : "false");
        }
        if (state.spareBattery >= 0) {
            field("spareBattery", std::to_string(state.spareBattery));
        }
        if (features.FindSetting(kNoiseControlCommand)) {
            const int mode = state.values[kNoiseControlCommand];
            field("noiseControl", mode == kNoiseCancelling    ? "\"anc\""
                                  : mode == kNoiseTransparent ? "\"transparency\""
                                  : mode == 0                 ? "\"off\""
                                                              : "null");
        }
        if (features.bluetooth) {
            const char* bluetooth = "null";
            switch (state.bluetooth) {
            case BluetoothState::Off: bluetooth = "\"off\""; break;
            case BluetoothState::Pairing: bluetooth = "\"pairing\""; break;
            case BluetoothState::On: bluetooth = "\"on\""; break;
            case BluetoothState::Connected: bluetooth = "\"connected\""; break;
            case BluetoothState::Unknown: break;
            }
            field("bluetooth", bluetooth);
        }
    }
    json += "}";
    g_app.addOns.SetStatus(json);
}

// (Re)starts the screensaver with the current settings; preview shows it right away.
void StartIdleScreen(bool preview) {
    StopIdleScreen();
    const IdleScreenSettings& idle = g_app.settings.idleScreen;
    const std::optional<DisplayCollection> collection = g_app.device.IsOpen() ? g_app.device.Display() : std::nullopt;
    if (!collection || idle.animation == IdleAnimationKind::Off) {
        if (idle.animation == IdleAnimationKind::Off) {
            g_app.idlePinned = false;
        }
        UpdateDisplayUse();
        return;
    }
    g_app.idleAnimation = CreateIdleAnimation(idle.animation, idle.image);
    if (!g_app.idleAnimation || !g_app.display.Open(*collection)) {
        g_app.idleAnimation.reset();
        UpdateDisplayUse();
        return;
    }
    UpdateIdleBadge();
    UpdateAddOnScreen(true);
    const ULONGLONG now = GetTickCount64();
    g_app.lastActivityTick = now;
    g_app.idlePreviewStart = now;
    g_app.idlePreviewUntil = preview ? now + kIdlePreviewMs : 0;
    g_app.idleManual = false;
    g_app.idleManualUntil = 0;
    SetTimer(g_app.window, kTimerIdleScreen, kIdleCheckMs, nullptr);
    CheckIdleScreen();
}

// With the log on and no supported headset, a SteelSeries headset OpenChatMix does not know is recognized by its
// audio devices, and its HID reports go into the log for adding it later.
void ProbeUnsupportedHeadsets() {
    if (!g_app.settings.log) {
        return;
    }
    std::vector<uint16_t> productIds;
    std::vector<AudioEndpoint> endpoints = ListRenderEndpoints(true);
    const std::vector<AudioEndpoint> captures = ListCaptureEndpoints();
    endpoints.insert(endpoints.end(), captures.begin(), captures.end());
    for (const AudioEndpoint& endpoint : endpoints) {
        const std::optional<uint16_t> productId = endpoint.steelSeriesProductId;
        if (productId && !FindAudioModel(*productId) &&
            std::find(productIds.begin(), productIds.end(), *productId) == productIds.end()) {
            productIds.push_back(*productId);
        }
    }
    std::sort(productIds.begin(), productIds.end());
    g_app.probe.Start(productIds);
}

// The log was turned on or off in Settings: it takes effect at once, with the hang watch and the probe for
// unknown headsets that come with it.
void ApplyLogSetting() {
    const std::wstring directory = ConfigDirectory();
    SaveLogSetting(g_app.iniPath, g_app.settings.log);
    if (!g_app.settings.log) {
        Log("log off");
        g_app.hangWatch.Stop();
        g_app.probe.Stop();
        LogClose();
        return;
    }
    LogOpen(directory + L"\\OpenChatMix.log");
    Log("log on: %s %s", Utf8(ExePath()).c_str(), APP_VERSION_STRING);
    g_app.hangWatch.Start(g_app.window, directory);
    if (g_app.device.IsOpen()) {
        Log("headset: %ls (%04x)", g_app.device.Model()->name, g_app.device.Model()->productId);
    } else {
        ProbeUnsupportedHeadsets();
    }
}

// The charging case of a headset that has one (GameBuds), opened beside it for the case's battery.
void ConnectChargingCase() {
    if (!g_app.device.IsOpen() || !g_app.features || !g_app.features->chargingCase || g_app.chargingCase.IsOpen()) {
        return;
    }
    if (g_app.chargingCase.Open(g_app.window, true)) {
        Log("charging case: %ls", g_app.chargingCase.Model()->name);
        g_app.chargingCase.Start(Levels{});
    }
}

// GG sends every GameDAC 0xAA packet as a 1025-byte feature report and follows it ~55 ms later with an output report
// a5 [LED mask] 0a. The earcups share bits 0-1, the mic is bit 2, the muted mic bit 3.
constexpr uint8_t kLightZoneMasks[] = {0x03, 0x03, 0x04, 0x08};

// Queues the a5 that makes the GameDAC show a zone just sent; one already queued for the same LEDs is dropped.
void CommitLightZone(uint8_t zone) {
    if (zone >= std::size(kLightZoneMasks)) {
        return;
    }
    const uint8_t mask = kLightZoneMasks[zone];
    std::erase_if(g_app.pacedHeadsetCommands, [mask](const auto& cmd) {
        return !cmd.feature && cmd.bytes.size() >= 2 && cmd.bytes[0] == 0xA5 && cmd.bytes[1] == mask;
    });
    QueueHeadsetCommand({0xA5, mask, 0x0A, 0x00, 0x00, 0x00});
}

void ConnectDevice() {
    if (g_app.device.IsOpen()) {
        ConnectChargingCase();
        return;
    }
    if (g_app.device.Open(g_app.window)) {
        g_app.probe.Stop();
        const DeviceModel& model = *g_app.device.Model();
        Log("connected: %ls", model.name);
        g_app.features = &FeaturesFor(model.family);
        g_app.headset = HeadsetState();
        g_app.dialLevels.reset();
        LoadHeadsetState(g_app.iniPath, model.productId, *g_app.features, g_app.headset);
        g_app.mixer.SetTarget(&model);
        // A knob that mixes in the headset and is not read leaves the panel at the middle.
        g_app.levels = MixesInHeadset(model) && !ReportsDial(model) && !g_app.settings.balanceInApp
                           ? Levels{}
                           : DialLevels(g_app.levels);
        g_app.panel->SetLevels(g_app.levels);
        g_app.device.Start(g_app.levels);
        RestoreChipEqualizer();
        // The saved light zones go to the GameDAC again on every connection, once Start() settles.
        bool queuedLights = false;
        for (const auto& group : g_app.features->sections) {
            for (const auto& setting : group.settings) {
                const int val = g_app.headset.values[setting.command];
                if (setting.wire == SettingWire::IlluminationZone && val >= 0) {
                    QueueHeadsetCommand(SettingCommand(*g_app.features, g_app.headset, setting.command, val),
                                        true, kStartupLightDelayMs);
                    CommitLightZone(static_cast<uint8_t>(setting.command - setting.prefix));
                    queuedLights = true;
                }
            }
        }
        if (queuedLights) {
            QueueHeadsetCommand({0xA3, 0x00});
        }
        ConnectChargingCase();
        StartIdleScreen(false);
        UpdateAddOns();
        SetTimer(g_app.window, kTimerProfileHeadset, kProfileHeadsetDelayMs, nullptr);
    } else {
        Log("no supported headset");
        g_app.mixer.SetTarget(nullptr);
        ProbeUnsupportedHeadsets();
    }
    g_app.panel->SetBalanceDial(HasBalanceDial());
    PushBalanceOnHeadset();
    if (!g_app.settings.routing.enabled) {
        UpdateMixerEndpoints();
    }
    ApplyLevels();
    RefreshOutputName();
    UpdateStatus();
    PushHeadset();
    RefreshApps();
    NotifyGg();
    // In virtual device mode the headset may be the output, and may give Game and Chat devices of its own. A headset
    // without them gets virtual devices on its own again.
    RoutingSettings& routing = g_app.settings.routing;
    if (g_app.device.IsOpen() && !HeadsetMixes() && routing.headsetDevices) {
        routing.headsetDevices = false;
        Save();
    }
    if (routing.enabled && (routing.output.empty() || routing.game.empty() || routing.chat.empty())) {
        StartRouting();
    } else if (!routing.enabled) {
        // Apps that already play move to the devices of a headset that mixes by its dial.
        SyncAppRouting();
    }
}

// Sends the start sequence again, e.g. after SteelSeries GG released the headset.
void ReinitializeDevice(const char* reason) {
    if (g_app.device.IsOpen()) {
        Log("re-initializing headset: %s", reason);
        g_app.device.Start(g_app.levels);
    }
}

void ReconnectDevice() {
    Log("reconnect requested");
    StopIdleScreen();
    g_app.device.Close();
    ConnectDevice();
}

void HandleDeviceLost() {
    Log("headset lost");
    g_app.chargingCase.Close();
    KillTimer(g_app.window, kTimerProfileHeadset);
    KillTimer(g_app.window, kTimerHeadsetQueue);
    g_app.chipCurve.reset();
    g_app.chipPending.reset();
    g_app.pacedEqCommands.clear();
    g_app.pacedHeadsetCommands.clear();
    SaveHeadset();
    StopIdleScreen();
    g_app.device.Close();
    UpdateAddOns();
    g_app.features = nullptr;
    g_app.mixer.SetTarget(nullptr);
    g_app.panel->SetBalanceDial(false);
    PushBalanceOnHeadset();
    if (!g_app.settings.routing.enabled) {
        UpdateMixerEndpoints();
    }
    ApplyLevels();
    RefreshOutputName();
    UpdateStatus();
    PushHeadset();
    RefreshApps();
    if (!g_app.settings.routing.enabled) {
        // Apps sent to the devices of a headset that mixes by its dial go back to the default.
        SyncAppRouting();
    }
    if (g_app.settings.routing.enabled) {
        UpdateRouting();
    }
    // One retry covers transient read errors; real unplug/replug is handled by WM_DEVICECHANGE.
    SetTimer(g_app.window, kTimerReconnect, kReconnectDelayMs, nullptr);
}

std::optional<NamedEq> FindEqPreset(const std::wstring& name, EqChannel channel) {
    for (const auto& list : {BuiltinEqPresets(channel), SonarEqPresets(channel), LoadParametricPresets()}) {
        for (const auto& preset : list) {
            if (_wcsicmp(preset.name.c_str(), name.c_str()) == 0) {
                return preset;
            }
        }
    }
    return std::nullopt;
}

// The equalizers as they were before the game profile in effect set its presets; false when it set none.
bool RestoreProfileEqualizers() {
    App::ProfileRestore& restore = g_app.profileRestore;
    bool equalizers = false;
    for (auto [saved, state] : {std::pair{&restore.gameEq, &g_app.settings.gameEq},
                                std::pair{&restore.chatEq, &g_app.settings.chatEq},
                                std::pair{&restore.mediaEq, &g_app.settings.mediaEq},
                                std::pair{&restore.auxEq, &g_app.settings.auxEq}}) {
        if (*saved) {
            *state = **saved;
            saved->reset();
            equalizers = true;
        }
    }
    return equalizers;
}

// A copy of the profile in effect, as ApplyProfile may change the settings that hold it.
std::optional<GameProfile> ActiveProfile() {
    if (g_app.activeProfile.empty()) {
        return std::nullopt;
    }
    for (const auto& profile : g_app.settings.profiles) {
        if (_wcsicmp(profile.exe.c_str(), g_app.activeProfile.c_str()) == 0) {
            return profile;
        }
    }
    return std::nullopt;
}

// The headset equalizer preset a profile sets on the connected headset: from the headset's own settings in the
// profile, otherwise from those for all devices.
int ProfileHeadsetEq(const GameProfile& profile) {
    for (const auto& [device, sound] : profile.devices) {
        if (IsModelAudio(*g_app.device.Model(), SteelSeriesProductOf(device))) {
            return sound.headsetEq;
        }
    }
    return profile.sound.headsetEq;
}

// Sets the connected headset's equalizer preset as the profile wants it, or, without a profile or one that leaves
// it alone, puts back the preset it had before a profile changed it.
void ApplyProfileHeadsetEq(const GameProfile* profile) {
    if (!g_app.features || !g_app.device.IsOpen()) {
        return;
    }
    std::map<uint16_t, int>& before = g_app.profileRestore.headsetEq;
    const uint16_t productId = g_app.device.Model()->productId;
    const int wanted = profile ? ProfileHeadsetEq(*profile) : -1;
    const auto saved = before.find(productId);
    if (wanted >= 0) {
        if (g_app.headset.eqPreset != wanted) {
            if (saved == before.end()) {
                before[productId] = g_app.headset.eqPreset;
            }
            g_app.host.OnEqualizerPreset(wanted);
        }
    } else if (saved != before.end()) {
        Log("headset equalizer preset %d back", saved->second);
        g_app.host.OnEqualizerPreset(saved->second);
        before.erase(saved);
    }
}

void RestoreProfile() {
    App::ProfileRestore& restore = g_app.profileRestore;
    if (restore.levels) {
        SetLevels(*restore.levels, false);
    }
    if (RestoreProfileEqualizers()) {
        ScheduleSave();
        PushEqualizers();
    }
    ApplyProfileHeadsetEq(nullptr);
    std::map<uint16_t, int> headsets = std::move(restore.headsetEq);
    restore = {};
    restore.headsetEq = std::move(headsets);
    PushSettings();
}

// Also used when the running game's profile is edited: what the profile no longer sets goes back,
// and the values to restore stay the ones from before the game started.
void ApplyProfile(const GameProfile& profile) {
    App::ProfileRestore& restore = g_app.profileRestore;
    if (profile.balance) {
        if (!restore.levels) {
            restore.levels = g_app.levels;
        }
        SetLevels(DialLevels(LevelsFromBalance(*profile.balance)), false);
    } else if (restore.levels) {
        SetLevels(*restore.levels, false);
        restore.levels.reset();
    }
    // Each channel's preset; a channel the profile leaves alone gets back what it had before.
    auto applyEq = [](const std::wstring& name, EqChannel channel, EqChannelSettings& state,
                      std::optional<EqChannelSettings>& saved) {
        const auto preset = name.empty() ? std::nullopt : FindEqPreset(name, channel);
        if (preset) {
            if (!saved) {
                saved = state;
            }
            state.enabled = true;
            state.preset = preset->name;
            AssignBands(state.eq, preset->eq);
            return true;
        }
        if (saved) {
            state = *saved;
            saved.reset();
            return true;
        }
        return false;
    };
    // The presets for the device the equalizers belong to now.
    const ProfileSound& sound = profile.SoundFor(g_app.settings.outputDevice);
    bool equalizers = applyEq(sound.gameEq, EqChannel::Game, g_app.settings.gameEq, restore.gameEq);
    equalizers = applyEq(sound.chatEq, EqChannel::Chat, g_app.settings.chatEq, restore.chatEq) || equalizers;
    equalizers = applyEq(sound.mediaEq, EqChannel::Media, g_app.settings.mediaEq, restore.mediaEq) || equalizers;
    equalizers = applyEq(sound.auxEq, EqChannel::Aux, g_app.settings.auxEq, restore.auxEq) || equalizers;
    if (equalizers) {
        ScheduleSave();
        PushEqualizers();
    }
    ApplyProfileHeadsetEq(&profile);
    PushSettings();
}

// The first configured game that runs decides the profile; reapply applies an edited active profile again.
void CheckProfiles(const ProcessSet& processes, bool reapply = false) {
    const GameProfile* match = nullptr;
    for (const auto& profile : g_app.settings.profiles) {
        if (processes.count(profile.exe)) {
            match = &profile;
            break;
        }
    }
    const std::wstring exe = match ? match->exe : L"";
    if (_wcsicmp(exe.c_str(), g_app.activeProfile.c_str()) == 0) {
        if (match && reapply) {
            const GameProfile profile = *match;
            ApplyProfile(profile);
        }
        return;
    }
    if (!g_app.activeProfile.empty()) {
        Log("profile off: %s", Utf8(g_app.activeProfile).c_str());
        RestoreProfile();
    }
    g_app.activeProfile = exe;
    if (match) {
        Log("profile on: %s", Utf8(exe).c_str());
        const GameProfile profile = *match;
        ApplyProfile(profile);
    }
}

// The equalizers and plugins of the virtual device channels belong to the output they play on: another headset or pair
// of speakers brings its own, or starts with none. The first output seen takes them as they are.
void FollowOutputSound() {
    Settings& settings = g_app.settings;
    const std::wstring key = SoundDeviceKey(g_app.outputId);
    if (key.empty() || key == settings.outputDevice) {
        return;
    }
    if (!settings.outputDevice.empty()) {
        // A game profile's presets go back first, so each device keeps its own; then the profile applies again with
        // the presets it has for this device.
        const std::optional<GameProfile> profile = ActiveProfile();
        if (profile) {
            RestoreProfileEqualizers();
        }
        // The previous device's plugins close, their settings saved.
        for (const EqChannel channel : kOutputChains) {
            UnloadPlugins(channel);
        }
        settings.otherOutputs[settings.outputDevice] = {settings.outputDeviceName, TakeOutputSound(settings)};
        const auto kept = settings.otherOutputs.find(key);
        const bool known = kept != settings.otherOutputs.end();
        Log("output sound settings: %s for %s", known ? "kept" : "new", Utf8(key).c_str());
        PutOutputSound(settings, known ? kept->second.sound : OutputSound{});
        if (known) {
            settings.otherOutputs.erase(kept);
        }
        settings.outputDevice = key;
        settings.outputDeviceName = g_app.outputName;
        PushEqualizers();
        SyncOutputPlugins();
        if (profile) {
            ApplyProfile(*profile);
        }
        g_app.panel->ForgetEqualizerUndo(false);
    }
    if (settings.outputDevice.empty()) {
        Log("output sound settings belong to %s", Utf8(key).c_str());
    }
    settings.outputDevice = key;
    settings.outputDeviceName = g_app.outputName;
    Save();
    PushSettings();
}

void WatchGg() {
    // The routing latency settles once audio flows; refresh it with the same low-frequency tick.
    if (g_app.settings.routing.enabled && g_app.panel->IsVisible()) {
        UpdateRouting();
    }
    if (g_app.settings.mic.enabled && g_app.panel->IsVisible()) {
        PushMic();
    }
    // The process list serves game profiles and, with a SteelSeries headset, noticing GG.
    if (g_app.settings.profiles.empty() && g_app.activeProfile.empty() && !g_app.device.IsOpen() && !g_app.ggRunning) {
        return;
    }
    std::vector<GgHelperProcess> helpers;
    const ProcessSet processes = RunningProcesses(&helpers);
    CheckProfiles(processes);
    const bool running = IsGgRunning(processes);
    // Without GG, helpers that run are OpenChatMix's own add-ons or left over: nothing GG draws.
    if (!running) {
        helpers.clear();
    }
    const GgScreenApps screenApps = FindGgScreenApps(helpers);
    g_app.ggHelpers = std::move(helpers);
    if (screenApps != g_app.ggScreen) {
        g_app.ggScreen = screenApps;
        Log("SteelSeries GG apps on the display: %s",
            screenApps.names.empty() ? "none" : Utf8(screenApps.names).c_str());
        PushIdleScreen();
    }
    UpdateGgWatch();
    if (g_app.addOns.CheckProcesses()) {
        PushAddOns();
    }
    if (running == g_app.ggRunning) {
        return;
    }
    g_app.ggRunning = running;
    Log("SteelSeries GG %s", running ? "started" : "stopped");
    // GG runs its own helpers; the add-ons give way to them before they start.
    UpdateAddOns();
    CheckIdleScreen();
    if (running) {
        NotifyGg();
    } else {
        g_app.ggDismissed = false;
        g_app.ggNotified = false;
        ReinitializeDevice("SteelSeries GG stopped");
    }
    UpdateStatus();
}

void ShowTrayMenu(int x, int y) {
    g_app.trayFlyout->HideCard();
    // Open is what a click on the icon opens; the other form follows it.
    const bool window = g_app.panel->TrayMode() == PanelMode::Window;
    g_app.autostart.reset();
    std::vector<ui::TrayFlyout::MenuEntry> entries{
        {kGlyphTrayOpen, T(Text::TrayOpen), IDM_OPEN},
        {window ? kGlyphTrayPanel : kGlyphTrayWindow, T(window ? Text::TrayOpenPanel : Text::TipOpenWindow),
         IDM_OPEN_OTHER},
        {kGlyphTraySettings, T(Text::TraySettings), IDM_SETTINGS},
        {kGlyphTrayReconnect, T(Text::TrayReconnect), IDM_RECONNECT},
        {kGlyphTrayStartup, T(Text::StartWithWindows), IDM_AUTOSTART, AutostartOn()},
        {},
        {kGlyphTrayQuit, T(Text::TrayExit), IDM_EXIT, false, true},
    };
    const RECT icon = TrayIconRect();
    // On a right-to-left taskbar the shell may give the point mirrored, as it does the icon rectangle;
    // a point beside the icon makes the menu center on the icon instead.
    POINT anchor{x, y};
    if (anchor.x < icon.left || anchor.x > icon.right) {
        anchor.x = (icon.left + icon.right) / 2;
    }
    g_app.trayFlyout->ShowMenu(icon, anchor, DeviceName() + L" · " + LevelsText(), std::move(entries));
}

bool IsSupportedArrival(WPARAM event, LPARAM data) {
    if (event != DBT_DEVICEARRIVAL || !data) {
        return false;
    }
    const auto* header = reinterpret_cast<const DEV_BROADCAST_HDR*>(data);
    if (header->dbch_devicetype != DBT_DEVTYP_DEVICEINTERFACE) {
        return false;
    }
    const auto* deviceInterface = reinterpret_cast<const DEV_BROADCAST_DEVICEINTERFACE_W*>(data);
    const auto productId = ParseSteelSeriesProductId(deviceInterface->dbcc_name);
    return productId && FindDeviceModel(*productId);
}

// The NovaChatMix prototype drives the same headset; it must not keep running next to this app.
void CloseLegacyInstance() {
    HWND legacy = FindWindowW(kLegacyWindowClass, nullptr);
    if (!legacy) {
        return;
    }
    PostMessageW(legacy, WM_CLOSE, 0, 0);
    const ULONGLONG deadline = GetTickCount64() + kLegacyExitTimeoutMs;
    while (IsWindow(legacy) && GetTickCount64() < deadline) {
        Sleep(100);
    }
}

void Cleanup() {
    if (g_app.cleanedUp) {
        return;
    }
    g_app.cleanedUp = true;
    // Leaving takes a moment (plugins, devices) and is no hang.
    g_app.hangWatch.Stop();

    // Settings that a game profile replaced are not kept.
    if (!g_app.activeProfile.empty()) {
        RestoreProfile();
    }
    g_app.settings.levels = g_app.levels;
    UnrouteApps();
    Save();
    SaveHeadset();

    StopIdleScreen();
    g_app.ggWatch.Stop();
    g_app.addOns.Stop();
    g_app.panel.reset();
    g_app.osd.reset();
    g_app.router.Stop();
    ReleaseRoutingDevices(true);
    for (const EqChannel channel : kPluginChains) {
        UnloadPlugins(channel);
    }
    g_app.mic.Stop();
    g_app.micLevels.Stop();
    g_app.pluginThread.Stop();
    g_app.probe.Stop();
    // A save still waiting for the changes to settle goes out before the headset is let go.
    if (g_app.commitPending) {
        CommitHeadset();
    }
    // Windows persists per-app volume, so every app changed by ChatMix goes back to full level.
    g_app.device.Stop();
    g_app.mixer.ResetVolumes();
    g_app.device.Close();
    g_app.mixer.Shutdown();

    for (int action = 0; action < kHotkeyCount; ++action) {
        UnregisterHotKey(g_app.window, kHotkeyIdBase + action);
    }
    if (g_app.mouseHook) {
        UnhookWindowsHookEx(g_app.mouseHook);
        g_app.mouseHook = nullptr;
    }
    WTSUnRegisterSessionNotification(g_app.window);
    RemoveTray();
    if (g_app.deviceNotify) {
        UnregisterDeviceNotification(g_app.deviceNotify);
        g_app.deviceNotify = nullptr;
    }
    Log("exit");
}

void Host::OnBalanceChanged(int balance) {
    SetLevels(DialLevels(LevelsFromBalance(balance)), false);
}

void Host::OnGroupChanged(const ui::AppItem& app, AppGroup group) {
    g_app.settings.ignoredApps.erase(app.exe);
    g_app.settings.SetGroup(app.exe, group, app.path);
    if (group == AppGroup::Media || group == AppGroup::Aux) {
        g_app.mixer.RestoreApp(app.exe);
    }
    Save();
    PushSettings();
    ApplyLevels();
    RefreshApps();
    RouteApps();
}

void Host::OnAppRemoved(const ui::AppItem& app) {
    if (g_app.settings.GroupOf(app.exe) == AppGroup::Game) {
        g_app.settings.ignoredApps.insert(app.exe);
        Log("%s left out of ChatMix", Utf8(app.exe).c_str());
    }
    g_app.settings.apps.erase(app.exe);
    // Its ChatMix level is recomputed for the Game side; in virtual device mode it moves to the Game device.
    g_app.mixer.RestoreApp(app.exe);
    Save();
    PushSettings();
    ApplyLevels();
    RefreshApps();
    RouteApps();
}

std::vector<ui::AppItem> Host::RunningApps() {
    std::vector<ProcessApp> processes = WindowedApps();
    for (const auto& app : g_app.mixer.ActiveApps()) {
        const bool known = std::any_of(processes.begin(), processes.end(), [&](const ProcessApp& process) {
            return _wcsicmp(process.exe.c_str(), app.exe.c_str()) == 0;
        });
        if (!known) {
            processes.push_back(app);
        }
    }
    std::vector<ui::AppItem> items;
    for (const auto& process : processes) {
        items.push_back({process.exe, process.path, DisplayName(process.path, process.exe),
                         g_app.settings.GroupOf(process.exe), true, g_app.settings.IsIgnored(process.exe)});
    }
    std::sort(items.begin(), items.end(), [](const ui::AppItem& a, const ui::AppItem& b) {
        return _wcsicmp(a.name.c_str(), b.name.c_str()) < 0;
    });
    return items;
}

std::wstring Host::AppName(const std::wstring& path) {
    return DisplayName(path, FileNameOf(path));
}

void Host::OnHotkeyRecording(bool active) {
    g_app.hotkeysSuspended = active;
    RegisterHotkeys();
}

void Host::OnHotkeyChanged(int action, Hotkey hotkey) {
    // One combination drives one action; an older assignment of it is cleared.
    for (auto& other : g_app.settings.hotkeys) {
        if (!hotkey.IsEmpty() && other == hotkey) {
            other = {};
        }
    }
    g_app.settings.hotkeys[action] = hotkey;
    Save();
    RegisterHotkeys();
}

void Host::OnAutostartChanged(bool enabled) {
    ChangeAutostart(enabled);
    PushSettings();
}

void Host::OnLanguageChanged(Language language) {
    g_app.settings.language = language;
    SetLanguage(language);
    Save();
    UpdateStatus();
    PushAddOns();
    g_app.panel->Refresh();
}

void Host::OnWarningDismissed() {
    g_app.ggDismissed = true;
    UpdateStatus();
}

// The product IDs of the headset's playback devices that have the DTS effect.
std::set<uint16_t> DtsProducts() {
    std::set<uint16_t> products;
    for (const auto& endpoint : ListRenderEndpoints()) {
        if (IsModelAudio(*g_app.device.Model(), endpoint.steelSeriesProductId) &&
            AudioEnhancementName(endpoint.id).find(kSurroundEffect) != std::wstring::npos) {
            products.insert(*endpoint.steelSeriesProductId);
        }
    }
    return products;
}

// Switches the DTS effect GG installed in Windows for the headset's playback devices. On, the effect also needs its own
// mode on, which stays off while DTS is off in GG, and gets the settings chosen in the app, so the ones shown apply.
void SwitchWindowsSurround(bool on) {
    std::set<uint16_t> products;
    for (const auto& endpoint : ListRenderEndpoints()) {
        if (!IsModelAudio(*g_app.device.Model(), endpoint.steelSeriesProductId)) {
            continue;
        }
        const std::wstring effect = AudioEnhancementName(endpoint.id);
        const std::string device = Utf8(endpoint.name);
        if (effect.find(kSurroundEffect) == std::wstring::npos) {
            Log("surround: no DTS effect on \"%s\" (%s)", device.c_str(),
                effect.empty() ? "none" : Utf8(effect).c_str());
            continue;
        }
        const HRESULT hr = SetAudioEnhancements(endpoint.id, on);
        Log("surround: \"%s\" on \"%s\" %s, hr 0x%08lx", Utf8(effect).c_str(), device.c_str(), on ? "on" : "off",
            static_cast<unsigned long>(hr));
        products.insert(*endpoint.steelSeriesProductId);
    }
    if (on) {
        SendGgDts(products, GgDts::Mode, 1);
        for (const auto& section : g_app.features->sections) {
            for (const auto& setting : section.settings) {
                const int value = g_app.headset.values[setting.command];
                if (setting.wire == SettingWire::DtsEffect && value >= 0) {
                    SendGgDts(products, static_cast<GgDts>(setting.prefix), static_cast<uint8_t>(value));
                }
            }
        }
    }
    ReadWindowsSurround();
}

void Host::OnHeadsetSetting(uint8_t command, int value) {
    const SettingSpec* spec = g_app.features ? g_app.features->FindSetting(command) : nullptr;
    if (!spec || !g_app.device.IsOpen()) {
        return;
    }
    if (spec->wire == SettingWire::DtsEffect) {
        SendGgDts(DtsProducts(), static_cast<GgDts>(spec->prefix), static_cast<uint8_t>(value));
    } else {
        const bool isLightZone = spec->wire == SettingWire::IlluminationZone;
        SendHeadsetCommand(SettingCommand(*g_app.features, g_app.headset, command, value), isLightZone);
        if (isLightZone) {
            CommitLightZone(static_cast<uint8_t>(command - spec->prefix));
        }
    }
    if (g_app.features->windowsSurround && command == g_app.features->windowsSurround) {
        SwitchWindowsSurround(value == spec->max);
    }
    g_app.headset.values[command] = static_cast<int16_t>(value);
    PushHeadset();
    ScheduleHeadsetSave();
}

void Host::OnLightColor(uint8_t zone, uint32_t rgb) {
    if (!g_app.features || !g_app.device.IsOpen() || zone >= g_app.headset.lightColors.size()) {
        return;
    }
    g_app.headset.lightColors[zone] = rgb;
    const uint8_t command = static_cast<uint8_t>(0xAA + zone);
    if (g_app.features->FindSetting(command) && g_app.headset.values[command] != 0) {
        SendHeadsetCommand(SettingCommand(*g_app.features, g_app.headset, command, 1), true);
        CommitLightZone(zone);
    }
    PushHeadset();
    ScheduleHeadsetSave();
}

void Host::OnEqualizerPreset(int index) {
    if (!g_app.features || !g_app.device.IsOpen()) {
        return;
    }
    const EqualizerSpec& eq = g_app.features->equalizer;
    const int custom = eq.CustomIndex();
    if (index < 0 || index > custom) {
        return;
    }
    if (eq.format == EqFormat::NamedLevels && index == custom && g_app.headset.eqCurveKnown) {
        // The curve selects the custom setting itself.
        SendEqualizerCurve(g_app.headset.eqCurve);
    } else if (eq.presetCommand) {
        if (eq.format == EqFormat::NamedLevels) {
            // A curve still on its way ends with selecting the custom setting, which would undo this choice.
            g_app.pacedEqCommands.clear();
            KillTimer(g_app.window, kTimerSendEqualizer);
        }
        SendHeadsetCommand(EqualizerPresetCommand(eq, index));
        if (eq.format == EqFormat::Q7Bands && index == custom && g_app.headset.eqCurveKnown) {
            SendEqualizerCurve(g_app.headset.eqCurve);
        }
    } else if (index < custom && eq.Parametric()) {
        // GG's own form of the preset, and on the Nova Elite its name.
        SendEqualizerFilters(BuiltinPresetFilters(eq, index), index);
    } else if (index < custom) {
        SendEqualizerCurve(eq.presets[index].curve);
    } else if (eq.Parametric() && g_app.headset.eqFiltersKnown) {
        SendEqualizerFilters(g_app.headset.eqFilters);
    } else if (g_app.headset.eqCurveKnown) {
        SendEqualizerCurve(g_app.headset.eqCurve);
    }
    g_app.headset.eqPreset = index;
    PushHeadset();
    ScheduleHeadsetSave();
}

void Host::OnEqualizerCurve(const EqCurve& curve) {
    if (!g_app.features || !g_app.device.IsOpen()) {
        return;
    }
    const EqualizerSpec& eq = g_app.features->equalizer;
    if (eq.Parametric()) {
        // A curve (reset, a saved curve) is a set of filters on these headsets.
        g_app.headset.eqCurve = curve;
        g_app.headset.eqCurveKnown = true;
        OnEqualizerFilters(CurveFilters(curve, eq.range));
        return;
    }
    const int custom = eq.CustomIndex();
    if (eq.presetCommand && eq.format != EqFormat::NamedLevels && g_app.headset.eqPreset != custom) {
        SendHeadsetCommand(EqualizerPresetCommand(eq, custom));
    }
    if (eq.format == EqFormat::Q7Bands && g_app.headset.eqCurveKnown) {
        int changedBand = -1;
        int diffCount = 0;
        for (int b = 0; b < kEqBands; ++b) {
            if (curve[b] != g_app.headset.eqCurve[b]) {
                changedBand = b;
                ++diffCount;
            }
        }
        if (diffCount == 1) {
            // A whole curve still being sent would set this band back to its older level after it.
            std::erase_if(g_app.pacedEqCommands, [changedBand](const std::vector<uint8_t>& command) {
                return command.size() > 1 && command[1] == changedBand;
            });
            if (g_app.pacedEqCommands.empty()) {
                KillTimer(g_app.window, kTimerSendEqualizer);
            }
            SendHeadsetCommand(Q7BandCommand(eq, changedBand, curve[changedBand]), eq.SentAsFeature());
            g_app.headset.eqCurve = curve;
            g_app.headset.eqCurveKnown = true;
            g_app.headset.eqPreset = custom;
            PushHeadset();
            ScheduleHeadsetSave();
            return;
        }
    }
    SendEqualizerCurve(curve);
    g_app.headset.eqCurve = curve;
    g_app.headset.eqCurveKnown = true;
    g_app.headset.eqPreset = custom;
    PushHeadset();
    ScheduleHeadsetSave();
}

void Host::OnEqualizerFilters(const EqFilters& filters) {
    if (!g_app.features || !g_app.device.IsOpen() || !g_app.features->equalizer.Parametric()) {
        return;
    }
    // Within the headset's limits: filter types it has not, as the closest it plays (see HeadsetFilters).
    const EqFilters fitted = HeadsetFilters(filters, g_app.features->equalizer);
    SendEqualizerFilters(fitted);
    g_app.headset.eqFilters = fitted;
    g_app.headset.eqFiltersKnown = true;
    g_app.headset.eqPreset = g_app.features->equalizer.CustomIndex();
    PushHeadset();
    ScheduleHeadsetSave();
}

void Host::OnExtraEqualizerPreset(ExtraEqualizer which, int index) {
    if (!g_app.features || !g_app.device.IsOpen() || !g_app.features->Extra(which).bandsCommand) {
        return;
    }
    const EqualizerSpec& eq = g_app.features->Extra(which);
    HeadsetState::ExtraEq& state = g_app.headset.extraEq[static_cast<int>(which)];
    const int custom = eq.CustomIndex();
    if (index < 0 || index > custom) {
        return;
    }
    if (index < custom) {
        SendExtraEqualizer(which, eq.presets[index].curve, index);
    } else if (state.curveKnown) {
        SendExtraEqualizer(which, state.curve, -1);
    }
    state.preset = index;
    PushHeadset();
    ScheduleHeadsetSave();
}

void Host::OnExtraEqualizerCurve(ExtraEqualizer which, const EqCurve& curve) {
    if (!g_app.features || !g_app.device.IsOpen() || !g_app.features->Extra(which).bandsCommand) {
        return;
    }
    SendExtraEqualizer(which, curve, -1);
    HeadsetState::ExtraEq& state = g_app.headset.extraEq[static_cast<int>(which)];
    state.curve = curve;
    state.curveKnown = true;
    state.preset = g_app.features->Extra(which).CustomIndex();
    PushHeadset();
    ScheduleHeadsetSave();
}

void Host::OnRoutingEnabled(bool enabled) {
    RoutingSettings& routing = g_app.settings.routing;
    if (enabled == routing.enabled) {
        return;
    }
    if (enabled) {
        // App volumes go back to 100% before the streams take over the balance.
        g_app.mixer.ResetVolumes();
        routing.enabled = true;
        Save();
        StartRouting();
    } else {
        UnrouteApps();
        g_app.router.Stop();
        ReleaseRoutingDevices(true);
        routing.enabled = false;
        Save();
        SyncOutputPlugins();
        UpdateMixerEndpoints();
        SyncAppRouting();
        ApplyLevels();
        RefreshApps();
        UpdateRouting();
        RefreshOutputName();
        UpdateStatus();
        PushSettings();
    }
}

ChannelOutput* ChannelOutputOf(ui::RoutingSlot slot);
std::vector<std::wstring> EndpointIds(const std::vector<AudioEndpoint>& endpoints);
void FollowChannelOutputs();

void Host::OnRoutingDevice(ui::RoutingSlot slot, const std::wstring& id) {
    RoutingSettings& routing = g_app.settings.routing;
    if (slot == ui::RoutingSlot::MicInput || slot == ui::RoutingSlot::MicOutput) {
        return;  // The panel edits the microphone devices as settings.
    }
    const bool source = slot == ui::RoutingSlot::Game || slot == ui::RoutingSlot::Chat ||
                        slot == ui::RoutingSlot::Media || slot == ui::RoutingSlot::Aux;
    if (source && !id.empty() && !IsVirtualDeviceId(id)) {
        // A channel plays from a virtual cable only; a real device here would be looped and switched off.
        Log("routing: refused a device that is not a virtual cable");
        return;
    }
    if (source) {
        // The previous device is handed back before the new one is taken over.
        g_app.router.Stop();
        ReleaseRoutingDevices(true);
    }
    // The headset's own device chosen for Game or Chat stays, also while the headset is away.
    if ((slot == ui::RoutingSlot::Game || slot == ui::RoutingSlot::Chat) && id.empty() && DirectChannelsAllowed()) {
        routing.headsetDevices = true;
    }
    switch (slot) {
    case ui::RoutingSlot::Game: routing.game = id; break;
    case ui::RoutingSlot::Chat: routing.chat = id; break;
    case ui::RoutingSlot::Media: routing.media = id; break;
    case ui::RoutingSlot::Output: routing.output = id; break;
    case ui::RoutingSlot::Aux: routing.aux = id; break;
    case ui::RoutingSlot::GameOutput:
    case ui::RoutingSlot::ChatOutput:
    case ui::RoutingSlot::MediaOutput:
    case ui::RoutingSlot::AuxOutput:
        // An empty ID follows the output again; a device goes first in the channel's order.
        if (ChannelOutput& output = *ChannelOutputOf(slot); id.empty()) {
            output = {};
        } else {
            std::erase(output.order, id);
            output.order.insert(output.order.begin(), id);
            std::erase(output.excluded, id);
        }
        break;
    case ui::RoutingSlot::MicInput:
    case ui::RoutingSlot::MicOutput: break;
    }
    Save();
    if (routing.enabled) {
        StartRouting();
    } else {
        UpdateMixerEndpoints();
        SyncAppRouting();
        ApplyLevels();
        RefreshApps();
        UpdateRouting();
    }
    PushSettings();
}

// Moves a device among the ones a channel may play on, as the Plays on page lists them. The routing starts again only
// when the channel moves to another device.
void Host::OnRoutingMove(ui::RoutingSlot slot, size_t from, size_t to) {
    ChannelOutput* output = ChannelOutputOf(slot);
    if (!output || !output->Own()) {
        return;
    }
    MoveInOrder(output->order, EndpointIds(ChannelCandidates(*output, PreferredOutputs())), from, to);
    Save();
    FollowChannelOutputs();
    PushSettings();
}

void Host::OnRoutingExclude(ui::RoutingSlot slot, const std::wstring& id, bool excluded) {
    ChannelOutput* output = ChannelOutputOf(slot);
    if (!output || !output->Own()) {
        return;
    }
    std::erase(output->excluded, id);
    if (excluded) {
        output->excluded.push_back(id);
    }
    Save();
    FollowChannelOutputs();
    PushSettings();
}

void Host::OnRoutingManage(bool enabled) {
    RoutingSettings& routing = g_app.settings.routing;
    routing.manageDevices = enabled;
    Save();
    if (!enabled) {
        // The devices stay as they are; only the previous defaults come back.
        ReleaseRoutingDevices(false);
    } else if (routing.enabled) {
        AcquireRoutingDevices();
    }
    UpdateRouting();
}

void Host::OnIdleAnimation(IdleAnimationKind animation) {
    g_app.settings.idleScreen.animation = animation;
    Save();
    StartIdleScreen(false);
    PushIdleScreen();
}

void Host::OnIdleTest() {
    TestScreensaver();
}

void Host::OnAddOnPreview(const std::wstring& path, const std::wstring& event) {
    const auto addOn = std::find_if(g_app.settings.addOns.begin(), g_app.settings.addOns.end(),
                                    [&](const AddOnSettings& item) { return _wcsicmp(item.path.c_str(), path.c_str()) == 0; });
    if (addOn == g_app.settings.addOns.end() || !g_app.display.IsOpen()) {
        return;
    }
    const std::wstring self = g_app.addOnScreens.SelfName();
    std::map<std::wstring, std::wstring> fields{
        {L"title", T(Text::PreviewTitle)},
        {L"message", T(Text::PreviewMessage)},
        {L"user", self.empty() ? std::wstring(T(Text::PreviewUser)) : self},
        {L"channel", T(Text::PreviewChannel)},
    };
    g_app.addOnScreens.Preview(ScreenFor(*addOn, event), std::move(fields), GetTickCount64());
    UpdateAddOnScreen();
}

void Host::OnIdleBluetoothIcon(IconCorner corner) {
    g_app.settings.idleScreen.bluetoothIcon = corner;
    Save();
    UpdateIdleBadge();
    PushIdleScreen();
}

void Host::OnIdleDelay(int seconds) {
    g_app.settings.idleScreen.delaySeconds = seconds;
    Save();
    PushIdleScreen();
}

void Host::OnIdleImage(const std::wstring& path) {
    g_app.settings.idleScreen.image = path;
    g_app.settings.idleScreen.animation = IdleAnimationKind::Image;
    Save();
    StartIdleScreen(false);
    PushIdleScreen();
}

std::vector<AudioEndpoint> Host::RecordingDevices() {
    std::vector<AudioEndpoint> endpoints = ListCaptureEndpoints();
    // The cable's own recording side would feed the chain back into itself.
    const std::vector<AudioEndpoint> renders = ListRenderEndpoints();
    const std::wstring output = MicOutputId(renders);
    for (const auto& render : renders) {
        if (render.id == output) {
            const std::wstring loop = PairedCaptureEndpoint(render, endpoints);
            std::erase_if(endpoints, [&](const AudioEndpoint& endpoint) { return endpoint.id == loop; });
        }
    }
    std::erase_if(endpoints, IsSonarEndpoint);
    return endpoints;
}

void Host::OnPluginAdd(EqChannel channel, const std::wstring& path) {
    const ChainPlugin plugin{path, NewPluginId(), true};
    PluginsOf(g_app.settings, channel).push_back(plugin);
    LoadedPlugins& loaded = LoadedOf(channel);
    if (loaded.loaded) {
        loaded.plugins.push_back(LoadPlugin(channel, plugin));
        PushPlugins(channel);
    } else if (channel != EqChannel::Mic) {
        SyncOutputPlugins();
    }
    Save();
    PushSettings();
    PushPluginViews(channel);
}

void Host::OnPluginRemove(EqChannel channel, size_t index) {
    std::vector<ChainPlugin>& plugins = PluginsOf(g_app.settings, channel);
    if (index >= plugins.size()) {
        return;
    }
    DeleteFileW(PluginStatePath(plugins[index]).c_str());
    plugins.erase(plugins.begin() + index);
    LoadedPlugins& loaded = LoadedOf(channel);
    if (index < loaded.plugins.size()) {
        std::unique_ptr<AudioPlugin> removed = std::move(loaded.plugins[index]);
        loaded.plugins.erase(loaded.plugins.begin() + index);
        // The audio thread lets go of it before it is destroyed on its own thread.
        PushPlugins(channel);
        g_app.pluginThread.Run([&] { removed.reset(); });
    }
    Save();
    PushSettings();
    PushPluginViews(channel);
}

void Host::OnPluginMove(EqChannel channel, size_t from, size_t to) {
    std::vector<ChainPlugin>& plugins = PluginsOf(g_app.settings, channel);
    if (from >= plugins.size() || to >= plugins.size() || from == to) {
        return;
    }
    MoveItem(plugins, from, to);
    LoadedPlugins& loaded = LoadedOf(channel);
    if (from < loaded.plugins.size() && to < loaded.plugins.size()) {
        MoveItem(loaded.plugins, from, to);
        PushPlugins(channel);
    }
    Save();
    PushSettings();
    PushPluginViews(channel);
}

void Host::OnPluginEditor(EqChannel channel, size_t index) {
    const LoadedPlugins& loaded = LoadedOf(channel);
    if (index < loaded.plugins.size() && loaded.plugins[index]) {
        AudioPlugin* plugin = loaded.plugins[index].get();
        g_app.pluginThread.Run([plugin] { plugin->OpenEditor(); });
    }
}

void Host::OnPluginDeepFilter(EqChannel channel, size_t index, const DeepFilterSettings& settings) {
    const LoadedPlugins& loaded = LoadedOf(channel);
    const std::vector<ChainPlugin>& plugins = PluginsOf(g_app.settings, channel);
    if (index >= loaded.plugins.size() || !loaded.plugins[index] || index >= plugins.size()) {
        return;
    }
    AudioPlugin* plugin = loaded.plugins[index].get();
    const std::wstring path = PluginStatePath(plugins[index]);
    // Kept at once, like the settings: the plugin has no window whose closing would save it.
    g_app.pluginThread.Run([plugin, &settings, &path] {
        plugin->SetDeepFilter(settings);
        WriteFileBytes(path, plugin->SaveState());
    });
    PushPluginViews(channel);
}

void Host::OnPluginNvidiaAfx(EqChannel channel, size_t index, const NvidiaAfxSettings& settings) {
    const LoadedPlugins& loaded = LoadedOf(channel);
    const std::vector<ChainPlugin>& plugins = PluginsOf(g_app.settings, channel);
    if (index >= loaded.plugins.size() || !loaded.plugins[index] || index >= plugins.size()) {
        return;
    }
    AudioPlugin* plugin = loaded.plugins[index].get();
    const std::wstring path = PluginStatePath(plugins[index]);
    // Kept at once, as for DeepFilterNet; a new effect loads on the plugin's own thread.
    g_app.pluginThread.Run([plugin, &settings, &path] {
        plugin->SetNvidiaAfx(settings);
        WriteFileBytes(path, plugin->SaveState());
    });
    PushPluginViews(channel);
}

std::vector<AudioEndpoint> Host::PlaybackDevices() {
    std::vector<AudioEndpoint> endpoints = ListRenderEndpoints();
    std::erase_if(endpoints, IsSonarEndpoint);
    return endpoints;
}

void Host::OnSettingsEdit(const std::function<void(Settings&)>& edit) {
    const Settings before = g_app.settings;
    edit(g_app.settings);
    ScheduleSave();
    const Settings& after = g_app.settings;
    if (!(before.appearance == after.appearance)) {
        ApplyAppearance();
    }
    if (before.balanceInApp != after.balanceInApp) {
        // Given back to the dial, the app's balance returns to the middle; taken into the app, it starts from there.
        if (!after.balanceInApp && HeadsetMixesNow() && !HasBalanceDial()) {
            g_app.levels = Levels{};
            g_app.panel->SetLevels(g_app.levels);
        }
        PushBalanceOnHeadset();
        ApplyLevels();
        UpdateStatus();
        UpdateTray(NIM_MODIFY);
    }
    if (before.mediaGroup != after.mediaGroup || before.auxGroup != after.auxGroup) {
        // With a Media or Aux device the bridge for it starts or stops with the group.
        if (after.routing.enabled && ((before.mediaGroup != after.mediaGroup && !after.routing.media.empty()) ||
                                      (before.auxGroup != after.auxGroup && !after.routing.aux.empty()))) {
            StartRouting();
        }
        ApplyLevels();
        RefreshApps();
    } else if (before.gameVolume != after.gameVolume || before.chatVolume != after.chatVolume ||
               before.mediaVolume != after.mediaVolume || before.auxVolume != after.auxVolume) {
        ApplyLevels();
    }
    if (before.routing.autoRoute != after.routing.autoRoute) {
        SyncAppRouting();
    }
    if (!(before.gameEq == after.gameEq) || !(before.chatEq == after.chatEq) || !(before.mediaEq == after.mediaEq) ||
        !(before.auxEq == after.auxEq) || before.equalizer != after.equalizer) {
        PushEqualizers();
    }
    if (before.equalizer != after.equalizer) {
        SyncOutputPlugins();
    }
    // The order as shown becomes the order kept once switching is on, so it holds while devices come and go.
    auto keepOrder = [](DevicePriority& priority, const std::vector<AudioEndpoint>& shown) {
        for (const auto& endpoint : shown) {
            if (std::find(priority.order.begin(), priority.order.end(), endpoint.id) == priority.order.end()) {
                priority.order.push_back(endpoint.id);
            }
        }
    };
    if (before.outputs.switchOnLoss != after.outputs.switchOnLoss ||
        before.outputs.returnToPreferred != after.outputs.returnToPreferred) {
        keepOrder(g_app.settings.outputs, PreferredOutputs());
    }
    if (before.microphones.switchOnLoss != after.microphones.switchOnLoss ||
        before.microphones.returnToPreferred != after.microphones.returnToPreferred) {
        keepOrder(g_app.settings.microphones, PreferredMics());
    }
    if (!(before.addOns == after.addOns)) {
        UpdateAddOns();
    }
    if (before.popups != after.popups || before.popupCorner != after.popupCorner) {
        ApplyPopupSettings();
    }
    if (!(before.visualizer == after.visualizer)) {
        UpdateDisplayUse();
        CheckIdleScreen();
    }
    if (!before.idleScreen.whileSound && after.idleScreen.whileSound &&
        g_app.displayShows != App::DisplayShows::Screensaver && g_app.displayShows != App::DisplayShows::AddOn) {
        // The last use may lie further back than the delay, hidden until now by the sound that played since.
        g_app.whileSoundTick = GetTickCount64();
    }
    if (before.wheelModifiers != after.wheelModifiers) {
        UpdateMouseHook();
    }
    if (before.log != after.log) {
        ApplyLogSetting();
    }
    if (before.mic.enabled != after.mic.enabled || before.mic.input != after.mic.input ||
        before.mic.output != after.mic.output || before.mic.keepLevels != after.mic.keepLevels ||
        before.mic.monitor != after.mic.monitor) {
        StartMic();
        // The microphone in use may be another one now.
        g_app.lastMic = CurrentMic();
        PushMics();
    } else if (before.mic.noise != after.mic.noise || before.mic.compressor != after.mic.compressor ||
               before.mic.order != after.mic.order ||
               !(before.micEq == after.micEq) || before.equalizer != after.equalizer) {
        g_app.mic.SetSettings(MicDsp());
    }
    if (before.mic.appSound != after.mic.appSound || before.mic.appExe != after.mic.appExe ||
        before.mic.appPath != after.mic.appPath || before.mic.appLevel != after.mic.appLevel ||
        before.mic.appDuck != after.mic.appDuck) {
        PushMicApp();
        PushMic();
    }
    for (const EqChannel channel : kPluginChains) {
        if (PluginsOf(before, channel) != PluginsOf(after, channel)) {
            if (LoadedOf(channel).loaded) {
                SwitchPlugins(channel, PluginsOf(before, channel));
            }
            PushPluginViews(channel);
        }
    }
    if (!(before.ducking == after.ducking)) {
        UpdateDucking();
    }
    if (before.warnGg != after.warnGg) {
        UpdateStatus();
    }
    if (before.allowSleep != after.allowSleep) {
        // Turned off, it starts what it paused at once.
        CheckAudioUse();
        UpdateAudioUseWatch();
    }
    if (!before.checkUpdates && after.checkUpdates) {
        MaybeCheckForUpdate();
    }
    if (before.profiles != after.profiles) {
        CheckProfiles(RunningProcesses(), true);
    }
    PushSettings();
}

void ToggleChatMute() {
    g_app.chatMuted = !g_app.chatMuted;
    ApplyLevels();
    g_app.panel->SetChatMuted(g_app.chatMuted);
    UpdateTray(NIM_MODIFY);
    if (g_app.settings.showPopup) {
        g_app.osd->ShowMessage(g_app.chatMuted ? kGlyphMute : kGlyphChat,
                               T(g_app.chatMuted ? Text::ChatMuted : Text::ChatUnmuted),
                               std::wstring(T(Text::Chat)) + L" " + std::to_wstring(g_app.levels.chat) + L"%");
    }
}

void ToggleGameMute() {
    g_app.gameMuted = !g_app.gameMuted;
    ApplyLevels();
    g_app.panel->SetGameMuted(g_app.gameMuted);
    UpdateTray(NIM_MODIFY);
    if (g_app.settings.showPopup) {
        g_app.osd->ShowMessage(g_app.gameMuted ? kGlyphMute : kGlyphGame,
                               T(g_app.gameMuted ? Text::GameMuted : Text::GameUnmuted),
                               std::wstring(T(Text::Game)) + L" " + std::to_wstring(g_app.levels.game) + L"%");
    }
}

void ToggleMediaMute() {
    if (!g_app.settings.MediaAvailable()) {
        return;
    }
    g_app.mediaMuted = !g_app.mediaMuted;
    ApplyLevels();
    if (g_app.settings.showPopup) {
        g_app.osd->ShowMessage(g_app.mediaMuted ? kGlyphMute : kGlyphMedia,
                               T(g_app.mediaMuted ? Text::MediaMuted : Text::MediaUnmuted), T(Text::Media));
    }
}

void ToggleAuxMute() {
    if (!g_app.settings.AuxAvailable()) {
        return;
    }
    g_app.auxMuted = !g_app.auxMuted;
    ApplyLevels();
    if (g_app.settings.showPopup) {
        g_app.osd->ShowMessage(g_app.auxMuted ? kGlyphMute : kGlyphAux,
                               T(g_app.auxMuted ? Text::AuxMuted : Text::AuxUnmuted), T(Text::Aux));
    }
}

// The next multiple of kVolumeHotkeyStep above (direction 1) or below (-1) volume, within 0-100.
int NextVolumeStep(int volume, int direction) {
    const int steps = direction > 0 ? volume / kVolumeHotkeyStep + 1
                                    : (volume + kVolumeHotkeyStep - 1) / kVolumeHotkeyStep - 1;
    return std::clamp(steps * kVolumeHotkeyStep, 0, 100);
}

// A group volume hotkey: the group's volume moves a step, as its slider on the mixer sets it, and the popup shows
// it. Media and Aux only while their group is in use.
void StepGroupVolume(AppGroup group, int direction) {
    Settings& settings = g_app.settings;
    if ((group == AppGroup::Media && !settings.MediaAvailable()) ||
        (group == AppGroup::Aux && !settings.AuxAvailable())) {
        return;
    }
    int& volume = group == AppGroup::Aux     ? settings.auxVolume
                  : group == AppGroup::Media ? settings.mediaVolume
                  : group == AppGroup::Chat  ? settings.chatVolume
                                             : settings.gameVolume;
    const int next = NextVolumeStep(volume, direction);
    if (next != volume) {
        volume = next;
        ApplyLevels();
        ScheduleSave();
        g_app.panel->SetSettings(settings);
    }
    if (settings.showPopup) {
        g_app.osd->ShowVolume(volume, group == AppGroup::Aux     ? ui::OsdVolume::Aux
                                      : group == AppGroup::Media ? ui::OsdVolume::Media
                                      : group == AppGroup::Chat  ? ui::OsdVolume::Chat
                                                                 : ui::OsdVolume::Game);
    }
}

// A microphone volume hotkey: the microphone in use (the one the processing records, or the Windows default
// microphone) moves a step from its level, which becomes the level Keep levels holds it at. Virtual cables are
// left alone.
void StepMicVolume(int direction) {
    const std::wstring id = CurrentMic();
    const std::vector<AudioEndpoint> captures = ListCaptureEndpoints();
    const auto found = std::find_if(captures.begin(), captures.end(),
                                    [&](const AudioEndpoint& endpoint) { return endpoint.id == id; });
    const std::optional<int> volume = EndpointVolume(id);
    if (found == captures.end() || IsVirtualEndpoint(*found) || !volume) {
        return;
    }
    const int next = NextVolumeStep(*volume, direction);
    if (!g_app.micLevels.SetLevel(id, next / 100.0f)) {
        SetEndpointVolume(id, next);
    }
    if (g_app.settings.mic.level != next) {
        g_app.settings.mic.level = next;
        ScheduleSave();
        g_app.panel->SetSettings(g_app.settings);
    }
    if (g_app.settings.showPopup) {
        g_app.osd->ShowVolume(next, ui::OsdVolume::Microphone);
    }
}

DevicePriority& PriorityOf(ui::DeviceList list) {
    return list == ui::DeviceList::Microphones ? g_app.settings.microphones : g_app.settings.outputs;
}

bool IsExcluded(const DevicePriority& priority, const std::wstring& id) {
    return std::find(priority.excluded.begin(), priority.excluded.end(), id) != priority.excluded.end();
}

bool IsExcludedOutput(const std::wstring& id) {
    return IsExcluded(g_app.settings.outputs, id);
}

// Most preferred first: devices the order does not list follow in the order Windows reports them, and excluded
// devices come last.
void SortByPriority(std::vector<AudioEndpoint>& endpoints, const DevicePriority& priority) {
    auto rank = [&](const AudioEndpoint& endpoint) {
        return std::find(priority.order.begin(), priority.order.end(), endpoint.id) - priority.order.begin();
    };
    std::stable_sort(endpoints.begin(), endpoints.end(),
                     [&](const AudioEndpoint& a, const AudioEndpoint& b) { return rank(a) < rank(b); });
    std::stable_partition(endpoints.begin(), endpoints.end(),
                          [&](const AudioEndpoint& endpoint) { return !IsExcluded(priority, endpoint.id); });
}

// The playback devices a person listens to among endpoints (no virtual cables, no Game or Chat device), most preferred
// first.
std::vector<AudioEndpoint> PreferredAmong(std::vector<AudioEndpoint> endpoints) {
    std::erase_if(endpoints, [](const AudioEndpoint& endpoint) {
        return IsVirtualEndpoint(endpoint) || IsRoutingDevice(endpoint.id);
    });
    SortByPriority(endpoints, g_app.settings.outputs);
    return endpoints;
}

// The active ones.
std::vector<AudioEndpoint> PreferredOutputs() {
    return PreferredAmong(ListRenderEndpoints());
}

// Active microphones a person speaks into (no virtual cables), most preferred first.
std::vector<AudioEndpoint> PreferredMics() {
    std::vector<AudioEndpoint> endpoints = ListCaptureEndpoints();
    std::erase_if(endpoints, IsVirtualEndpoint);
    SortByPriority(endpoints, g_app.settings.microphones);
    return endpoints;
}

// A wireless SteelSeries headset that is switched off counts as disconnected: its base station or dongle
// stays in Windows as a playback device.
bool HeadsetSwitchedOff(const AudioEndpoint& endpoint) {
    return g_app.device.IsOpen() && g_app.headset.headsetOff &&
           IsModelAudio(*g_app.device.Model(), endpoint.steelSeriesProductId);
}

// The connected devices the order may switch to: PreferredOutputs() without the excluded ones.
std::vector<AudioEndpoint> AllowedOutputs() {
    std::vector<AudioEndpoint> endpoints = PreferredOutputs();
    std::erase_if(endpoints, [](const AudioEndpoint& endpoint) { return IsExcludedOutput(endpoint.id); });
    return endpoints;
}

std::vector<std::wstring> EndpointIds(const std::vector<AudioEndpoint>& endpoints) {
    std::vector<std::wstring> ids;
    for (const auto& endpoint : endpoints) {
        ids.push_back(endpoint.id);
    }
    return ids;
}

// The connected devices a channel may play on, most preferred first; preferred is PreferredOutputs().
std::vector<AudioEndpoint> ChannelCandidates(const ChannelOutput& output, const std::vector<AudioEndpoint>& preferred) {
    std::vector<AudioEndpoint> endpoints;
    for (const std::wstring& id : ChannelDevices(EndpointIds(preferred), output.order, output.excluded)) {
        endpoints.push_back(*std::find_if(preferred.begin(), preferred.end(),
                                          [&id](const AudioEndpoint& endpoint) { return endpoint.id == id; }));
    }
    return endpoints;
}

// The device a channel with an order of its own plays on now; empty while it follows the output, or while none of its
// devices is connected and on.
std::wstring ChannelDeviceId(const ChannelOutput& output, const std::vector<AudioEndpoint>& preferred) {
    if (!output.Own()) {
        return {};
    }
    for (const auto& endpoint : ChannelCandidates(output, preferred)) {
        if (!HeadsetSwitchedOff(endpoint)) {
            return endpoint.id;
        }
    }
    return {};
}

ChannelOutput* ChannelOutputOf(ui::RoutingSlot slot) {
    RoutingSettings& routing = g_app.settings.routing;
    switch (slot) {
    case ui::RoutingSlot::GameOutput: return &routing.gameOutput;
    case ui::RoutingSlot::ChatOutput: return &routing.chatOutput;
    case ui::RoutingSlot::MediaOutput: return &routing.mediaOutput;
    case ui::RoutingSlot::AuxOutput: return &routing.auxOutput;
    default: return nullptr;
    }
}

// A channel with an order of its own moves when the device it plays on comes or goes, or its headset switches off or
// on, also while the output stays.
void FollowChannelOutputs() {
    const RoutingSettings& routing = g_app.settings.routing;
    if (!AnyOwnChannelOutput()) {
        return;
    }
    if (routing.enabled) {
        const RoutingPlan plan = CurrentRoutingPlan();
        const RoutingPlan& running = g_app.router.Plan();
        if (g_app.router.IsRunning() &&
            (plan.gameOutput != running.gameOutput || plan.chatOutput != running.chatOutput ||
             (!running.media.empty() && plan.mediaOutput != running.mediaOutput) ||
             (!running.aux.empty() && plan.auxOutput != running.auxOutput))) {
            Log("routing: a channel moves to another device");
            StartRouting();
            return;
        }
    } else {
        UpdateMixerEndpoints();
        SyncAppRouting();
        ApplyLevels();
    }
    UpdateRouting();
}

// The routing output in virtual device mode, otherwise the Windows default device.
std::wstring CurrentOutput() {
    return g_app.settings.routing.enabled ? RoutingOutputId(ListRenderEndpoints()) : DefaultRenderEndpoint(eConsole);
}

void PushOutputs() {
    const std::wstring current = CurrentOutput();
    std::vector<ui::DeviceView> views;
    for (const auto& endpoint : PreferredOutputs()) {
        views.push_back({endpoint.id, endpoint.name, endpoint.id == current, IsExcludedOutput(endpoint.id)});
    }
    g_app.panel->SetDevices(ui::DeviceList::Outputs, std::move(views));
}

// The microphone in use: the microphone chain's input while it runs, otherwise the Windows default microphone.
std::wstring CurrentMic() {
    const MicSettings& mic = g_app.settings.mic;
    if (mic.enabled) {
        return mic.input.empty() ? DefaultCaptureEndpoint(eCommunications) : mic.input;
    }
    return DefaultCaptureEndpoint(eConsole);
}

void PushMics() {
    const std::wstring current = CurrentMic();
    std::vector<ui::DeviceView> views;
    for (const auto& endpoint : PreferredMics()) {
        views.push_back(
            {endpoint.id, endpoint.name, endpoint.id == current, IsExcluded(g_app.settings.microphones, endpoint.id)});
    }
    g_app.panel->SetDevices(ui::DeviceList::Microphones, std::move(views));
}

void SwitchOutput(const AudioEndpoint& target, bool popup) {
    RoutingSettings& routing = g_app.settings.routing;
    if (routing.enabled) {
        routing.output = target.id;
        Save();
        StartRouting();
        PushSettings();
    } else {
        for (const ERole role : {eConsole, eMultimedia, eCommunications}) {
            SetDefaultRenderEndpoint(target.id, role);
        }
    }
    g_app.lastOutput = target.id;
    Log("output device: %s", Utf8(target.name).c_str());
    // Listening to the microphone follows the output.
    if (g_app.settings.mic.enabled && g_app.settings.mic.monitor) {
        StartMic();
    }
    if (popup && g_app.settings.showPopup) {
        g_app.osd->ShowMessage(kGlyphSpeakers, target.name, T(Text::OutputDevice));
    }
    PushOutputs();
}

// The microphone becomes the Windows default for each role a real microphone holds, and the microphone chain's input
// when one is chosen there. A role held by a virtual cable stays: apps record the processed microphone from it.
void SwitchMic(const AudioEndpoint& target, bool popup) {
    const std::vector<AudioEndpoint> captures = ListCaptureEndpoints();
    auto isVirtual = [&captures](const std::wstring& id) {
        return std::any_of(captures.begin(), captures.end(),
                           [&id](const AudioEndpoint& endpoint) { return endpoint.id == id && IsVirtualEndpoint(endpoint); });
    };
    for (const ERole role : {eConsole, eMultimedia, eCommunications}) {
        if (!isVirtual(DefaultCaptureEndpoint(role))) {
            SetDefaultCaptureEndpoint(target.id, role);
        }
    }
    MicSettings& mic = g_app.settings.mic;
    if (mic.enabled && !mic.input.empty() && mic.input != target.id) {
        mic.input = target.id;
        Save();
        PushSettings();
        StartMic();
    }
    g_app.lastMic = target.id;
    Log("microphone: %s", Utf8(target.name).c_str());
    if (popup && g_app.settings.showPopup) {
        g_app.osd->ShowMessage(kGlyphMicrophone, target.name, T(Text::MicInput));
    }
    PushMics();
}

// The next device in the order of preference after the current one; excluded devices are skipped.
void NextOutputDevice() {
    std::vector<AudioEndpoint> outputs = AllowedOutputs();
    std::erase_if(outputs, HeadsetSwitchedOff);
    const std::wstring current = CurrentOutput();
    const auto found = std::find_if(outputs.begin(), outputs.end(),
                                    [&](const AudioEndpoint& endpoint) { return endpoint.id == current; });
    const size_t next = found == outputs.end() ? 0 : (found - outputs.begin() + 1) % outputs.size();
    if (outputs.empty() || outputs[next].id == current) {
        if (g_app.settings.showPopup) {
            g_app.osd->ShowMessage(kGlyphSpeakers, T(Text::NoOtherOutput), DeviceName());
        }
        return;
    }
    SwitchOutput(outputs[next], true);
}

// Adds the chosen app's sound to the microphone or leaves it out; the popup says why when it cannot be added.
void ToggleMicApp() {
    MicSettings& mic = g_app.settings.mic;
    const bool popup = g_app.settings.showPopup;
    if (!mic.enabled || mic.appExe.empty()) {
        if (popup) {
            g_app.osd->ShowMessage(kGlyphMicrophone, T(mic.enabled ? Text::NotSelected : Text::MicProcessingOff),
                                   T(Text::MicAppToggle));
        }
        return;
    }
    mic.appSound = !mic.appSound;
    Log("app sound in the microphone %s by the hotkey", mic.appSound ? "on" : "off");
    Save();
    PushSettings();
    PushMicApp();
    PushMic();
    if (popup) {
        g_app.osd->ShowMessage(
            kGlyphMicrophone,
            std::wstring(T(mic.appSound ? Text::OptOn : Text::OptOff)) + L" · " + DisplayName(mic.appPath, mic.appExe),
            T(Text::MicAppToggle));
    }
}

// Feeds the microphone chain from the next connected microphone in the order of preference. Virtual cables and
// microphones in Never switch to are left out.
void NextMicrophone() {
    const bool popup = g_app.settings.showPopup;
    if (!g_app.settings.mic.enabled) {
        if (popup) {
            g_app.osd->ShowMessage(kGlyphMicrophone, T(Text::MicProcessingOff), T(Text::MicInput));
        }
        return;
    }
    std::vector<AudioEndpoint> microphones = PreferredMics();
    std::erase_if(microphones, [](const AudioEndpoint& endpoint) {
        return IsExcluded(g_app.settings.microphones, endpoint.id) || HeadsetSwitchedOff(endpoint);
    });
    const auto found = std::find_if(microphones.begin(), microphones.end(),
                                    [](const AudioEndpoint& endpoint) { return endpoint.id == g_app.micInputId; });
    const size_t next = found == microphones.end() ? 0 : (found - microphones.begin() + 1) % microphones.size();
    if (microphones.empty() || microphones[next].id == g_app.micInputId) {
        if (popup) {
            g_app.osd->ShowMessage(kGlyphMicrophone, T(Text::NoOtherMicrophone), T(Text::MicInput));
        }
        return;
    }
    const AudioEndpoint& target = microphones[next];
    Log("microphone: %s", Utf8(target.name).c_str());
    g_app.settings.mic.input = target.id;
    g_app.lastMic = target.id;
    Save();
    PushSettings();
    StartMic();
    PushMics();
    if (popup) {
        g_app.osd->ShowMessage(kGlyphMicrophone, target.name, T(Text::MicInput));
    }
}

// The devices among connected that connected within kArrivalSwitchMs; arrivals keeps when each was first seen.
// Nothing arrives at the first check (known is empty), when every device is new.
std::set<std::wstring> RecentArrivals(std::map<std::wstring, ULONGLONG>& arrivals, const std::set<std::wstring>& known,
                                      const std::vector<std::wstring>& connected) {
    const ULONGLONG now = GetTickCount64();
    std::erase_if(arrivals, [&](const auto& arrival) {
        return now - arrival.second > kArrivalSwitchMs ||
               std::find(connected.begin(), connected.end(), arrival.first) == connected.end();
    });
    if (!known.empty()) {
        for (const std::wstring& id : connected) {
            if (!known.count(id)) {
                arrivals.emplace(id, now);
            }
        }
    }
    std::set<std::wstring> recent;
    for (const auto& arrival : arrivals) {
        recent.insert(arrival.first);
    }
    return recent;
}

// After devices came or went: the most preferred device left when the output disconnected, and the
// most preferred device again when it reconnects. A device the user picks by hand stays otherwise, but not one
// that Windows made the default as it connected while a device placed above it plays (issue #20).
void FollowOutputPriority() {
    const DevicePriority& settings = g_app.settings.outputs;
    std::vector<AudioEndpoint> outputs = PreferredOutputs();
    std::erase_if(outputs, HeadsetSwitchedOff);
    std::vector<std::wstring> connected;
    for (const auto& endpoint : outputs) {
        connected.push_back(endpoint.id);
    }
    const std::wstring current = CurrentOutput();
    const std::set<std::wstring> arrived = RecentArrivals(g_app.outputArrivals, g_app.knownOutputs, connected);
    const std::optional<std::wstring> target = ChooseDevice(connected, g_app.knownOutputs, g_app.lastOutput,
                                                            settings.order, settings.switchOnLoss,
                                                            settings.returnToPreferred);
    g_app.knownOutputs = std::set<std::wstring>(connected.begin(), connected.end());
    // Excluded devices sort last, so the target is excluded only when no other device is connected.
    if (target && *target != current && !IsExcludedOutput(*target)) {
        SwitchOutput(outputs.front(), true);
        return;
    }
    if (const auto back = ArrivalSwitchBack(connected, arrived, g_app.lastOutput, current, settings.order);
        back && !IsExcludedOutput(*back)) {
        for (const auto& endpoint : outputs) {
            if (endpoint.id == *back) {
                Log("the default output moved to a device that just connected");
                SwitchOutput(endpoint, false);
                return;
            }
        }
    }
    g_app.lastOutput = current;
    PushOutputs();
    FollowChannelOutputs();
}

// The same for the microphones. A headset that is switched off takes its microphone along. A virtual cable in use
// as the microphone is a setup of the user's own, which is never switched away from.
void FollowMicPriority() {
    const DevicePriority& settings = g_app.settings.microphones;
    std::vector<AudioEndpoint> mics = PreferredMics();
    std::erase_if(mics, HeadsetSwitchedOff);
    std::vector<std::wstring> connected;
    for (const auto& endpoint : mics) {
        connected.push_back(endpoint.id);
    }
    const std::wstring current = CurrentMic();
    const std::vector<AudioEndpoint> captures = ListCaptureEndpoints();
    const bool cable = std::any_of(captures.begin(), captures.end(), [&current](const AudioEndpoint& endpoint) {
        return endpoint.id == current && IsVirtualEndpoint(endpoint);
    });
    const std::set<std::wstring> arrived = RecentArrivals(g_app.micArrivals, g_app.knownMics, connected);
    const std::optional<std::wstring> target = ChooseDevice(connected, g_app.knownMics, g_app.lastMic, settings.order,
                                                            settings.switchOnLoss, settings.returnToPreferred);
    g_app.knownMics = std::set<std::wstring>(connected.begin(), connected.end());
    if (!cable && target && *target != current && !IsExcluded(settings, *target)) {
        SwitchMic(mics.front(), true);
        return;
    }
    if (const auto back = ArrivalSwitchBack(connected, arrived, g_app.lastMic, current, settings.order);
        !cable && back && !IsExcluded(settings, *back)) {
        for (const auto& endpoint : mics) {
            if (endpoint.id == *back) {
                Log("the default microphone moved to a device that just connected");
                SwitchMic(endpoint, false);
                return;
            }
        }
    }
    g_app.lastMic = current;
    PushMics();
}

void Host::OnDeviceChoose(ui::DeviceList list, const std::wstring& id) {
    const bool microphones = list == ui::DeviceList::Microphones;
    for (const auto& endpoint : microphones ? PreferredMics() : PreferredOutputs()) {
        if (endpoint.id == id) {
            if (microphones) {
                SwitchMic(endpoint, false);
            } else {
                SwitchOutput(endpoint, false);
            }
        }
    }
}

// Moves a device among the connected, not excluded ones; the full order keeps the others where they were.
void Host::OnDeviceMove(ui::DeviceList list, size_t from, size_t to) {
    DevicePriority& priority = PriorityOf(list);
    std::vector<AudioEndpoint> devices = list == ui::DeviceList::Microphones ? PreferredMics() : PreferredOutputs();
    std::erase_if(devices, [&priority](const AudioEndpoint& endpoint) { return IsExcluded(priority, endpoint.id); });
    if (from >= devices.size() || to >= devices.size() || from == to) {
        return;
    }
    MoveInOrder(priority.order, EndpointIds(devices), from, to);
    Save();
    PushSettings();
    PushOutputs();
    PushMics();
    // Channels follow this order after their own.
    FollowChannelOutputs();
}

void Host::OnDeviceExclude(ui::DeviceList list, const std::wstring& id, bool excluded) {
    std::vector<std::wstring>& ids = PriorityOf(list).excluded;
    std::erase(ids, id);
    if (excluded) {
        ids.push_back(id);
    }
    Save();
    PushSettings();
    PushOutputs();
    PushMics();
    FollowChannelOutputs();
}

// Warns once when the battery falls to the threshold, in the popup; charging or 5% above re-arms it.
void CheckBattery() {
    const BatteryAlertSettings& alert = g_app.settings.battery;
    const BatteryReading state = CurrentBattery();
    if (state.level < 0) {
        return;
    }
    // A battery that reports five steps (0, 25, 50…%) warns at its lowest step above empty.
    const DeviceModel* model = g_app.device.IsOpen() ? g_app.device.Model() : nullptr;
    const int step = model && model->protocol == DeviceProtocol::NovaStatus ? 100 / std::max<int>(model->statusBatteryMax, 1)
                                                                            : 1;
    const int threshold = std::max(alert.threshold, step);
    if (state.charging || state.level > threshold + 5) {
        g_app.batteryWarned = false;
        return;
    }
    if (!alert.enabled || g_app.batteryWarned || state.level > threshold) {
        return;
    }
    g_app.batteryWarned = true;
    Log("battery low: %d%%", state.level);
    const wchar_t glyph = static_cast<wchar_t>(kGlyphBattery0 + std::clamp(state.level / 10, 0, 10));
    g_app.osd->ShowMessage(glyph, std::wstring(T(Text::BatteryLowTitle)) + L" · " + std::to_wstring(state.level) + L"%",
                           DeviceName() + L" · " + T(Text::BatteryLowText), true);
}

void PushUpdate() {
    g_app.panel->SetUpdate(g_app.updateView);
}

void ShowTrayNotice(const std::wstring& title, const std::wstring& text, DWORD icon) {
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = g_app.window;
    data.uID = kTrayId;
    data.uFlags = NIF_INFO;
    data.dwInfoFlags = icon | NIIF_RESPECT_QUIET_TIME;
    wcsncpy_s(data.szInfoTitle, title.c_str(), _TRUNCATE);
    wcsncpy_s(data.szInfo, text.c_str(), _TRUNCATE);
    Shell_NotifyIconW(NIM_MODIFY, &data);
}

void StartUpdateCheck(bool manual) {
    using State = ui::UpdateView::State;
    if (g_app.updateView.state == State::Checking || g_app.updateView.state == State::Installing) {
        return;
    }
    g_app.updateView.state = State::Checking;
    PushUpdate();
    CheckForUpdate(g_app.window, WM_APP_UPDATE_CHECKED, manual);
}

// Automatic checks: at most once a day and only while they are turned on.
void MaybeCheckForUpdate() {
    if (g_app.settings.checkUpdates && _time64(nullptr) - g_app.settings.lastUpdateCheck >= kUpdateIntervalSeconds) {
        StartUpdateCheck(false);
    }
}

void OnUpdateChecked(std::unique_ptr<UpdateCheckResult> result) {
    using State = ui::UpdateView::State;
    if (result->ok) {
        g_app.settings.lastUpdateCheck = _time64(nullptr);
        ScheduleSave();
    }
    if (result->release) {
        g_app.update = result->release;
        g_app.updateView = {State::Available, result->release->version};
        if (!result->manual && !g_app.updateNotified) {
            g_app.updateNotified = true;
            g_app.updateBalloon = true;
            ShowTrayNotice(std::wstring(kAppName) + L" " + result->release->version, T(Text::UpdateBalloonText),
                           NIIF_INFO);
        }
    } else {
        g_app.updateView = {result->ok ? State::UpToDate : (result->manual ? State::CheckFailed : State::Idle), L""};
    }
    PushUpdate();
}

// Starts the executable again with flag (--after-update or --restart) and closes this instance; the new one waits
// until it has saved and released the headset. False when it did not start.
bool RestartApp(const wchar_t* flag) {
    std::wstring command = L"\"" + ExePath() + L"\" " + flag + L" " + std::to_wstring(GetCurrentProcessId());
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(nullptr, command.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &startup, &process)) {
        Log("restart failed, error %lu", GetLastError());
        return false;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    PostMessageW(g_app.window, WM_CLOSE, 0, 0);
    return true;
}

// The new executable is in place: start it and close this instance, which it waits for.
void OnUpdateInstalled(bool ok) {
    using State = ui::UpdateView::State;
    if (ok) {
        if (RestartApp(L"--after-update")) {
            Log("update: restarting");
            return;
        }
    }
    g_app.updateView.state = State::Failed;
    PushUpdate();
}

void Host::OnCheckForUpdates() {
    StartUpdateCheck(true);
}

void Host::OnInstallUpdate() {
    if (!g_app.update || g_app.updateView.state == ui::UpdateView::State::Installing) {
        return;
    }
    g_app.updateView.state = ui::UpdateView::State::Installing;
    PushUpdate();
    InstallUpdate(g_app.window, WM_APP_UPDATE_INSTALLED, *g_app.update);
}

void Host::OnOpenReleasePage() {
    const std::wstring github = L"https://github.com/";
    const std::wstring page = g_app.update ? g_app.update->pageUrl : L"";
    // The page comes from GitHub's answer; only an address on GitHub without quotes goes to the browser.
    const bool trusted = page.starts_with(github) && page.find(L'"') == std::wstring::npos;
    OpenWithExplorer(trusted ? page : github + kUpdateRepository + L"/releases/latest");
}

ui::Meters Host::ReadMeters() {
    // As heard: after ChatMix and each side's volume. In virtual device mode the bridges know it;
    // otherwise, and for Game or Chat without a bridge, the loudest app session of each group.
    ui::Meters meters;
    if (g_app.settings.routing.enabled && g_app.router.IsRunning()) {
        meters.game = g_app.router.Routes(EqChannel::Game) ? g_app.router.TakeGameMeter()
                                                            : g_app.mixer.GroupPeak(g_app.settings, AppGroup::Game, true);
        meters.chat = g_app.router.Routes(EqChannel::Chat) ? g_app.router.TakeChatMeter()
                                                            : g_app.mixer.GroupPeak(g_app.settings, AppGroup::Chat, true);
        meters.media = g_app.router.TakeMediaMeter();
        meters.aux = g_app.router.TakeAuxMeter();
    } else {
        meters.game = g_app.mixer.GroupPeak(g_app.settings, AppGroup::Game, true);
        meters.chat = g_app.mixer.GroupPeak(g_app.settings, AppGroup::Chat, true);
        meters.media = g_app.mixer.GroupPeak(g_app.settings, AppGroup::Media, true);
        meters.aux = g_app.mixer.GroupPeak(g_app.settings, AppGroup::Aux, true);
    }
    meters.mic = g_app.mic.IsRunning() ? g_app.mic.TakePeak() : 0.0f;
    return meters;
}

void Host::OnQuit() {
    // Posted so the panel finishes its click handler before it is destroyed.
    PostMessageW(g_app.window, WM_CLOSE, 0, 0);
}

bool Host::OnSettingsExport(const std::wstring& path) {
    // The files get what is only in memory first; a running game's profile is left out, as on exit.
    Settings own = g_app.settings;
    const App::ProfileRestore& restore = g_app.profileRestore;
    own.levels = restore.levels.value_or(g_app.levels);
    for (auto [saved, state] : {std::pair{&restore.gameEq, &own.gameEq}, std::pair{&restore.chatEq, &own.chatEq},
                                std::pair{&restore.mediaEq, &own.mediaEq}, std::pair{&restore.auxEq, &own.auxEq}}) {
        if (*saved) {
            *state = **saved;
        }
    }
    SaveSettings(g_app.iniPath, own);
    SaveHeadset();
    SaveAllPluginStates();
    const bool ok = ExportSettings(ConfigDirectory(), path);
    Log("settings %s to %s", ok ? "exported" : "not exported", Utf8(path).c_str());
    return ok;
}

// The archive waits beside the settings; the next instance puts it in place before it reads them, after
// this one has saved and closed.
bool Host::OnSettingsImport(const std::wstring& path) {
    if (!IsSettingsArchive(path)) {
        Log("settings import refused: %s", Utf8(path).c_str());
        return false;
    }
    const std::wstring pending = PendingImportPath(ConfigDirectory());
    if (!CopyFileW(path.c_str(), pending.c_str(), FALSE)) {
        return false;
    }
    if (!RestartApp(L"--restart")) {
        DeleteFileW(pending.c_str());
        return false;
    }
    Log("settings import from %s, restarting", Utf8(path).c_str());
    return true;
}

bool Host::OnPortableChanged(bool portable) {
    const std::wstring from = ConfigDirectory();
    const std::wstring to = portable ? ExeDirectory() : AppDataDirectory();
    if (_wcsicmp(from.c_str(), to.c_str()) == 0) {
        return true;
    }
    // What is only in memory goes to the files first, as for an export.
    Save();
    SaveHeadset();
    SaveAllPluginStates();
    if (!CopySettings(from, to)) {
        Log("settings not copied to %s, error %lu", Utf8(to).c_str(), GetLastError());
        return false;
    }
    // The ini next to the executable is what makes the settings portable, so it leaves that folder last.
    if (!portable && !RecycleSettings(from)) {
        Log("portable settings not removed from %s", Utf8(from).c_str());
        return false;
    }
    // The settings saved on the way out go to their new place.
    g_app.iniPath = to + L"\\OpenChatMix.ini";
    if (!RestartApp(L"--restart")) {
        return false;
    }
    Log("settings moved to %s, restarting", Utf8(to).c_str());
    return true;
}

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == g_app.taskbarCreated && g_app.taskbarCreated != 0) {
        UpdateTray(NIM_ADD);
        return 0;
    }
    if (message == g_app.shellHook && g_app.shellHook != 0) {
        if (wParam == HSHELL_FLASH) {
            OnWindowFlash(reinterpret_cast<HWND>(lParam));
        }
        return 0;
    }

    switch (message) {
    case WM_CREATE: {
        g_app.window = window;
        SetPluginStatusWindow(window);
        DEV_BROADCAST_DEVICEINTERFACE_W filter{};
        filter.dbcc_size = sizeof(filter);
        filter.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
        HidD_GetHidGuid(&filter.dbcc_classguid);
        g_app.deviceNotify = RegisterDeviceNotificationW(window, &filter, DEVICE_NOTIFY_WINDOW_HANDLE);
        WTSRegisterSessionNotification(window, NOTIFY_FOR_THIS_SESSION);
        return 0;
    }

    case WM_APP_TRAY:
        switch (LOWORD(lParam)) {
        case NIN_SELECT:
        case NIN_KEYSELECT:
            KillTimer(window, kTimerTrayCard);
            g_app.trayFlyout->HideCard();
            g_app.panel->Toggle();
            break;
        case NIN_POPUPOPEN:
            // The shell asks at once; the card waits the standard tooltip delay, as a tooltip would.
            SetTimer(window, kTimerTrayCard, GetDoubleClickTime(), nullptr);
            break;
        case NIN_POPUPCLOSE:
            KillTimer(window, kTimerTrayCard);
            g_app.trayFlyout->HideCard();
            break;
        case NIN_BALLOONUSERCLICK:
            if (g_app.updateBalloon) {
                g_app.updateBalloon = false;
                g_app.panel->Show(ui::Page::Settings);
            }
            break;
        case WM_CONTEXTMENU:
            KillTimer(window, kTimerTrayCard);
            ShowTrayMenu(GET_X_LPARAM(wParam), GET_Y_LPARAM(wParam));
            break;
        }
        return 0;

    case WM_HOTKEY:
        switch (static_cast<int>(wParam) - kHotkeyIdBase) {
        case kHotkeyTowardGame:
            ApplyHotkey(LevelsFromBalance(StepBalance(BalanceFromLevels(g_app.levels), -1, BalanceGrid())));
            break;
        case kHotkeyTowardChat:
            ApplyHotkey(LevelsFromBalance(StepBalance(BalanceFromLevels(g_app.levels), 1, BalanceGrid())));
            break;
        case kHotkeyCenter:
            ApplyHotkey(Levels{});
            break;
        case kHotkeyMuteChat:
            ToggleChatMute();
            break;
        case kHotkeyMuteGame:
            ToggleGameMute();
            break;
        case kHotkeyMuteMedia:
            ToggleMediaMute();
            break;
        case kHotkeyMuteAux:
            ToggleAuxMute();
            break;
        case kHotkeyNextOutput:
            NextOutputDevice();
            break;
        case kHotkeyNextMicrophone:
            NextMicrophone();
            break;
        case kHotkeyScreensaver:
            ToggleScreensaver();
            break;
        case kHotkeyGameLouder:
            StepGroupVolume(AppGroup::Game, 1);
            break;
        case kHotkeyGameQuieter:
            StepGroupVolume(AppGroup::Game, -1);
            break;
        case kHotkeyChatLouder:
            StepGroupVolume(AppGroup::Chat, 1);
            break;
        case kHotkeyChatQuieter:
            StepGroupVolume(AppGroup::Chat, -1);
            break;
        case kHotkeyMediaLouder:
            StepGroupVolume(AppGroup::Media, 1);
            break;
        case kHotkeyMediaQuieter:
            StepGroupVolume(AppGroup::Media, -1);
            break;
        case kHotkeyAuxLouder:
            StepGroupVolume(AppGroup::Aux, 1);
            break;
        case kHotkeyAuxQuieter:
            StepGroupVolume(AppGroup::Aux, -1);
            break;
        case kHotkeyMicLouder:
            StepMicVolume(1);
            break;
        case kHotkeyMicQuieter:
            StepMicVolume(-1);
            break;
        case kHotkeyMicApp:
            ToggleMicApp();
            break;
        }
        return 0;

    case WM_APP_CHATMIX: {
        Levels levels;
        if (g_app.device.TakeLevels(levels) && g_app.device.IsOpen()) {
            // State queries report the levels too; only a turned wheel changes them.
            const bool turned = levels != g_app.levels;
            SetLevels(levels, true);
            ScheduleHeadsetVerify(kVerifyAfterDialMs);
            // A wheel on the headset and the knob of a GameDAC or base station have a switch each.
            const bool knob = g_app.features && g_app.features->volumeKnob;
            if (turned && g_app.features && (knob ? g_app.settings.knobPopup : g_app.settings.dialPopup)) {
                g_app.osd->Show(g_app.levels);
            }
        }
        return 0;
    }

    case WM_APP_DIAL_MODE:
        UpdateStatus();
        return 0;

    case WM_APP_HEADSET_VOLUME:
        if (g_app.settings.volumePopup && g_app.features && g_app.features->volumeKnob && g_app.device.IsOpen()) {
            if (const int volume = g_app.device.CurrentVolume(); volume >= 0) {
                g_app.osd->ShowVolume(volume);
            }
        }
        return 0;

    case WM_APP_PLUGIN_STATUS:
        for (const EqChannel channel : kPluginChains) {
            if (LoadedOf(channel).loaded) {
                PushPluginViews(channel);
            }
        }
        return 0;

    case WM_APP_HEADSET:
        if (wParam == kChargingCaseTag) {
            // The case's battery stands where a base station shows its spare one.
            for (const auto& update : g_app.chargingCase.TakeHeadsetUpdates()) {
                if (update.kind == HeadsetUpdate::Kind::Battery && g_app.device.IsOpen()) {
                    g_app.headset.spareBattery = update.value;
                }
            }
            PushHeadset();
            UpdateTray(NIM_MODIFY);
            return 0;
        }
        if (g_app.features) {
            const bool wasOff = g_app.headset.headsetOff;
            auto batteryState = [] {
                const HeadsetState& state = g_app.headset;
                return std::tuple(state.battery, state.spareBattery, state.charging, state.headsetOff);
            };
            const auto before = batteryState();
            bool news = false;
            for (const auto& update : g_app.device.TakeHeadsetUpdates()) {
                news |= update.kind != HeadsetUpdate::Kind::Battery;
                if (update.kind == HeadsetUpdate::Kind::ChatMix) {
                    VerifyDeviceLevels(update.value, update.chat);
                } else {
                    const BluetoothState bluetooth = g_app.headset.bluetooth;
                    const int noise = g_app.headset.values[kNoiseControlCommand];
                    ApplyUpdate(*g_app.features, g_app.headset, update);
                    if (update.kind == HeadsetUpdate::Kind::Setting && g_app.features->windowsSurround &&
                        update.command == g_app.features->windowsSurround) {
                        ReadWindowsSurround();
                    }
                    // Changes the app made itself are already in the state; a status reply is no news.
                    const int changed = g_app.headset.values[kNoiseControlCommand];
                    if (update.fromEvent && update.command == kNoiseCancellingLevel) {
                        g_app.noiseLevelTick = GetTickCount64();
                    }
                    if (update.fromEvent && update.command == kNoiseControlCommand && noise >= 0 && changed != noise) {
                        if (const int mode = NoiseButtonMode(noise, changed, GetTickCount64()); mode >= 0) {
                            Log("noise control %d by the headset's button, set to %d", changed, mode);
                            g_app.host.OnHeadsetSetting(kNoiseControlCommand, mode);
                            ShowNoiseControl(mode);
                        } else {
                            Log("noise control %d on the headset", changed);
                            ShowNoiseControl(changed);
                        }
                    }
                    if (g_app.headset.bluetooth != bluetooth) {
                        Log("Bluetooth %s (mode %d, link %d)", BluetoothName(g_app.headset.bluetooth), update.value,
                            update.chat);
                        UpdateIdleBadge();
                    }
                }
            }
            // A polled status repeats the battery several times a second. Without a change it must not restart the
            // save timer, which would then never run out.
            if (news || batteryState() != before) {
                PushHeadset();
                UpdateStatus();
                ScheduleHeadsetSave();
            }
            CheckBattery();
            if (g_app.headset.headsetOff != wasOff) {
                Log("headset switched %s", g_app.headset.headsetOff ? "off" : "on");
                FollowOutputPriority();
                FollowMicPriority();
                if (!g_app.headset.headsetOff) {
                    RestoreChipEqualizer();
                }
            }
        }
        return 0;

    case WM_APP_ROUTING:
        Log("routing stopped");
        ApplyLevels();
        UpdateRouting();
        SetTimer(window, kTimerRoutingRetry, kRoutingRetryMs, nullptr);
        return 0;

    case WM_APP_DEVICE_LOST:
        if (wParam == kChargingCaseTag) {
            Log("charging case lost");
            g_app.chargingCase.Close();
            g_app.headset.spareBattery = -1;
            PushHeadset();
            UpdateTray(NIM_MODIFY);
            return 0;
        }
        HandleDeviceLost();
        return 0;

    case WM_APP_UPDATE_CHECKED:
        OnUpdateChecked(std::unique_ptr<UpdateCheckResult>(reinterpret_cast<UpdateCheckResult*>(lParam)));
        return 0;

    case WM_APP_UPDATE_INSTALLED:
        OnUpdateInstalled(wParam != 0);
        return 0;

    case WM_APP_MIC_STOPPED:
        Log("mic chain stopped");
        PushMic();
        SetTimer(window, kTimerMicRetry, kMicRetryMs, nullptr);
        return 0;

    case WM_APP_MIC_APP:
        PushMic();
        return 0;

    case WM_APP_MIC_LEVEL:
        g_app.micLevels.Enforce();
        return 0;

    case WM_APP_WHEEL:
        OnChatMixWheel(static_cast<int>(lParam));
        return 0;

    case WM_APP_DEVICE_VOLUME:
        g_app.router.UpdateDeviceVolumes();
        return 0;

    case WM_APP_SESSIONS_CHANGED:
        g_app.mixer.ReleaseExpired();
        ApplyLevels();
        RefreshApps();
        SyncAppRouting();
        return 0;

    case WM_APP_ENDPOINTS_CHANGED:
        SetTimer(window, kTimerRebindAudio, kRebindDelayMs, nullptr);
        return 0;

    case WM_APP_SHOW_PANEL:
        g_app.panel->Show();
        return 0;

    case WM_APP_GG_EVENT:
        CheckIdleScreen();
        return 0;

    case WM_APP_GAMESENSE: {
        const ULONGLONG now = GetTickCount64();
        bool notes = false;
        for (const GameSenseRequest& request : g_app.addOns.TakeRequests()) {
            // OpenChatMix's own add-ons say how they are doing: {"path": their file, "note": a text by language}.
            if (request.endpoint == L"openchatmix_note") {
                const JsonValue* path = request.body.Find(L"path");
                const JsonValue* note = request.body.Find(L"note");
                if (path && path->type == JsonValue::Type::String && note) {
                    g_app.addOnNotes[AddOnNoteKey(path->string)] = *note;
                    notes = true;
                }
                continue;
            }
            g_app.addOnScreens.Handle(request, g_app.settings.addOns, now);
        }
        if (notes) {
            PushAddOns();
        }
        UpdateAddOnScreen();
        UpdateAddOnIdle();
        return 0;
    }

    case WM_APP_GG_HEARTBEAT:
        g_app.settings.ggHeartbeats = g_app.ggWatch.Heartbeats();
        Save();
        return 0;

    case WM_TIMER:
        if (wParam == kTimerGgWatch) {
            WatchGg();
            return 0;
        }
        if (wParam == kTimerAddOnScreen) {
            UpdateAddOnScreen();
            // A display opened only for a notice goes back to the base station after it.
            UpdateDisplayUse();
            return 0;
        }
        if (wParam == kTimerIdleScreen) {
            CheckIdleScreen();
            return 0;
        }
        if (wParam == kTimerTrayMotion) {
            TickTray();
            return 0;
        }
        if (wParam == kTimerDucking) {
            TickDucking();
            return 0;
        }
        if (wParam == kTimerOutputBattery) {
            RefreshOutputBattery();
            return 0;
        }
        if (wParam == kTimerAudioUse) {
            CheckAudioUse();
            UpdateAudioUseWatch();
            return 0;
        }
        KillTimer(window, wParam);
        if (wParam == kTimerTrayCard) {
            ShowTrayCard();
        } else if (wParam == kTimerReconnect) {
            ConnectDevice();
        } else if (wParam == kTimerRebindAudio) {
            // Devices that came or went are looked up again for apps that play or record.
            g_app.streamWatch.Clear();
            // A new default output takes the balance.
            if (!g_app.settings.routing.enabled) {
                UpdateMixerEndpoints();
            }
            g_app.mixer.Rebind();
            ApplyLevels();
            RefreshApps();
            // A group's device that came or went, or a new default output: its apps move there or back to the default.
            if (!g_app.settings.routing.enabled) {
                SyncAppRouting();
            }
            if (g_app.settings.routing.enabled && !g_app.router.IsRunning()) {
                StartRouting();
            }
            FollowOutputPriority();
            RefreshOutputName();
            UpdateStatus();
            FollowMicPriority();
            // A cable or microphone that came back, or a new default microphone. A paused chain takes them when an
            // app records the cable again.
            if (g_app.settings.mic.enabled && !g_app.micPaused &&
                (!g_app.mic.IsRunning() ||
                 (g_app.settings.mic.input.empty() && DefaultCaptureEndpoint(eCommunications) != g_app.micInputId) ||
                 (g_app.settings.mic.monitor && CurrentOutput() != g_app.micMonitorId))) {
                StartMic();
            }
        } else if (wParam == kTimerSaveHeadset) {
            SaveHeadset();
        } else if (wParam == kTimerCommitHeadset) {
            CommitHeadset();
        } else if (wParam == kTimerVerifyHeadset) {
            g_app.device.QueryState();
        } else if (wParam == kTimerSaveSettings) {
            Save();
        } else if (wParam == kTimerSendLevels) {
            SendDeviceLevels();
        } else if (wParam == kTimerOutputSound) {
            FollowOutputSound();
        } else if (wParam == kTimerProfileHeadset) {
            const std::optional<GameProfile> profile = ActiveProfile();
            ApplyProfileHeadsetEq(profile ? &*profile : nullptr);
        } else if (wParam == kTimerSendEqualizer) {
            if (g_app.equalizerPending && g_app.features && g_app.device.IsOpen()) {
                SendEqualizerFilters(*g_app.equalizerPending, g_app.equalizerPendingPreset);
            } else if (g_app.chipPending && g_app.features && g_app.device.IsOpen()) {
                SendEqualizerCurve(*g_app.chipPending);
            } else if (!g_app.pacedEqCommands.empty() && g_app.features && g_app.device.IsOpen()) {
                SendHeadsetCommand(g_app.pacedEqCommands.front(), g_app.features->equalizer.SentAsFeature());
                g_app.pacedEqCommands.erase(g_app.pacedEqCommands.begin());
                if (g_app.pacedEqCommands.empty()) {
                    KillTimer(window, kTimerSendEqualizer);
                } else {
                    SetTimer(window, kTimerSendEqualizer, g_app.features->equalizer.curveGapMs, nullptr);
                }
            } else {
                KillTimer(window, kTimerSendEqualizer);
            }
        } else if (wParam == kTimerUpdateCheck) {
            SetTimer(window, kTimerUpdateCheck, kUpdateTimerMs, nullptr);
            MaybeCheckForUpdate();
        } else if (wParam == kTimerMicRetry) {
            if (g_app.settings.mic.enabled && !g_app.mic.IsRunning() && !g_app.micPaused) {
                StartMic();
            }
        } else if (wParam == kTimerSavePlugins) {
            SetTimer(window, kTimerSavePlugins, kSavePluginsMs, nullptr);
            SaveAllPluginStates();
        } else if (wParam == kTimerRoutingRetry) {
            if (g_app.settings.routing.enabled && !g_app.router.IsRunning()) {
                StartRouting();
            }
        } else if (wParam == kTimerHeadsetQueue) {
            if (!g_app.pacedHeadsetCommands.empty() && g_app.device.IsOpen() && g_app.features) {
                auto cmd = std::move(g_app.pacedHeadsetCommands.front());
                g_app.pacedHeadsetCommands.erase(g_app.pacedHeadsetCommands.begin());
                if (cmd.feature) {
                    g_app.device.SendFeature(cmd.bytes);
                } else {
                    g_app.device.SendCommand(cmd.bytes);
                }
                if (g_app.pacedHeadsetCommands.empty()) {
                    KillTimer(window, kTimerHeadsetQueue);
                } else {
                    SetTimer(window, kTimerHeadsetQueue, g_app.features->commandGapMs, nullptr);
                }
            } else {
                g_app.pacedHeadsetCommands.clear();
                KillTimer(window, kTimerHeadsetQueue);
            }
        }
        return 0;

    case WM_DEVICECHANGE: {
        // A headset, or the charging case of the one connected.
        const bool caseWanted = g_app.features && g_app.features->chargingCase && !g_app.chargingCase.IsOpen();
        if ((!g_app.device.IsOpen() || caseWanted) && IsSupportedArrival(wParam, lParam)) {
            SetTimer(window, kTimerReconnect, kReconnectDelayMs, nullptr);
        }
        return TRUE;
    }

    case WM_POWERBROADCAST:
        if (wParam == PBT_APMSUSPEND) {
            // A frozen frame must not stay on the display while the PC sleeps.
            StopIdleScreen();
        } else if (wParam == PBT_APMRESUMEAUTOMATIC) {
            Log("resume from sleep");
            StopIdleScreen();
            g_app.chargingCase.Close();
            g_app.device.Close();
            UpdateStatus();
            SetTimer(window, kTimerReconnect, kResumeDelayMs, nullptr);
        }
        return TRUE;

    case WM_WTSSESSION_CHANGE:
        if (wParam == WTS_SESSION_UNLOCK) {
            ReinitializeDevice("session unlocked");
        }
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDM_OPEN:
            g_app.panel->Show(ui::Page::Mixer);
            break;
        case IDM_OPEN_OTHER:
            g_app.panel->ShowAs(ui::Page::Mixer, g_app.panel->TrayMode() == PanelMode::Window ? PanelMode::Panel
                                                                                                : PanelMode::Window);
            break;
        case IDM_SETTINGS:
            g_app.panel->Show(ui::Page::Settings);
            break;
        case IDM_RECONNECT:
            ReconnectDevice();
            break;
        case IDM_AUTOSTART:
            ChangeAutostart(!AutostartOn());
            PushSettings();
            break;
        case IDM_EXIT:
            DestroyWindow(window);
            break;
        }
        return 0;

    case WM_SETTINGCHANGE:
        // Light or dark mode and the accent color change the theme and the tray icon.
        if (lParam && CompareStringOrdinal(reinterpret_cast<LPCWSTR>(lParam), -1, L"ImmersiveColorSet", -1, TRUE) ==
                          CSTR_EQUAL) {
            ApplyAppearance();
        }
        break;

    case WM_DWMCOLORIZATIONCOLORCHANGED:
        if (g_app.settings.appearance.windowsAccent) {
            ApplyAppearance();
        }
        break;

    case WM_ENDSESSION:
        if (wParam) {
            Cleanup();
            // Restart Manager (installers, updates) expects the app to exit, not just to save state.
            if (lParam & ENDSESSION_CLOSEAPP) {
                PostQuitMessage(0);
            }
        }
        return 0;

    case WM_DESTROY:
        DeregisterShellHookWindow(window);
        Cleanup();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

}  // namespace

int WINAPI wWinMain(_In_ HINSTANCE instance, _In_opt_ HINSTANCE, _In_ PWSTR, _In_ int) {
    // After an update or a settings import the new instance waits until the old one has released the headset
    // and saved its settings.
    int argc = 0;
    if (LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc)) {
        // The administrator half of an update into a protected folder does nothing else.
        if (argc == 4 && wcscmp(argv[1], kInstallUpdateFlag) == 0) {
            const int code = RunElevatedInstall(argv[2], argv[3]);
            LocalFree(argv);
            return code;
        }
        for (int i = 1; i + 1 < argc; ++i) {
            if (wcscmp(argv[i], L"--after-update") == 0 || wcscmp(argv[i], L"--restart") == 0) {
                if (HANDLE previous = OpenProcess(SYNCHRONIZE, FALSE, static_cast<DWORD>(_wtoi(argv[i + 1])))) {
                    WaitForSingleObject(previous, kUpdateWaitMs);
                    CloseHandle(previous);
                }
            }
        }
        LocalFree(argv);
    }
    CleanUpAfterUpdate();

    HANDLE mutex = CreateMutexW(nullptr, FALSE, L"Local\\OpenChatMix.Instance");
    // An instance running as administrator owns a mutex this process may not open.
    if (const DWORD error = GetLastError(); error == ERROR_ALREADY_EXISTS || (!mutex && error == ERROR_ACCESS_DENIED)) {
        // A second launch opens the panel of the running instance.
        if (HWND running = FindWindowW(kMainWindowClass, nullptr)) {
            DWORD pid = 0;
            GetWindowThreadProcessId(running, &pid);
            AllowSetForegroundWindow(pid);
            PostMessageW(running, WM_APP_SHOW_PANEL, 0, 0);
        }
        return 0;
    }
    CloseLegacyInstance();

    // SessionMixer requires MTA; the UI uses no OLE features, and the file dialog runs on its own STA thread.
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
        return 1;
    }
    g_app.appRouting.Init();

    g_app.instance = instance;
    const std::wstring configDirectory = ConfigDirectory();
    // Imported settings take their place before anything reads them.
    const std::wstring pendingImport = PendingImportPath(configDirectory);
    const bool importPending = GetFileAttributesW(pendingImport.c_str()) != INVALID_FILE_ATTRIBUTES;
    const bool imported = importPending && ImportSettings(configDirectory, pendingImport);
    if (importPending) {
        DeleteFileW(pendingImport.c_str());
    }
    g_app.iniPath = configDirectory + L"\\OpenChatMix.ini";
    const std::wstring legacyIni = ExeDirectory() + L"\\NovaChatMix.ini";
    const bool migrate = GetFileAttributesW(g_app.iniPath.c_str()) == INVALID_FILE_ATTRIBUTES &&
                         GetFileAttributesW(legacyIni.c_str()) != INVALID_FILE_ATTRIBUTES;
    g_app.settings = LoadSettings(migrate ? legacyIni : g_app.iniPath);
    SetLanguage(g_app.settings.language);
    if (g_app.settings.log) {
        LogOpen(configDirectory + L"\\OpenChatMix.log");
    }
    Log("start: %s", Utf8(ExePath()).c_str());
    if (importPending) {
        Log("settings import %s", imported ? "applied" : "failed");
    }
    if (migrate) {
        Log("settings migrated from %s", Utf8(legacyIni).c_str());
    }

    const bool legacyAutostart = RemoveLegacyAutostart();
    if (g_app.settings.firstRun || legacyAutostart || IsAutostartEnabled()) {
        // Also keeps the Run entry pointing at the current location if the executable was moved.
        SetAutostart(true);
    }
    Save();
    g_app.levels = g_app.settings.levels;
    ApplyAppearance();

    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(IDI_APP));
    windowClass.lpszClassName = kMainWindowClass;
    RegisterClassExW(&windowClass);

    g_app.taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_app.shellHook = RegisterWindowMessageW(L"SHELLHOOK");
    // Hidden top-level window: message-only windows miss WM_POWERBROADCAST and TaskbarCreated.
    if (!CreateWindowExW(0, kMainWindowClass, kAppName, WS_OVERLAPPED, 0, 0, 0, 0, nullptr, nullptr, instance,
                         nullptr)) {
        CoUninitialize();
        return 1;
    }

    RegisterShellHookWindow(g_app.window);
    // A second start, which opens the panel, may come from a process without administrator rights while this one
    // has them; Windows passes its message only when allowed. Without the tray icon it is the way to open the app.
    ChangeWindowMessageFilterEx(g_app.window, WM_APP_SHOW_PANEL, MSGFLT_ALLOW, nullptr);
    if (g_app.settings.log) {
        g_app.hangWatch.Start(g_app.window, configDirectory);
    }
    g_app.panel = std::make_unique<ui::Panel>(instance, g_app.host);
    g_app.osd = std::make_unique<ui::Osd>(instance);
    g_app.panel->SetTrayAnchor(g_app.window, kTrayId);
    g_app.panel->SetLevels(g_app.levels);
    g_app.osd->SetReduceMotion(g_app.settings.appearance.reduceMotion);
    ApplyPopupSettings();
    g_app.trayFlyout = std::make_unique<ui::TrayFlyout>(instance, g_app.window);
    g_app.trayFlyout->SetReduceMotion(g_app.settings.appearance.reduceMotion);
    PushSettings();
    PushIdleScreen();
    UpdateTray(NIM_ADD);
    RegisterHotkeys();
    UpdateMouseHook();
    UpdateDucking();
    const ProcessSet processes = RunningProcesses(&g_app.ggHelpers);
    g_app.ggRunning = IsGgRunning(processes);
    if (!g_app.ggRunning) {
        g_app.ggHelpers.clear();
    }
    g_app.ggScreen = FindGgScreenApps(g_app.ggHelpers);
    if (g_app.ggScreen.Any()) {
        Log("SteelSeries GG apps on the display: %s", Utf8(g_app.ggScreen.names).c_str());
    }
    PushIdleScreen();
    g_app.ggWatch.Init(g_app.window, WM_APP_GG_EVENT, WM_APP_GG_HEARTBEAT, &OnGgEventNow);
    g_app.ggWatch.SetHeartbeats(g_app.settings.ggHeartbeats);
    SetTimer(g_app.window, kTimerGgWatch, kGgWatchMs, nullptr);
    g_app.mixer.Init(g_app.window);
    ConnectDevice();
    // Add-ons that draw nothing run without a headset too.
    UpdateAddOns();
    // After ConnectDevice, which finds the headset that becomes the default output again.
    DropSonarDevices();
    if (g_app.settings.routing.enabled && !g_app.router.IsRunning()) {
        StartRouting();
    }
    UpdateRouting();
    FollowOutputPriority();
    StartMic();
    FollowMicPriority();
    UpdateAudioUseWatch();
    if (!g_app.settings.routing.enabled) {
        UpdateMixerEndpoints();
    }
    SyncAppRouting();
    CheckProfiles(processes);
    PushUpdate();
    SetTimer(g_app.window, kTimerUpdateCheck, kFirstUpdateCheckMs, nullptr);
    // The first run opens the panel on the tour, so the app does not just vanish into the tray.
    if (g_app.settings.firstRun) {
        g_app.panel->Show(ui::Page::Welcome);
    }

    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    LogClose();
    CoUninitialize();
    if (mutex) {
        CloseHandle(mutex);
    }
    // Plugin modules stay loaded until the end, and some crash in their own unload code: with everything saved
    // and released, the process ends without running it.
    if (PluginModulesLoaded()) {
        TerminateProcess(GetCurrentProcess(), static_cast<UINT>(message.wParam));
    }
    return static_cast<int>(message.wParam);
}

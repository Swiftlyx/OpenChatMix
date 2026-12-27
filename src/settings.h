#pragma once

#include <array>
#include <map>
#include <set>
#include <optional>
#include <string>
#include <vector>

#include "appearance.h"
#include "balance.h"
#include "headset.h"
#include "hotkeys.h"
#include "i18n.h"
#include "mic_dsp.h"
#include "parametric_eq.h"

enum class AppGroup {
    Game,   // Follows the Game side of ChatMix; default for unknown apps.
    Chat,   // Follows the Chat side of ChatMix.
    Media,  // Never touched by ChatMix.
    Aux,    // Never touched by ChatMix either: a second group like Media, as in SteelSeries Sonar.
};

struct NoCaseLess {
    bool operator()(const std::wstring& a, const std::wstring& b) const;
};

struct AppRule {
    AppGroup group = AppGroup::Game;
    std::wstring path;  // Last known executable path, used for the icon; may be empty.
};

// Where a channel of virtual device mode, or a group without it, plays: on the first connected device of its order
// that is not excluded and whose headset is on. An empty order follows the output (the Windows default without
// virtual devices), and so does a channel none of whose devices is left.
struct ChannelOutput {
    std::vector<std::wstring> order;     // Endpoint IDs, most preferred first; connected devices it does not list
                                         // follow in the order of Settings::outputs.
    std::vector<std::wstring> excluded;  // Endpoint IDs the channel never plays on.

    bool Own() const { return !order.empty(); }
    bool operator==(const ChannelOutput&) const = default;
};

// Virtual device mode: Game and Chat come from two playback devices and are mixed into the output.
struct RoutingSettings {
    bool enabled = false;
    std::wstring game;    // Endpoint IDs.
    std::wstring chat;
    std::wstring media;   // A virtual device of its own for the Media group, chosen by hand; empty: none.
    std::wstring aux;     // The same for the Aux group.
    std::wstring output;  // Empty: the connected SteelSeries headset.
    // Where each channel plays.
    ChannelOutput gameOutput;
    ChannelOutput chatOutput;
    ChannelOutput mediaOutput;
    ChannelOutput auxOutput;
    // The Game and Chat devices are enabled and made the Windows defaults only while the mode runs.
    bool manageDevices = true;
    std::wstring savedDefault;         // Default output and communications device before the mode
    std::wstring savedCommunications;  // took over; restored when it stops.
    // Apps are sent to the Game or Chat device by their group (per-app device in Windows).
    bool autoRoute = true;
    // Executables that got a per-app device from OpenChatMix; cleared again when the mode stops.
    std::vector<std::wstring> routedApps;
    // Game and Chat without a device play on the own devices of a headset that mixes by its dial; while this holds,
    // no virtual devices are assigned to them on their own, also while that headset is away.
    bool headsetDevices = false;
};

// Playback devices in the order they are preferred, and whether OpenChatMix follows that order.
// The order of preference of the playback devices or of the microphones, and switching between them.
struct DevicePriority {
    std::vector<std::wstring> order;     // Endpoint IDs, most preferred first; unlisted devices come after.
    std::vector<std::wstring> excluded;  // Endpoint IDs never switched to automatically or by the hotkey.
    bool switchOnLoss = false;        // The device in use disconnects: take the most preferred device left.
    bool returnToPreferred = false;   // A more preferred device connects: switch back to it.

    bool operator==(const DevicePriority&) const = default;
};

// The panel's two forms: the flyout beside the tray and a window that moves and resizes.
enum class PanelMode { Panel, Window };
// Which form a click on the tray icon opens: the one open last, or always the same.
enum class TrayOpens { Last, Panel, Window };
// The cards the Mixer tab of a wide window can show at its right, as bits.
// kMixerCardsChosen marks that the cards were chosen once, so the link that offers it gives way to a quiet button.
enum MixerCard : uint32_t {
    kMixerCardQuickActions = 1,
    kMixerCardMicrophone = 4,
    kMixerCardDevices = 8,
    kMixerCardsChosen = 16,
};

struct WindowSettings {
    TrayOpens trayOpens = TrayOpens::Last;
    PanelMode lastMode = PanelMode::Panel;
    // The window's normal place as GetWindowPlacement gives it: workspace coordinates in pixels. Empty until the window
    // has been open.
    int left = 0;
    int top = 0;
    int right = 0;
    int bottom = 0;
    bool maximized = false;
    // The column at the right of the Mixer tab in a wide window, and its cards by MixerCard bit.
    bool mixerColumn = true;
    uint32_t mixerCards = 0xF;
    // The switches of the Mixer's quick actions, by key; while quickAuto, those set otherwise than on a fresh start.
    bool quickAuto = true;
    std::vector<std::wstring> quickActions;

    bool operator==(const WindowSettings&) const = default;
};

struct AppearanceSettings {
    ThemeMode theme = ThemeMode::System;
    bool windowsAccent = true;  // Follow the Windows accent color instead of `accent`.
    uint32_t accent = kDefaultAccent;
    // Seed of the Chat side; empty pairs Chat with the accent automatically. The theme keeps it within
    // the soft range and apart from the Game hue.
    std::optional<uint32_t> chatAccent;
    Backdrop backdrop = Backdrop::Acrylic;
    ContrastLevel contrast = ContrastLevel::Standard;
    bool reduceMotion = false;
    // Without the tray icon a second start of OpenChatMix opens it.
    bool trayIcon = true;
    TrayStyle tray = TrayStyle::Color;
    BalancedIcon balancedIcon = BalancedIcon::Bars;
    // The icon at the top of the panel takes the tray icon's balanced mark, or panelBalancedIcon when off.
    bool panelIconLikeTray = true;
    BalancedIcon panelBalancedIcon = BalancedIcon::Bars;
    // The panel's battery mark in Android's colors; otherwise in the battery color and the theme's green and red.
    bool panelBatteryAndroid = true;
    BatteryTint battery = BatteryTint::Theme;      // The battery beside the headset's name.
    BatteryTint trayBattery = BatteryTint::Theme;  // The battery mark of the tray icon.

    bool operator==(const AppearanceSettings&) const = default;
};

// Equalizer of one virtual device stream.
struct EqChannelSettings {
    bool enabled = false;
    std::wstring preset;  // Name of the last chosen preset; empty once the curve was edited.
    ParametricEq eq = FlatEq();

    bool operator==(const EqChannelSettings&) const = default;
};

// Lowers the Game side while there is sound on the Chat side.
struct DuckingSettings {
    bool enabled = false;
    int amount = 50;  // Percent taken from the Game level.

    bool operator==(const DuckingSettings&) const = default;
};

// A plugin in the microphone chain or on a virtual device channel. Its settings live in PluginStates\<id>.bin in
// the config directory.
struct ChainPlugin {
    std::wstring path;
    std::wstring id;
    bool enabled = true;

    bool operator==(const ChainPlugin&) const = default;
};

inline constexpr int kMaxMicAppLevel = 200;  // Percent; above 100 raises a quiet app.

// The microphone through noise suppression, equalizer, compressor and plugins into a virtual cable.
struct MicSettings {
    bool enabled = false;
    std::wstring input;   // Recording device ID; empty: the Windows default communications microphone.
    std::wstring output;  // Playback side of a virtual cable; empty: the VB-Audio "CABLE Input".
    bool keepLevels = true;  // Holds the microphone at level and both ends of the cable at 100%.
    int level = 100;         // The microphone's level in percent while keepLevels holds it; its hotkeys set it.
    NoiseSuppression noise = NoiseSuppression::Standard;
    MicCompressor compressor = MicCompressor::Off;
    MicStageOrder order = kDefaultMicOrder;
    bool monitor = false;  // Also plays the result on the output, to listen to it.
    std::vector<ChainPlugin> plugins;
    bool appSound = false;  // Others also hear the app below, added after the processing.
    std::wstring appExe;    // File name of the app; empty until one is chosen.
    std::wstring appPath;   // Its full path, for its name and icon; may be empty.
    int appLevel = 50;      // Percent, as the others hear it, up to kMaxMicAppLevel.
    bool appDuck = true;    // Quieter while the microphone hears speech.

    bool operator==(const MicSettings&) const = default;
};

// The sound settings that belong to the playback device the virtual device channels play on: their equalizers and
// plugins. Each headset or pair of speakers keeps its own (see Settings::outputDevice).
struct OutputSound {
    EqChannelSettings gameEq;
    EqChannelSettings chatEq;
    EqChannelSettings mediaEq;
    EqChannelSettings auxEq;
    std::vector<ChainPlugin> gamePlugins;
    std::vector<ChainPlugin> chatPlugins;
    std::vector<ChainPlugin> mediaPlugins;
    std::vector<ChainPlugin> auxPlugins;
};

// The processing that belongs to a microphone; each keeps its own (see Settings::micDevice).
struct MicSound {
    EqChannelSettings eq;
    NoiseSuppression noise = NoiseSuppression::Standard;
    MicCompressor compressor = MicCompressor::Off;
    MicStageOrder order = kDefaultMicOrder;
    std::vector<ChainPlugin> plugins;
};

// The sound settings a device keeps while another one is in use, with its name as last seen.
template <class Sound>
struct KeptSound {
    std::wstring name;
    Sound sound;
};

struct BatteryAlertSettings {
    bool enabled = true;
    int threshold = 15;  // Percent.
};

// What a game profile sets for the sound of one playback device.
struct ProfileSound {
    std::wstring gameEq;  // Equalizer presets by name (virtual device mode); empty: unchanged.
    std::wstring chatEq;
    std::wstring mediaEq;
    std::wstring auxEq;
    int headsetEq = -1;   // Headset equalizer preset index; -1: unchanged.

    bool operator==(const ProfileSound&) const = default;
};

// Applied while the game runs and undone when it exits.
struct GameProfile {
    std::wstring exe;
    std::wstring path;
    std::optional<int> balance;  // ChatMix balance as in balance.h, in percent.
    ProfileSound sound;          // For devices without settings of their own.
    std::map<std::wstring, ProfileSound> devices;  // Devices with settings of their own, by SoundDeviceKey.

    // The settings for the device with that key.
    const ProfileSound& SoundFor(const std::wstring& device) const {
        const auto own = devices.find(device);
        return own == devices.end() ? sound : own->second;
    }

    bool operator==(const GameProfile&) const = default;
};

// Order matches the panel.
enum class IdleAnimationKind { Off, Stars, Clock, Life, Blank, Image };

// Plays on the headset display while no sound plays, against OLED burn-in.
// Corner of an icon on the headset display; Off hides it.
enum class IconCorner { Off, TopLeft, TopRight, BottomLeft, BottomRight };

// Bars on the headset display that follow the sound while something plays.
struct VisualizerSettings {
    bool enabled = false;
    bool mediaOnly = true;  // While an app tells Windows it plays music or video; otherwise for any sound.

    bool operator==(const VisualizerSettings&) const = default;
};

struct IdleScreenSettings {
    IdleAnimationKind animation = IdleAnimationKind::Off;
    int delaySeconds = 60;
    bool whileSound = false;  // Sound does not hold the screensaver back; only using the headset or the app does.
    std::wstring image;  // Image or GIF for IdleAnimationKind::Image.
    IconCorner bluetoothIcon = IconCorner::TopRight;  // While the base station's Bluetooth is on.
};

// One step of what an add-on's event puts on the headset display, for lengthMs: an icon with a bold heading and
// wrapped text, or an image. Heading and text are templates: {title}, {message}, {user} and {channel} take the
// event's fields.
struct AddOnDisplay {
    int icon = 0;  // One of the add-on icons; 0 none.
    std::wstring heading;
    std::wstring text;
    std::wstring image;  // An image or GIF shown instead of the heading and text.
    int lengthMs = 3000;

    bool operator==(const AddOnDisplay&) const = default;
};

// What one event of an add-on shows: its displays in turn, a number of times or as long as the event lasts.
struct AddOnEventScreen {
    bool enabled = true;
    bool whileOn = false;  // Repeats as long as the event lasts, e.g. while someone talks.
    int times = 1;
    std::vector<AddOnDisplay> displays;

    bool operator==(const AddOnEventScreen&) const = default;
};

// A program that talks SteelSeries GameSense, which OpenChatMix runs and shows on the headset display while
// SteelSeries GG is closed. The user picks the program.
struct AddOnSettings {
    std::wstring path;
    bool enabled = true;
    std::map<std::wstring, std::wstring> options;
    std::map<std::wstring, AddOnEventScreen> screens;  // Screens the user changed, by event; others are defaults.

    bool operator==(const AddOnSettings&) const = default;
};

// Add-ons OpenChatMix knows how to show without the program describing its screens.
enum class AddOnKind { Generic, Discord };
AddOnKind AddOnKindOf(const std::wstring& path);

// Where popups show on the primary monitor.
enum class PopupCorner { TopRight, TopLeft, BottomRight, BottomLeft };

// What the app makes of a single press of the headset's button that turns ANC on (HeadsetFeatures::noiseButton):
// leaves it, turns transparency on or off instead, or goes back to the mode before.
enum class NoiseButton { Headset, Transparency, Nothing };

struct Settings {
    std::map<std::wstring, AppRule, NoCaseLess> apps;  // Executable name -> rule; Game apps are not stored.
    // Apps left out of ChatMix (removed from Game): in no group, their volume untouched, and in virtual device mode
    // played straight to the output.
    std::set<std::wstring, NoCaseLess> ignoredApps;
    Levels levels;                                     // Restored on start and synced to the device.
    int gameVolume = 100;                              // Volume of each side in percent, on top of ChatMix;
    int chatVolume = 100;                              // Windows volumes stay untouched.
    int mediaVolume = 100;                             // Volume of the Media group, which ChatMix leaves alone.
    int auxVolume = 100;                               // Volume of the Aux group, likewise.
    std::array<Hotkey, kHotkeyCount> hotkeys{};
    UINT wheelModifiers = 0;                           // MOD_* held to turn the balance with the mouse wheel; 0 off.
    Language language = Language::English;
    bool showPopup = true;                             // On-screen popup when hotkeys change the balance.
    bool dialPopup = true;                             // Popup for the headset wheel on headsets without a display.
    bool volumePopup = true;                           // Popup for the volume knob of a GameDAC or base station.
    bool knobPopup = true;                             // Balance popup for the knob of a GameDAC or base station.
    bool noisePopup = true;                            // Popup when noise control changes on the headset.
    bool noiseScreen = true;                           // The same on the base station screen (Nova Pro Wireless).
    NoiseButton noiseButton = NoiseButton::Headset;    // Carried out by the app while it runs.
    bool popups = true;                                // Popups at all; the low battery warning has its own switch.
    PopupCorner popupCorner = PopupCorner::TopRight;
    bool warnGg = true;                                // Notify when SteelSeries GG takes over the headset.
    // Virtual device mode and the microphone processing close their streams while unused, so Windows may sleep.
    bool allowSleep = false;
    bool mediaGroup = false;                           // Offer the Media group outside the virtual device mode.
    bool auxGroup = false;                             // Offer the Aux group, likewise.
    bool equalizer = false;                            // Equalizer tab and processing in virtual device mode.
    // A headset that mixes by a dial the app cannot read (Arctis Pro Wireless, Arctis Pro + GameDAC, Arctis 5): the
    // app's balance applies as for other headphones, with the dial left in the middle.
    bool balanceInApp = false;
    AppearanceSettings appearance;
    WindowSettings window;
    RoutingSettings routing;
    DevicePriority outputs;
    DevicePriority microphones;  // Switching sets the Windows default microphone and a chosen microphone chain input.
    IdleScreenSettings idleScreen;
    VisualizerSettings visualizer;
    EqChannelSettings gameEq;
    EqChannelSettings chatEq;
    EqChannelSettings micEq;
    EqChannelSettings mediaEq;
    EqChannelSettings auxEq;
    // Plugins of the virtual device channels; they run with the equalizer, before the channel's volume.
    std::vector<ChainPlugin> gamePlugins;
    std::vector<ChainPlugin> chatPlugins;
    std::vector<ChainPlugin> mediaPlugins;
    std::vector<ChainPlugin> auxPlugins;
    MicSettings mic;
    DuckingSettings ducking;
    BatteryAlertSettings battery;
    std::vector<GameProfile> profiles;
    // The device the equalizers and plugins above belong to (SoundDeviceKey) and its name; empty until one is seen.
    // Other devices keep theirs apart until they are in use again.
    std::wstring outputDevice;
    std::wstring outputDeviceName;
    std::map<std::wstring, KeptSound<OutputSound>> otherOutputs;
    // The same for the microphone's processing.
    std::wstring micDevice;
    std::wstring micDeviceName;
    std::map<std::wstring, KeptSound<MicSound>> otherMics;
    bool checkUpdates = true;                          // Look for a newer release on GitHub once a day.
    long long lastUpdateCheck = 0;                     // Unix time of the last successful check.
    bool log = false;                                  // Write OpenChatMix.log into the config directory.
    // Heartbeat size learned per SteelSeries GG screen helper, so it is known right after a start.
    std::map<std::wstring, std::vector<unsigned long long>> ggHeartbeats;
    std::vector<AddOnSettings> addOns;
    bool firstRun = false;                             // The ini file did not exist when loaded.
    bool portable = false;                             // Loaded from next to the executable; not a stored key.

    AppGroup GroupOf(const std::wstring& exe) const;
    // The group that applies now: Media and Aux count as Game while they are not available.
    AppGroup EffectiveGroupOf(const std::wstring& exe) const;
    bool IsIgnored(const std::wstring& exe) const { return ignoredApps.contains(exe); }
    // In virtual device mode Media and Aux need a device of their own; without one they play with Game.
    bool MediaAvailable() const { return mediaGroup && (!routing.enabled || !routing.media.empty()); }
    bool AuxAvailable() const { return auxGroup && (!routing.enabled || !routing.aux.empty()); }
    void SetGroup(const std::wstring& exe, AppGroup group, const std::wstring& path);
};

EqChannelSettings& EqStateOf(Settings& settings, EqChannel channel);
const EqChannelSettings& EqStateOf(const Settings& settings, EqChannel channel);
// The plugins of a channel; Mic gives the microphone chain's.
std::vector<ChainPlugin>& PluginsOf(Settings& settings, EqChannel channel);
const std::vector<ChainPlugin>& PluginsOf(const Settings& settings, EqChannel channel);
// The sound settings in use, taken out of or put into the settings as a whole.
OutputSound TakeOutputSound(const Settings& settings);
void PutOutputSound(Settings& settings, const OutputSound& sound);
MicSound TakeMicSound(const Settings& settings);
void PutMicSound(Settings& settings, const MicSound& sound);

std::wstring ExePath();
std::wstring ExeDirectory();
// Next to the executable when OpenChatMix.ini already lives there (portable mode),
// otherwise %APPDATA%\OpenChatMix. The directory is created on demand.
std::wstring ConfigDirectory();
// %APPDATA%\OpenChatMix, created on demand, whether or not the settings are portable; the executable's folder if
// Windows has no application data folder.
std::wstring AppDataDirectory();
// Writes the Log key at once, for the switch in Settings; Save keeps a Log key that exists.
void SaveLogSetting(const std::wstring& path, bool log);

Settings LoadSettings(const std::wstring& path);
void SaveSettings(const std::wstring& path, const Settings& settings);

// Apps that start in the Chat group (Discord, the Xbox party chat).
bool IsDefaultChatApp(const std::wstring& exe);

// Last known native settings of one headset model, so values the device cannot report survive restarts.
void LoadHeadsetState(const std::wstring& path, uint16_t productId, const HeadsetFeatures& features, HeadsetState& state);
void SaveHeadsetState(const std::wstring& path, uint16_t productId, const HeadsetFeatures& features,
                      const HeadsetState& state);

// Autostart via HKCU\Software\Microsoft\Windows\CurrentVersion\Run, or via the sign-in task of
// autostart_task.h while OpenChatMix runs as administrator.
bool IsAutostartEnabled();
bool SetAutostart(bool enable);
// Replaces the Run entry of the NovaChatMix prototype; returns true if it existed.
bool RemoveLegacyAutostart();

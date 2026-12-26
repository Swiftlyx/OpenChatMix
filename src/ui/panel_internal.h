#pragma once

// Layout constants and helpers shared by the panel implementation files.

#include <d2d1.h>

#include <cstdint>
#include <cwctype>
#include <string>
#include <string_view>

#include "../i18n.h"
#include "../settings.h"
#include "design.h"

namespace ui::detail {

inline constexpr wchar_t kWindowClass[] = L"OpenChatMix.Panel";
inline constexpr wchar_t kMainWindowClass[] = L"OpenChatMix.Window";
// Short names for the design tokens used everywhere in the panel (see design.h).
inline constexpr float kHeaderHeight = design::kHeaderHeight;
inline constexpr float kNavHeight = design::kNavHeight;
inline constexpr float kScreenMargin = design::kScreenMargin;
inline constexpr float kRowHeight = design::kRowHeight;
inline constexpr float kRowHintTop = design::kHintTopInRow;
inline constexpr float kGutter = design::kPageGutter;
inline constexpr float kInset = design::kContentInset;
inline constexpr ULONGLONG kReopenGuardMs = 400;
inline constexpr UINT_PTR kMeterTimer = 1;     // Panel window timer that reads the level meters.
inline constexpr UINT_PTR kTooltipTimer = 2;   // Panel window timer for the tooltip delay.
// Panel window timer for drawings that change slowly with time, such as the headset's save countdown: redrawing the
// whole page at the display's refresh rate for them slowed the panel down (issue #7).
inline constexpr UINT_PTR kSlowFrameTimer = 3;
inline constexpr UINT kSlowFrameMs = 66;  // About 15 frames a second.
inline constexpr ULONGLONG kSaveDoneMs = 2000;  // How long Done shows after a headset save.
inline constexpr UINT kTooltipDelayMs = 500;
inline constexpr UINT kMeterIntervalMs = 33;  // A tray click that closed the panel must not reopen it.

// Segoe Fluent Icons / Segoe MDL2 Assets code points.
inline constexpr wchar_t kGlyphSettings = 0xE713;
inline constexpr wchar_t kGlyphBack = 0xE72B;
inline constexpr wchar_t kGlyphAdd = 0xE710;
inline constexpr wchar_t kGlyphSearch = 0xE721;
inline constexpr wchar_t kGlyphGame = 0xE7FC;
inline constexpr wchar_t kGlyphChat = 0xE8BD;
inline constexpr wchar_t kGlyphFolder = 0xE838;
inline constexpr wchar_t kGlyphPower = 0xE7E8;
inline constexpr wchar_t kGlyphCheck = 0xE73E;
inline constexpr wchar_t kGlyphHeadphones = 0xE7F6;
inline constexpr wchar_t kGlyphSpeakers = 0xE7F5;
inline constexpr wchar_t kGlyphChevronLeft = 0xE76B;
inline constexpr wchar_t kGlyphChevronRight = 0xE76C;
inline constexpr wchar_t kGlyphReset = 0xE72C;
inline constexpr wchar_t kGlyphSave = 0xE74E;
inline constexpr wchar_t kGlyphImport = 0xE8E5;
inline constexpr wchar_t kGlyphBattery0 = 0xEBA0;          // EBA0..EBAA: battery 0-100%.
inline constexpr wchar_t kGlyphBatteryCharging0 = 0xEBAB;  // EBAB..EBB5: charging 0-100%.
inline constexpr wchar_t kGlyphMixer = 0xF4C3;
inline constexpr wchar_t kGlyphEqualizer = 0xE9E9;
inline constexpr wchar_t kGlyphPalette = 0xE790;
inline constexpr wchar_t kGlyphVolume = 0xE767;
inline constexpr wchar_t kGlyphApps = 0xF0E2;  // GridView, the Aux group.
inline constexpr wchar_t kGlyphKeyboard = 0xE765;
inline constexpr wchar_t kGlyphBell = 0xEA8F;
inline constexpr wchar_t kGlyphDelete = 0xE74D;
inline constexpr wchar_t kGlyphMute = 0xE74F;
inline constexpr wchar_t kGlyphEdit = 0xE70F;
inline constexpr wchar_t kGlyphCopy = 0xE8C8;
inline constexpr wchar_t kGlyphContrast = 0xE793;
inline constexpr wchar_t kGlyphChevronDown = 0xE70D;
inline constexpr wchar_t kGlyphChevronUp = 0xE70E;
inline constexpr wchar_t kGlyphRemove = 0xE738;  // Minus.
inline constexpr wchar_t kGlyphMicrophone = 0xE720;
inline constexpr wchar_t kGlyphOpenWindow = 0xE8A7;
inline constexpr wchar_t kGlyphHeart = 0xEB51;
inline constexpr wchar_t kGlyphDockPanel = 0xE73F;  // BackToWindow.
inline constexpr wchar_t kGlyphChromeMinimize = 0xE921;
inline constexpr wchar_t kGlyphChromeMaximize = 0xE922;
inline constexpr wchar_t kGlyphChromeRestore = 0xE923;
inline constexpr wchar_t kGlyphChromeClose = 0xE8BB;
inline constexpr wchar_t kGlyphPlugin = 0xEA86;
inline constexpr wchar_t kGlyphDragHandle = 0xE76F;  // GripperBarHorizontal.
inline constexpr wchar_t kGlyphPin = 0xE718;
inline constexpr wchar_t kGlyphPinFill = 0xE842;  // The pin's filled head without its needle; drawn over kGlyphPin.
inline constexpr wchar_t kGlyphBlocked = 0xE733;
inline constexpr wchar_t kGlyphUndo = 0xE7A7;
inline constexpr wchar_t kGlyphInfo = 0xE946;

// Parts of a widget (segments, stepper arrows) get IDs above all fixed ones, so they never collide.
inline constexpr uint32_t PartId(uint32_t id, uint32_t part) {
    return id ^ (part << 24);
}

// Fixed widget IDs; per-item widgets use HashId() with the high bit set.
enum : uint32_t {
    kIdBack = 1,
    kIdMark,
    kIdMixCard,
    kIdSlider,
    kIdRunningList,
    kIdSettingsPage,
    kIdBrowse,
    kIdAutostart,
    kIdShowPopup,
    kIdQuit,
    kIdWarnGg,
    kIdEqReset,
    kIdSnackbar,
    kIdRoutingToggle,
    kIdPickList,
    kIdEqSave,
    kIdEqImport,
    kIdEqFolder,
    kIdRoutingManage,
    kIdIdleChoose,
    kIdSnackbarAction,
    kIdNavigation,    // + destination
    kIdEqGraph = 140,
    kIdEqChannel,
    kIdEqToggle,
    kIdEqPresetButton,
    kIdEqReset2,
    kIdEqPreamp,
    kIdEqBandSelect,
    kIdEqType,
    kIdEqFrequency,
    kIdEqGain,
    kIdEqQ,
    kIdEqBandToggle,
    kIdEqSaveFile,
    kIdEqImportFile,
    kIdEqFolder2,
    kIdEqOpenAudio,
    kIdTheme = 170,
    kIdBackdrop,
    kIdTray,
    kIdReduceMotion,
    kIdContrast,
    kIdSwatch = 180,      // + swatch
    kIdChatSwatch = 190,  // + swatch
    kIdHueSlider = 200,
    kIdChromaSlider,
    kIdMediaGroup,
    kIdAutoRoute,
    kIdDucking,
    kIdDuckingAmount,
    kIdDialPopup,
    kIdBatteryAlert,
    kIdBatteryThreshold,
    kIdAddProfile,
    kIdRemoveProfile,
    kIdProfileBalance,
    kIdProfileGameEq,
    kIdProfileHeadsetEq,
    kIdGroupAdd,
    kIdGroupList,
    kIdRoutingStatus,
    kIdMenu,
    kIdMenuList,
    kIdEqBass,
    kIdEqTreble,
    kIdEqVoice,
    kIdEqSmart,
    kIdEqFeature,
    kIdGamePresets,
    kIdCheckUpdates,
    kIdUpdateAction,
    kIdTrayBalanced,
    kIdWheelControl,
    kIdMicToggle,
    kIdMicKeepLevels,
    kIdMicNoise,
    kIdMicCompressor,
    kIdMicEqEdit,
    kIdAddPlugin,
    kIdMicInputRow,
    kIdMicOutputRow,
    kIdSwitchOnLoss,
    kIdReturnToPreferred,
    kIdPin,
    kIdMicMonitor,
    kIdChainList,
    kIdPluginList,
    kIdOutputList,
    kIdGameVolume,
    kIdChatVolume,
    kIdMicLevel,
    kIdTourNext,
    kIdTourBack,
    kIdTourSkip,
    kIdTourStep,
    kIdTourShow,
    kIdTooltip,
    kIdProfileChatEq,
    kIdProfileMediaEq,
    kIdIdleTest,
    kIdAddAddOn,
    kIdAddOnEnabled,
    kIdRemoveAddOn,
    kIdAddOnEventEnabled,
    kIdAddOnTimes,
    kIdAddOnDisplayList,
    kIdAddOnAddDisplay,
    kIdAddOnPreview,
    kIdAddOnReset,
    kIdAddOnDisplayKind,
    kIdAddOnLength,
    kIdAddOnImage,
    kIdAddOnIcons,
    kIdAddOnHeading,
    kIdAddOnText,
    kIdAddOnRemoveDisplay,
    kIdVisualizer,
    kIdVisualizerFor,
    kIdBatteryTint,
    kIdTrayBatteryTint,
    kIdSettingsExport,
    kIdSettingsImport,
    kIdLog,
    kIdLogFolder,
    kIdVolumePopup,
    kIdPopups,
    kIdPopupCorner,
    kIdKnobPopup,
    kIdMenuScrollbar,
    kIdNoisePopup,
    kIdNoiseScreen,
    kIdPageScrollbar,
    kIdMediaVolume,
    kIdAuxGroup,
    kIdProfileAuxEq,
    kIdAuxVolume,
    kIdPortable,
    kIdDeviceList,
    kIdAllowSleep,
    kIdProfileDevice,
    kIdProfileForget,
    kIdChannelFollow,
    kIdChannelOutputList,
    kIdPanelIconLikeTray,
    kIdPanelBalanced,
    kIdPanelBatteryColors,
    kIdOpenWindow,
    kIdDockPanel,
    kIdWinMinimize,
    kIdWinMaximize,
    kIdWinClose,
    kIdTrayOpens,
    kIdBalanceInApp,
    kIdKofi,
    kIdMixerCards,
    kIdTrayShown,
    kIdMixerColumn,
    kIdMicApp,
    kIdMicAppSource,
    kIdMicAppLevel,
    kIdMicAppDuck,
    kIdAddGroup = 60,
    kIdLanguage = 70,
    kIdEqBand = 80,     // + band
    kIdEqPreset = 100,  // + segment
    kIdRoutingRow = 120,  // + slot
    kIdHotkeyRow = 1000,  // + action
};

// The headset's filter editor uses the equalizer's widget IDs plus this, above the fixed ones and below parts and
// hashed IDs; the Bluetooth equalizer and the switch between the two use them plus the second base.
inline constexpr uint32_t kIdHeadsetEqBase = 0x10000;
inline constexpr uint32_t kIdBluetoothEqBase = 0x20000;
inline constexpr uint32_t kIdMicrophoneEqBase = 0x30000;

enum : uint32_t {
    kKindGroup = 1,
    kKindRunning = 2,
    kKindSetting = 3,
    kKindEndpoint = 4,
    kKindPreset = 5,
    kKindIdle = 6,
    kKindNav = 7,
    kKindProfile = 8,
    kKindEqPreset = 9,
    kKindPlugin = 10,
    kKindOutput = 11,
    kKindStage = 12,
    kKindAppRemove = 13,
    kKindOutputExclude = 14,
    kKindAddOn = 15,
};

inline constexpr uint32_t kHoverChannel = 0xF0;  // Animation channels shared by the components.
inline constexpr uint32_t kShapeChannel = 0xF1;
inline constexpr uint32_t kPressChannel = 0xF2;
inline constexpr uint32_t kSelectChannel = 0xF3;

inline constexpr AppGroup kGroups[] = {AppGroup::Game, AppGroup::Chat, AppGroup::Media, AppGroup::Aux};
inline constexpr AppGroup kAddGroups[] = {AppGroup::Chat, AppGroup::Media, AppGroup::Aux};
// As the list shows them: English and Ukrainian, which the texts are written in, then the others by their own names.
inline constexpr Language kLanguages[] = {
    Language::English, Language::Ukrainian, Language::German,  Language::Spanish, Language::French,
    Language::Italian, Language::Polish,    Language::Portuguese, Language::Turkish, Language::Russian,
    Language::Chinese, Language::Japanese,  Language::Korean};
static_assert(std::size(kLanguages) == static_cast<size_t>(Language::Count), "every Language needs a place");

inline uint32_t HashId(uint32_t kind, std::wstring_view key) {
    uint32_t hash = 2166136261u ^ kind;
    for (const wchar_t c : key) {
        hash ^= static_cast<uint32_t>(std::towlower(c));
        hash *= 16777619u;
    }
    return hash | 0x80000000u;
}

inline uint64_t AnimKey(uint32_t id, uint32_t channel) {
    return (static_cast<uint64_t>(id) << 8) | channel;
}

// The rectangle moved by offset.
inline D2D1_RECT_F Moved(const D2D1_RECT_F& rect, D2D1_POINT_2F offset) {
    return {rect.left + offset.x, rect.top + offset.y, rect.right + offset.x, rect.bottom + offset.y};
}

inline D2D1_RECT_F Inset(const D2D1_RECT_F& rect, float dx, float dy) {
    return {rect.left + dx, rect.top + dy, rect.right - dx, rect.bottom - dy};
}

inline bool Contains(const D2D1_RECT_F& rect, float x, float y) {
    return x >= rect.left && x < rect.right && y >= rect.top && y < rect.bottom;
}

// Text on the Windows clipboard, one line of it; empty when it holds none.
std::wstring ClipboardText(HWND owner);
void SetClipboardText(HWND owner, const std::wstring& text);

inline std::wstring Percent(int value) {
    return std::to_wstring(value) + L"%";
}

inline constexpr uint32_t kAccentPresets[] = {kDefaultAccent, 0xE5484D, 0xE0559A, 0x8E5CF7,
                                              0x3B82F6,       0x14B8A6, 0x22C55E, 0xEAB308};
inline constexpr float kSwatchSize = 40.0f;

inline std::wstring HexColor(uint32_t rgb) {
    wchar_t text[16];
    swprintf_s(text, L"#%06X", rgb & 0xFFFFFF);
    return text;
}

}  // namespace ui::detail

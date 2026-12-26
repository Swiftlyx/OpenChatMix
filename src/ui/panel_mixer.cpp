// Mixer page, groups and adding apps.

#include <algorithm>
#include <cmath>
#include <cwctype>
#include <string>
#include <vector>

#include "../app.h"
#include "../icon.h"
#include "battery_glyphs.h"
#include "panel.h"
#include "panel_internal.h"
#include "widgets.h"

namespace ui {

using namespace detail;

namespace {

constexpr float kAppRowHeight = 56.0f;  // App rows: a 32 DIP icon beside two lines.
constexpr float kGroupVolumeRowHeight = 100.0f;  // A group on the mixer with its volume slider below.
constexpr float kGroupSliderY = 77.0f;           // The slider's center from the top of the row.
constexpr float kGroupPercentWidth = 56.0f;      // The volume beside the chevron.
// The compact group row, for groups that would not fit otherwise: the apps beside the group's name on one line.
constexpr float kGroupCompactRowHeight = 76.0f;
constexpr float kGroupCompactLineHeight = 40.0f;  // The line with the name; it opens the group.
constexpr float kGroupCompactSliderY = 54.0f;

// The text cut to fit maxWidth with an ellipsis, and the width it takes; the ellipsis follows the last
// character that fits, so nothing after it leaves a gap.
std::wstring Elide(Canvas& canvas, const std::wstring& text, TextStyle style, float maxWidth, float& width) {
    width = std::ceil(canvas.Measure(text, style));
    if (width <= maxWidth) {
        return text;
    }
    size_t low = 0;
    size_t high = text.size();
    while (low < high) {
        const size_t middle = (low + high + 1) / 2;
        if (canvas.Measure(text.substr(0, middle) + L"…", style) <= maxWidth) {
            low = middle;
        } else {
            high = middle - 1;
        }
    }
    std::wstring result = text.substr(0, low);
    while (!result.empty() && std::iswspace(result.back())) {
        result.pop_back();
    }
    result += L"…";
    width = std::ceil(canvas.Measure(result, style));
    return result;
}

const wchar_t* GroupName(AppGroup group) {
    switch (group) {
    case AppGroup::Chat: return T(Text::Chat);
    case AppGroup::Media: return T(Text::Media);
    case AppGroup::Aux: return T(Text::Aux);
    case AppGroup::Game: break;
    }
    return T(Text::Game);
}

wchar_t GroupGlyph(AppGroup group) {
    switch (group) {
    case AppGroup::Chat: return kGlyphChat;
    case AppGroup::Media: return kGlyphVolume;
    case AppGroup::Aux: return kGlyphApps;
    case AppGroup::Game: break;
    }
    return kGlyphGame;
}

// As many app names as fit in width, then how many more the group holds; a first name too long for it is cut.
std::wstring AppNames(Canvas& canvas, const std::vector<AppItem>& members, float width) {
    std::wstring names;
    for (size_t index = 0; index < members.size(); ++index) {
        const std::wstring candidate = names.empty() ? members[index].name : names + L", " + members[index].name;
        const size_t rest = members.size() - index - 1;
        const std::wstring more = rest ? L" +" + std::to_wstring(rest) : L"";
        if (!names.empty() && canvas.Measure(candidate + more, TextStyle::BodySmall) > width) {
            names += L" +" + std::to_wstring(members.size() - index);
            break;
        }
        names = candidate;
    }
    float shown = 0.0f;
    return Elide(canvas, names, TextStyle::BodySmall, width, shown);
}

// The group an app is shown in: Media and Aux apps are with Game while their group is not in use.
AppGroup ShownGroup(const Settings& settings, AppGroup group) {
    if ((group == AppGroup::Media && !settings.MediaAvailable()) || (group == AppGroup::Aux && !settings.AuxAvailable())) {
        return AppGroup::Game;
    }
    return group;
}

}  // namespace

std::vector<AppGroup> Panel::AvailableGroups() const {
    std::vector<AppGroup> groups{AppGroup::Game, AppGroup::Chat};
    if (settings_.MediaAvailable()) {
        groups.push_back(AppGroup::Media);
    }
    if (settings_.AuxAvailable()) {
        groups.push_back(AppGroup::Aux);
    }
    return groups;
}

std::vector<AppItem> Panel::AppsInGroup(AppGroup group) const {
    std::vector<AppItem> result;
    for (const auto& app : apps_) {
        if (ShownGroup(settings_, app.group) == group) {
            result.push_back(app);
        }
    }
    return result;
}

void Panel::OpenGroup(AppGroup group) {
    group_ = group;
    GoTo(Page::Group);
}

void Panel::OpenAddApp(AddTarget target) {
    addTarget_ = target;
    addGroup_ = group_;
    GoTo(Page::AddApp);
}

std::wstring Panel::HotkeyHint() const {
    const Hotkey& toGame = hotkeys_[kHotkeyTowardGame];
    const Hotkey& toChat = hotkeys_[kHotkeyTowardChat];
    const Hotkey& center = hotkeys_[kHotkeyCenter];
    if (toGame.IsEmpty() || toChat.IsEmpty()) {
        return T(Text::HotkeysInSettings);
    }
    std::wstring text = toGame.modifiers == toChat.modifiers
                            ? ModifiersText(toGame.modifiers) + KeyText(toGame.key) + L" / " + KeyText(toChat.key)
                            : HotkeyText(toGame) + L" / " + HotkeyText(toChat);
    if (!center.IsEmpty()) {
        text += L"   ·   ";
        text += center.modifiers == toGame.modifiers ? KeyText(center.key) : HotkeyText(center);
        text += L" ";
        text += T(Text::BalancedSuffix);
    }
    return text;
}

float Panel::DrawMixerHeader(float textLeft, float textRight, float top, bool mark) {
    const Palette& p = P();

    const float inMark = mark ? DrawHeaderMark({kInset + 4.0f, top + 28.0f}) : markBatteryShown_;
    canvas_.Text(kAppName, {textLeft, top + 9.0f, textRight, top + 29.0f}, TextStyle::TitleMedium, p.onSurface);
    constexpr float kBatteryIconWidth = 14.0f;
    const bool companion = !companion_.name.empty();
    // A single wireless headset's battery follows the app's name: the icon as in the tray, then the percent. It
    // gives way while the mark shows the charge itself.
    if (!companion && headset_.battery >= 0 && !headset_.headsetOff && inMark < 1.0f) {
        const float iconLeft =
            textLeft + std::ceil(canvas_.Measure(kAppName, TextStyle::TitleMedium)) + design::kSpace3;
        const float charge = headset_.battery / 100.0f;
        const float opacity = 1.0f - inMark;
        Palette faded = p;
        faded.surface = Alpha(p.surface, opacity);
        DrawBatteryIcon(canvas_, faded, {iconLeft + kBatteryIconWidth / 2.0f, top + 19.0f}, 7.5f, charge,
                        headset_.charging, Alpha(BatteryTintColor(settings_.appearance.battery, charge), opacity));
        canvas_.Text(Percent(headset_.battery),
                     {iconLeft + kBatteryIconWidth + design::kSpace1, top + 10.0f, textRight, top + 28.0f},
                     TextStyle::BodySmall, Alpha(p.onSurfaceVariant, opacity));
    }
    // A status line: the dot, the name, how the device is connected as an outlined chip, its battery when two
    // devices show, then what the dial does. When it does not fit, what the dial does gives way first, then the name
    // is cut. The dot is lit for a connected device, or with two devices for the one the sound plays on.
    constexpr float kChipPadding = 6.0f;
    constexpr float kLineHeight = 18.0f;
    const float statusLeft = textLeft + 11.0f;
    auto statusLine = [&](float lineTop, const std::wstring& device, const std::wstring& connection, int battery,
                          bool charging, const std::wstring& detail, bool lit) {
        canvas_.FillCircle({textLeft + 3.0f, lineTop + kLineHeight / 2.0f}, 3.0f, lit ? p.primary : p.outline);
        const float chipWidth =
            connection.empty() ? 0.0f
                               : std::ceil(canvas_.Measure(connection, TextStyle::LabelSmall)) + 2.0f * kChipPadding;
        const float chipSpace = chipWidth > 0.0f ? design::kSpace2 + chipWidth : 0.0f;
        const std::wstring percent = battery >= 0 ? Percent(battery) : L"";
        const float batteryWidth =
            battery >= 0
                ? kBatteryIconWidth + design::kSpace1 + std::ceil(canvas_.Measure(percent, TextStyle::BodySmall))
                : 0.0f;
        const float batterySpace = battery >= 0 ? design::kSpace2 + batteryWidth : 0.0f;
        float nameWidth = 0.0f;
        const std::wstring name = Elide(canvas_, device, TextStyle::BodySmall,
                                        std::max(0.0f, textRight - statusLeft - chipSpace - batterySpace), nameWidth);
        float right = statusLeft + nameWidth;
        canvas_.Text(name, {statusLeft, lineTop, right + 1.0f, lineTop + kLineHeight}, TextStyle::BodySmall,
                     p.onSurfaceVariant);
        if (chipWidth > 0.0f) {
            const D2D1_RECT_F chip{right + design::kSpace2, lineTop + 1.0f, right + chipSpace, lineTop + kLineHeight - 1.0f};
            canvas_.StrokeRound({chip.left + 0.5f, chip.top + 0.5f, chip.right - 0.5f, chip.bottom - 0.5f}, 7.5f,
                                p.outlineVariant, 1.0f);
            canvas_.Text(connection, chip, TextStyle::LabelSmall, p.onSurfaceVariant, TextAlign::Center);
            right = chip.right;
        }
        if (battery >= 0) {
            const float iconLeft = right + design::kSpace2;
            const float charge = battery / 100.0f;
            DrawBatteryIcon(canvas_, p, {iconLeft + kBatteryIconWidth / 2.0f, lineTop + kLineHeight / 2.0f}, 7.5f, charge,
                            charging, BatteryTintColor(settings_.appearance.battery, charge));
            canvas_.Text(percent, {iconLeft + kBatteryIconWidth + design::kSpace1, lineTop, textRight, lineTop + kLineHeight},
                         TextStyle::BodySmall, p.onSurfaceVariant);
            right = iconLeft + batteryWidth;
        }
        const std::wstring tail = detail.empty() ? L"" : L" · " + detail;
        if (!tail.empty() && right + canvas_.Measure(tail, TextStyle::BodySmall) <= textRight) {
            canvas_.Text(tail, {right, lineTop, textRight, lineTop + kLineHeight}, TextStyle::BodySmall, p.onSurfaceVariant);
        }
    };
    const int battery = companion && !headset_.headsetOff ? headset_.battery : -1;
    statusLine(top + 29.0f, device_, connection_, battery, headset_.charging, deviceDetail_,
               companion ? companion_.headsetInUse : deviceConnected_);
    if (companion) {
        statusLine(top + 29.0f + kLineHeight, companion_.name, companion_.connection, companion_.battery, false, L"",
                   companion_.inUse);
    }
    DrawHeaderActions();
    return companion ? kLineHeight : 0.0f;
}

float Panel::DrawHeaderMark(D2D1_POINT_2F center) {
    constexpr float kMarkSize = 28.0f;  // Side of the icon's square in DIP; spans both header lines.
    const Palette& p = P();
    const AppearanceSettings& appearance = settings_.appearance;
    const float game = Animate(AnimKey(kIdMark, 0), gameMuted_ ? 0.0f : levels_.game / 100.0f,
                               design::kSpringSlowSpatial);
    const float chat = Animate(AnimKey(kIdMark, 1), chatMuted_ ? 0.0f : levels_.chat / 100.0f,
                               design::kSpringSlowSpatial);
    // The mark follows the same rules as the tray's: only at the even balance with neither side muted, and the
    // battery only while the headset reports one.
    const int battery = headset_.headsetOff ? -1 : headset_.battery;
    const bool balanced = BalanceFromLevels(levels_) == 0 && !gameMuted_ && !chatMuted_;
    BalancedIcon wanted = !balanced                       ? BalancedIcon::Bars
                          : appearance.panelIconLikeTray ? appearance.balancedIcon
                                                         : appearance.panelBalancedIcon;
    if (wanted == BalancedIcon::Battery && battery < 0) {
        wanted = BalancedIcon::Bars;
    }
    const uint64_t morphKey = AnimKey(kIdMark, 2);
    if (wanted != BalancedIcon::Bars && (headerMark_ == wanted || AnimatedValue(morphKey, 0.0f) < 0.02f)) {
        headerMark_ = wanted;
    }
    const float morph = Animate(morphKey, wanted != BalancedIcon::Bars && headerMark_ == wanted ? 1.0f : 0.0f,
                                design::kSpringSlowSpatial);

    // Past the middle of the morph the battery mark gives way to the full battery icon, which shows the charge.
    float shown = 0.0f;
    if (headerMark_ == BalancedIcon::Battery && battery >= 0) {
        const float u = std::clamp((morph - kBatteryMarkDetailFrom) / (1.0f - kBatteryMarkDetailFrom), 0.0f, 1.0f);
        shown = u * u * (3.0f - 2.0f * u);
    }
    if (shown < 1.0f) {
        // Whole pixels at a whole-pixel position, so the image is drawn 1:1 without blur.
        const float scale = dpi_ / 96.0f;
        const int size = std::max(8, static_cast<int>(std::lround(kMarkSize * scale)));
        const float left = std::round(center.x * scale - size / 2.0f) / scale;
        const float top = std::round(center.y * scale - size / 2.0f) / scale;
        const float charge = std::max(0, battery) / 100.0f;
        auto rgb = [](D2D1_COLOR_F color) {
            auto channel = [](float v) { return static_cast<uint32_t>(std::lround(std::clamp(v, 0.0f, 1.0f) * 255.0f)); };
            return (channel(color.r) << 16) | (channel(color.g) << 8) | channel(color.b);
        };
        HeaderMarkImage image;
        image.size = size;
        image.game = game * 100.0f;
        image.chat = chat * 100.0f;
        image.mark = headerMark_;
        image.morph = morph;
        image.charge = charge;
        image.charging = headset_.charging;
        image.colors[0] = rgb(p.primary);
        image.colors[1] = rgb(p.tertiary);
        image.colors[2] = rgb(BatteryTintColor(appearance.battery, charge));
        if (!headerMarkBitmap_ || !(image == headerMarkImage_)) {
            headerMarkBitmap_.Reset();
            const LevelIconColors colors{image.colors[0], image.colors[1], image.colors[2]};
            if (HICON icon = CreateLevelIcon(size, image.game, image.chat, colors, image.mark, image.morph,
                                             BatteryMark{image.charge, image.charging})) {
                headerMarkBitmap_ = canvas_.BitmapFromIcon(icon);
                DestroyIcon(icon);
            }
            headerMarkImage_ = image;
        }
        if (headerMarkBitmap_) {
            canvas_.Bitmap(headerMarkBitmap_.Get(), {left, top, left + size / scale, top + size / scale}, 1.0f - shown);
        }
    }
    if (shown > 0.0f) {
        DrawHeaderBattery(center, battery, headset_.charging, shown);
    }
    return shown;
}

void Panel::DrawHeaderBattery(D2D1_POINT_2F center, int level, bool charging, float opacity) {
    // The Android 16 status bar battery in units of kUnit DIPs: a 24 x 13 body with corners of 4, and the 1.5 x 6
    // terminal 1 apart from it. The digits are Android's own outlines, centered on the body. While charging the
    // bolt takes the terminal's place, a fifth of it over the body, which is cut 1 unit around it.
    constexpr float kUnit = 15.0f / 13.0f;  // The body is 15 DIPs tall.
    constexpr float kBodyWidth = 24.0f;
    constexpr float kBodyHeight = 13.0f;
    constexpr float kRadius = 4.0f;
    constexpr float kCapGap = 1.0f;
    constexpr float kCapWidth = 1.5f;
    constexpr float kCapHeight = 6.0f;
    constexpr float kBoltOverlap = 0.2f;  // Share of the bolt's width over the body.
    constexpr float kBoltMargin = 1.0f;
    constexpr int kCritical = 20;  // Percent at or below which the fill turns red.
    // The terminal ends where the battery mark's does in the mark's square, so the battery grows toward the page edge.
    constexpr float kRightFromCenter = 13.0f;
    const Palette& p = P();
    const float scale = dpi_ / 96.0f;
    const float left =
        std::round((center.x + kRightFromCenter - (kBodyWidth + kCapGap + kCapWidth) * kUnit) * scale) / scale;
    const float top = std::round((center.y - kBodyHeight * kUnit / 2.0f) * scale) / scale;
    const D2D1_RECT_F body{left, top, left + kBodyWidth * kUnit, top + kBodyHeight * kUnit};
    const float middle = (body.top + body.bottom) / 2.0f;
    const bool full = level >= 100;
    const bool critical = level <= kCritical;

    // Android's colors: white on dark (black on light), green while charging, red when low, with dark digits except
    // on the black fill. The theme's: the battery color, the theme's green and red, digits by the fill's lightness.
    constexpr D2D1_COLOR_F kBlack{0.0f, 0.0f, 0.0f, 1.0f};
    constexpr D2D1_COLOR_F kWhite{1.0f, 1.0f, 1.0f, 1.0f};
    constexpr D2D1_COLOR_F kAndroidGreen{0x18 / 255.0f, 0xCC / 255.0f, 0x47 / 255.0f, 1.0f};
    constexpr D2D1_COLOR_F kAndroidRed{0xFF / 255.0f, 0x0E / 255.0f, 0x01 / 255.0f, 1.0f};
    const float charge = std::clamp(level, 0, 100) / 100.0f;
    const bool android = settings_.appearance.panelBatteryAndroid;
    D2D1_COLOR_F fill{};
    bool darkDigits = true;
    if (android) {
        fill = charging ? kAndroidGreen : critical ? kAndroidRed : p.dark ? kWhite : kBlack;
        darkDigits = p.dark || charging || critical;
    } else {
        fill = charging   ? BatteryColor(1.0f, p.dark)
               : critical ? BatteryColor(0.0f, p.dark)
                          : BatteryTintColor(settings_.appearance.battery, charge);
        darkDigits = 0.2126f * fill.r + 0.7152f * fill.g + 0.0722f * fill.b > 0.4f;
    }
    const D2D1_COLOR_F digits = darkDigits ? Alpha(kBlack, 0.75f) : Alpha(kWhite, 0.9f);
    const D2D1_COLOR_F empty =
        p.dark ? Alpha(kWhite, darkDigits ? 0.55f : 0.3f) : Alpha(kBlack, darkDigits ? 0.2f : 0.55f);
    const D2D1_COLOR_F boltColor = android ? (p.dark ? kWhite : kBlack) : p.onSurface;
    // A full battery is filled up to its terminal.
    const D2D1_COLOR_F frame = full ? fill : empty;

    Microsoft::WRL::ComPtr<ID2D1PathGeometry> bolt;
    if (charging) {
        bolt = canvas_.PathFromSvg(kBatteryBolt.path,
                                   {body.right - kBoltOverlap * kBatteryBolt.width * kUnit,
                                    middle - kBatteryBolt.height * kUnit / 2.0f},
                                   kUnit);
        if (bolt) {
            canvas_.PushCutout(bolt.Get(), kBoltMargin * kUnit);
        }
    }
    canvas_.FillRound(body, kRadius * kUnit, Alpha(frame, opacity));
    if (!full && level > 0) {
        // The charge ends straight, on a whole unit.
        canvas_.PushClip({body.left, body.top, body.left + std::ceil(charge * kBodyWidth) * kUnit, body.bottom});
        canvas_.FillRound(body, kRadius * kUnit, Alpha(fill, opacity));
        canvas_.PopClip();
    }
    // The digits side by side, each centered on the body's height; they are cut around the bolt too.
    const std::wstring number = std::to_wstring(std::clamp(level, 0, 100));
    float width = -kBatteryGlyphGap;
    for (const wchar_t digit : number) {
        width += kBatteryDigits[digit - L'0'].width + kBatteryGlyphGap;
    }
    float x = body.left + (kBodyWidth - width) / 2.0f * kUnit;
    for (const wchar_t digit : number) {
        const BatteryGlyph& glyph = kBatteryDigits[digit - L'0'];
        if (Microsoft::WRL::ComPtr<ID2D1PathGeometry> outline =
                canvas_.PathFromSvg(glyph.path, {x, body.top + (kBodyHeight - glyph.height) / 2.0f * kUnit}, kUnit)) {
            canvas_.FillGeometry(outline.Get(), Alpha(digits, opacity));
        }
        x += (glyph.width + kBatteryGlyphGap) * kUnit;
    }
    if (bolt) {
        canvas_.PopCutout();
        canvas_.FillGeometry(bolt.Get(), Alpha(boltColor, opacity));
    } else if (!charging) {
        const D2D1_RECT_F cap{body.right + kCapGap * kUnit, middle - kCapHeight * kUnit / 2.0f,
                              body.right + (kCapGap + kCapWidth) * kUnit, middle + kCapHeight * kUnit / 2.0f};
        canvas_.FillRound(cap, kCapWidth * kUnit / 2.0f, Alpha(frame, opacity));
    }
}

void Panel::DrawMixer() {
    // A wide window keeps the mixer at the left and, unless turned off, a column of quick actions at the right.
    if (mode_ == PanelMode::Window && settings_.window.mixerColumn && width_ >= 2.0f * design::kPanelWidth) {
        const float side = std::clamp(std::floor(width_ * 0.38f), design::kPanelWidth - 40.0f, 480.0f);
        InColumn(0.0f, width_ - side, [this] { DrawMixerMain(); });
        InColumn(width_ - side, side, [this] { DrawMixerSummary(); });
        return;
    }
    DrawMixerMain();
}

void Panel::DrawMixerSummary() {
    const Palette& p = P();
    const uint32_t cards = settings_.window.mixerCards;
    float y = design::kSpace3 - design::kSpace1;
    bool shown = false;

    // Switches from the settings pages, toggled here as there. Offered only where they apply; the microphone's
    // processing is left to its own card below.
    struct Quick {
        const wchar_t* key;
        Text label;
        bool on;
        bool fresh;  // As a fresh start has it.
        bool offered;
        std::function<void()> toggle;
    };
    const std::vector<Quick> quick{
        {L"routing", Text::RoutingMode, routing_.enabled, false, true,
         [this] { host_.OnRoutingEnabled(!routing_.enabled); }},
        {L"equalizer", Text::Equalizers, settings_.equalizer, false, true,
         [this] { Edit([](Settings& s) { s.equalizer = !s.equalizer; }); }},
        {L"balance", Text::BalanceInApp, settings_.balanceInApp, false, dialUnread_ || settings_.balanceInApp,
         [this] { Edit([](Settings& s) { s.balanceInApp = !s.balanceInApp; }); }},
        {L"media", Text::MediaGroupToggle, settings_.mediaGroup, false, true,
         [this] { Edit([](Settings& s) { s.mediaGroup = !s.mediaGroup; }); }},
        {L"aux", Text::AuxGroupToggle, settings_.auxGroup, false, true,
         [this] { Edit([](Settings& s) { s.auxGroup = !s.auxGroup; }); }},
        {L"ducking", Text::Ducking, settings_.ducking.enabled, false, true,
         [this] { Edit([](Settings& s) { s.ducking.enabled = !s.ducking.enabled; }); }},
        {L"monitor", Text::MicMonitor, settings_.mic.monitor, false, settings_.mic.enabled,
         [this] { Edit([](Settings& s) { s.mic.monitor = !s.mic.monitor; }); }},
        {L"appsound", Text::MicAppToggle, settings_.mic.appSound, false,
         settings_.mic.enabled && !settings_.mic.appExe.empty(),
         [this] { Edit([](Settings& s) { s.mic.appSound = !s.mic.appSound; }); }},
        {L"popups", Text::ShowPopups, settings_.popups, true, true,
         [this] { Edit([](Settings& s) { s.popups = !s.popups; }); }},
        {L"battery", Text::BatteryAlert, settings_.battery.enabled, true,
         (features_ && features_->batteryQuery) || headset_.battery >= 0,
         [this] { Edit([](Settings& s) { s.battery.enabled = !s.battery.enabled; }); }},
        {L"autostart", Text::StartWithWindows, autostart_, true, true,
         [this] {
             autostart_ = !autostart_;
             host_.OnAutostartChanged(autostart_);
             Invalidate();
         }},
        {L"sleep", Text::AllowSleep, settings_.allowSleep, false, true,
         [this] { Edit([](Settings& s) { s.allowSleep = !s.allowSleep; }); }},
        {L"motion", Text::ReduceMotion, settings_.appearance.reduceMotion, false, true,
         [this] { Edit([](Settings& s) { s.appearance.reduceMotion = !s.appearance.reduceMotion; }); }},
    };
    const WindowSettings& window = settings_.window;
    auto picked = [&window](const wchar_t* key) {
        return std::find(window.quickActions.begin(), window.quickActions.end(), key) != window.quickActions.end();
    };
    // Until chosen, the quick actions are the switches set otherwise than on a fresh start.
    std::vector<std::wstring> visible;
    for (const Quick& action : quick) {
        if (action.offered && (window.quickAuto ? action.on != action.fresh : picked(action.key))) {
            visible.push_back(action.key);
        }
    }

    // The menu that picks what shows: the quick actions, then the cards; a menu of checks, open for several.
    auto openPicker = [this, quick, visible](const D2D1_RECT_F& anchor) {
        static constexpr std::pair<uint32_t, Text> kCards[] = {
            {kMixerCardMicrophone, Text::Microphone},
            {kMixerCardDevices, Text::DevicesTitle},
        };
        std::vector<MenuItem> items;
        std::vector<std::function<void(Settings&)>> edits;
        items.push_back({T(Text::QuickActions), true});
        edits.emplace_back();
        for (const Quick& action : quick) {
            if (!action.offered) {
                continue;
            }
            MenuItem item{T(action.label)};
            item.checked = std::find(visible.begin(), visible.end(), action.key) != visible.end();
            items.push_back(std::move(item));
            // The first change keeps what showed until then and goes on from there.
            edits.push_back([visible, key = std::wstring(action.key)](Settings& s) {
                if (s.window.quickAuto) {
                    s.window.quickActions = visible;
                    s.window.quickAuto = false;
                }
                std::vector<std::wstring>& keys = s.window.quickActions;
                const auto found = std::find(keys.begin(), keys.end(), key);
                if (found == keys.end()) {
                    keys.push_back(key);
                } else {
                    keys.erase(found);
                }
                s.window.mixerCards |= kMixerCardsChosen;
            });
        }
        items.push_back({T(Text::MixerCardsSection), true});
        edits.emplace_back();
        for (const auto& [bit, text] : kCards) {
            MenuItem item{T(text)};
            item.checked = (settings_.window.mixerCards & bit) != 0;
            items.push_back(std::move(item));
            edits.push_back([bit](Settings& s) { s.window.mixerCards = (s.window.mixerCards ^ bit) | kMixerCardsChosen; });
        }
        OpenCheckMenu(anchor, std::move(items), [this, edits](int index) {
            if (const auto& edit = edits[static_cast<size_t>(index)]) {
                Edit(edit);
            }
        });
    };
    // Once chosen, a quiet edit button beside the first title opens the menu again.
    bool buttonDrawn = false;
    auto title = [&](const wchar_t* text, float top) {
        const float next = SectionTitle(text, top);
        if (!buttonDrawn && (cards & kMixerCardsChosen)) {
            constexpr float kButtonSize = 32.0f;
            const D2D1_POINT_2F center{TrailingIconCenter(), top + design::kSpace5 / 2.0f};
            const D2D1_RECT_F button{center.x - kButtonSize / 2.0f, center.y - kButtonSize / 2.0f,
                                     center.x + kButtonSize / 2.0f, center.y + kButtonSize / 2.0f};
            StateLayer(kIdMixerCards, button, kButtonSize / 2.0f, P().onSurfaceVariant);
            canvas_.Glyph(kGlyphEdit, center, design::kSmallIconSize + 2.0f, P().onSurfaceVariant);
            AddHit({button, kIdMixerCards, [openPicker, button] { openPicker(button); }});
            Tooltip(kIdMixerCards, T(Text::MixerCardsTip));
            buttonDrawn = true;
        }
        return next;
    };

    // The quick actions, as switches.
    if ((cards & kMixerCardQuickActions) && !visible.empty()) {
        std::vector<CardRow> rows;
        for (const Quick& action : quick) {
            if (std::find(visible.begin(), visible.end(), action.key) != visible.end()) {
                rows.push_back(SwitchItem(HashId(kKindNav, std::wstring(L"quick-") + action.key), T(action.label),
                                          action.on, action.toggle));
            }
        }
        y = title(T(Text::QuickActions), y);
        y = DrawCard(y, rows) + design::kSectionGap;
        shown = true;
    }

    // The microphone's processing: on with the microphone it takes, or off.
    if (cards & kMixerCardMicrophone) {
        const std::wstring state =
            settings_.mic.enabled
                ? std::wstring(T(Text::OptOn)) + L" · " +
                      (mic_.inputName.empty() ? std::wstring(T(Text::MicDefaultInput)) : mic_.inputName)
                : std::wstring(T(Text::OptOff));
        y = title(T(Text::Microphone), y);
        y = DrawCard(y, {NavItem(HashId(kKindNav, L"summary-mic"), kGlyphMicrophone, p.primary,
                                 T(Text::MicProcessing), state, [this] { GoTo(Page::Microphone); })}) +
            design::kSectionGap;
        shown = true;
    }

    // Where the sound plays and what records it: one row, as the devices page shows both.
    if (cards & kMixerCardDevices) {
        const std::wstring none = L"—";
        y = title(T(Text::DevicesTitle), y);
        y = DrawCard(y, {NavItem(HashId(kKindNav, L"summary-devices"), kGlyphSpeakers, p.primary,
                                 settings_.outputDeviceName.empty() ? none : settings_.outputDeviceName,
                                 settings_.micDeviceName.empty() ? none : settings_.micDeviceName,
                                 [this] { GoTo(Page::Outputs); })}) +
            design::kSectionGap;
        shown = true;
    }

    if (!shown) {
        y = PageHint(T(Text::MixerCardsEmpty), y + design::kSpace2);
    }
    if (buttonDrawn) {
        return;
    }

    // Until the cards are chosen once, or while none shows, a link under them offers the choice.
    constexpr float kLinkHeight = 32.0f;
    constexpr float kGlyphWidth = 20.0f;
    const wchar_t* choose = T(Text::MixerCardsTip);
    const float textWidth = std::ceil(canvas_.Measure(choose, TextStyle::LabelLarge));
    const D2D1_RECT_F link{kInset - design::kSpace2, y, kInset + kGlyphWidth + textWidth + design::kSpace2,
                           y + kLinkHeight};
    StateLayer(kIdMixerCards, link, kLinkHeight / 2.0f, p.primary);
    canvas_.Glyph(kGlyphEdit, {kInset + 7.0f, y + kLinkHeight / 2.0f}, 14.0f, p.primary);
    canvas_.Text(choose, {kInset + kGlyphWidth, y, link.right, y + kLinkHeight}, TextStyle::LabelLarge, p.primary);
    AddHit({link, kIdMixerCards, [openPicker, link] { openPicker(link); }});
}

void Panel::DrawMixerMain() {
    const Palette& p = P();
    // In the window the status sits in the top bar, and the ChatMix card starts the page.
    const float headerHeight =
        mode_ == PanelMode::Window
            ? design::kSpace3
            : kHeaderHeight + DrawMixerHeader(kInset + 24.0f, width_ - kGutter - HeaderActionsWidth(), 0.0f, true);
    DrawMixCard({kGutter, headerHeight, width_ - kGutter, headerHeight + 148.0f});

    // The ChatMix card stays in place; the groups below it scroll when they don't fit.
    const float scrollTop = headerHeight + 148.0f;
    const float start = BeginScroll(Page::Mixer, scrollTop);
    float y = SectionTitle(T(Text::Groups), start - 4.0f + design::kSectionGap);
    const std::vector<AppGroup> groups = AvailableGroups();
    // In a wide window the groups form a grid, each in a card of its own, as many to a line as fit at the panel's
    // width each, up to three; four groups go two by two, so none is left alone on a line.
    int columns = 1;
    if (mode_ == PanelMode::Window && !groups.empty()) {
        columns = std::clamp(static_cast<int>(width_ / design::kPanelWidth), 1,
                             std::min(3, static_cast<int>(groups.size())));
        if (groups.size() == 4 && columns == 3) {
            columns = 2;
        }
    }
    const int lines = (static_cast<int>(groups.size()) + columns - 1) / columns;
    const float lineGap = columns > 1 ? design::kGroupGap : design::kSegmentGap;
    // Groups that would run past the bottom of the page take compact rows, so all of them show without scrolling;
    // the virtual device mode card below them may still need it. The page ends kSpace3 below its content.
    const float groupsTop = scrollTop + 4.0f + (y - start);
    const float rowGaps = lineGap * static_cast<float>(std::max(0, lines - 1));
    const bool compact =
        groupsTop + kGroupVolumeRowHeight * static_cast<float>(lines) + rowGaps + design::kSpace3 > ContentBottom();
    const float rowHeight = compact ? kGroupCompactRowHeight : kGroupVolumeRowHeight;
    // A group's row at the current width: the text ends before the volume, which sits on the chevron's line.
    auto groupRow = [&](AppGroup group) -> CardRow {
        const float percentRight = TrailingIconCenter() - design::kSpace4;
        const float namesRight = percentRight - kGroupPercentWidth - design::kSpace3;
        // A compact row has the names beside the group's name, a regular one below it.
        const float namesLeft =
            design::kLeadingTextInset +
            (compact ? std::ceil(canvas_.Measure(GroupName(group), TextStyle::BodyLarge)) + design::kSpace2 : 0.0f);
        const std::wstring names = AppNames(canvas_, AppsInGroup(group), std::max(0.0f, namesRight - namesLeft));
        const D2D1_COLOR_F color = group == AppGroup::Chat    ? p.tertiary
                                   : group == AppGroup::Media ? p.onSurfaceVariant
                                   : group == AppGroup::Aux   ? p.secondary
                                                              : p.primary;
        const uint32_t id = HashId(kKindGroup, std::wstring(L"group") + GroupName(group));
        const std::wstring subtitle = names.empty() ? std::wstring(T(Text::GroupEmpty)) : names;
        // Each group carries its own volume, with what plays in it shown inside the slider.
        return {rowHeight,
                [this, &p, group, id, color, subtitle, compact, namesLeft, percentRight, namesRight](float top) {
                    const bool chat = group == AppGroup::Chat;
                    const bool media = group == AppGroup::Media;
                    const bool aux = group == AppGroup::Aux;
                    const int volume = aux     ? settings_.auxVolume
                                       : media ? settings_.mediaVolume
                                       : chat  ? settings_.chatVolume
                                               : settings_.gameVolume;
                    const float lineHeight = compact ? kGroupCompactLineHeight : design::kTwoLineRowHeight;
                    if (compact) {
                        const float middle = top + lineHeight / 2.0f;
                        canvas_.Glyph(GroupGlyph(group), {design::kLeadingIconCenter, middle}, design::kIconSize - 2.0f,
                                      color);
                        canvas_.Text(GroupName(group),
                                     {design::kLeadingTextInset, middle - 11.0f, namesLeft, middle + 11.0f},
                                     TextStyle::BodyLarge, p.onSurface);
                        // One DIP lower, so the smaller text shares the name's baseline.
                        canvas_.Text(subtitle, {namesLeft, middle - 9.0f, namesRight, middle + 11.0f},
                                     TextStyle::BodySmall, p.onSurfaceVariant);
                        canvas_.Glyph(kGlyphChevronRight, {TrailingIconCenter(), middle}, design::kSmallIconSize,
                                      p.onSurfaceVariant);
                        AddHit({TileRect(top, lineHeight), id, [this, group] { OpenGroup(group); }});
                    } else {
                        DrawNavRow(id, top, GroupGlyph(group), color, GroupName(group), subtitle,
                                   [this, group] { OpenGroup(group); }, kGroupPercentWidth + design::kSpace3);
                    }
                    canvas_.Text(Percent(volume), {percentRight - kGroupPercentWidth, top, percentRight, top + lineHeight},
                                 TextStyle::LabelLarge, p.onSurfaceVariant, TextAlign::Trailing);
                    DrawVolumeSlider(aux     ? kIdAuxVolume
                                     : media ? kIdMediaVolume
                                     : chat  ? kIdChatVolume
                                             : kIdGameVolume,
                                     design::kLeadingTextInset, width_ - kInset,
                                     top + (compact ? kGroupCompactSliderY : kGroupSliderY), volume,
                                     aux     ? meters_.aux
                                     : media ? meters_.media
                                     : chat  ? meters_.chat
                                             : meters_.game,
                                     color,
                                     media || aux ? p.secondaryContainer
                                     : chat       ? p.tertiaryContainer
                                                  : p.primaryContainer,
                                     [this, group](int value) {
                                         Edit([group, value](Settings& s) {
                                             (group == AppGroup::Aux     ? s.auxVolume
                                              : group == AppGroup::Media ? s.mediaVolume
                                              : group == AppGroup::Chat  ? s.chatVolume
                                                                         : s.gameVolume) = value;
                                         });
                                     });
                },
                id};
    };
    if (columns == 1) {
        std::vector<CardRow> rows;
        for (const AppGroup group : groups) {
            rows.push_back(groupRow(group));
        }
        y = DrawCard(y, rows);
    } else {
        // Cards of equal width, the same gap between them across and down.
        const float gap = design::kGroupGap;
        const float tile = std::floor((width_ - 2.0f * kGutter - gap * static_cast<float>(columns - 1)) / columns);
        float bottom = y;
        for (size_t i = 0; i < groups.size(); ++i) {
            const int column = static_cast<int>(i) % columns;
            const int line = static_cast<int>(i) / columns;
            const float top = y + static_cast<float>(line) * (rowHeight + gap);
            InColumn(static_cast<float>(column) * (tile + gap), tile + 2.0f * kGutter,
                     [&] { bottom = std::max(bottom, DrawCard(top, {groupRow(groups[i])})); });
        }
        y = bottom;
    }

    if (routing_.enabled) {
        y = DrawCard(y + design::kGroupGap,
                     {NavItem(kIdRoutingStatus, kGlyphSpeakers, routing_.error ? p.error : p.primary,
                              T(Text::RoutingMode), routing_.status, [this] { GoTo(Page::Audio); })});
    }
    EndScroll(Page::Mixer, scrollTop, y);
}

void Panel::DrawMixCard(const D2D1_RECT_F& card) {
    const Palette& p = P();
    canvas_.FillRound(card, design::kRadiusGroup, Alpha(p.surfaceContainerHigh, p.tileAlpha));
    if (!balanceOnHeadset_) {
        Hit wheel;
        wheel.rect = card;
        wheel.id = kIdMixCard;
        wheel.wheel = [this](int notches) { NudgeBalance(notches, kCoarseSteps); };
        AddHit(std::move(wheel));
    }

    const float left = card.left + design::kItemPadding + design::kSpace1;
    const float right = card.right - design::kItemPadding - design::kSpace1;
    canvas_.Glyph(gameMuted_ ? kGlyphMute : kGlyphGame, {left + 8.0f, card.top + 23.0f}, 16.0f,
                  gameMuted_ ? p.error : p.primary);
    canvas_.Text(gameMuted_ ? T(Text::GameMuted) : T(Text::Game),
                 {left + 24.0f, card.top + 13.0f, left + 160.0f, card.top + 33.0f}, TextStyle::LabelLarge,
                 gameMuted_ ? p.error : p.onSurfaceVariant);
    canvas_.Glyph(chatMuted_ ? kGlyphMute : kGlyphChat, {right - 8.0f, card.top + 23.0f}, 16.0f,
                  chatMuted_ ? p.error : p.tertiary);
    canvas_.Text(chatMuted_ ? T(Text::ChatMuted) : T(Text::Chat),
                 {right - 160.0f, card.top + 13.0f, right - 24.0f, card.top + 33.0f}, TextStyle::LabelLarge,
                 chatMuted_ ? p.error : p.onSurfaceVariant, TextAlign::Trailing);
    if (balanceOnHeadset_) {
        // The dial's position is not known, so there is no balance to show or move; the mute hotkeys still work.
        canvas_.Text(T(Text::BalanceOnHeadset), {left, card.top + 44.0f, right, card.bottom - 12.0f}, TextStyle::BodyMedium,
                     p.onSurfaceVariant, TextAlign::Center, true);
        return;
    }
    canvas_.Text(Percent(levels_.game), {left, card.top + 32.0f, left + 160.0f, card.top + 72.0f}, TextStyle::Number,
                 gameMuted_ ? Alpha(p.primary, 0.4f) : p.primary);
    canvas_.Text(Percent(levels_.chat), {right - 160.0f, card.top + 32.0f, right, card.top + 72.0f},
                 TextStyle::Number, chatMuted_ ? Alpha(p.tertiary, 0.4f) : p.tertiary, TextAlign::Trailing);
    // The even balance gets its own mark between the two levels.
    const bool balanced = BalanceFromLevels(levels_) == 0 && !chatMuted_ && !gameMuted_;
    DrawBalancedChip(canvas_, p, {(left + right) / 2.0f, card.top + 54.0f}, T(Text::Balanced),
                     Animate(AnimKey(kIdMixCard, 3), balanced ? 1.0f : 0.0f, design::kSpringSlowEffects));
    DrawSlider(left, right, card.top + 100.0f);
    canvas_.Text(HotkeyHint(), {card.left + 16.0f, card.bottom - 26.0f, card.right - 16.0f, card.bottom - 8.0f},
                 TextStyle::BodySmall, p.onSurfaceVariant, TextAlign::Center);
}

void Panel::NudgeBalance(int direction, int steps) {
    const int grid = balanceDial_ ? kBalanceSteps : steps;
    const int balance = BalanceFromLevels(levels_);
    const int target = StepBalance(balance, direction, grid);
    if (target != balance) {
        host_.OnBalanceChanged(target);
    }
}

void Panel::DrawSlider(float left, float right, float centerY) {
    constexpr SliderStyle kStyle{16.0f, 6.0f, 44.0f};
    const float position =
        Animate(AnimKey(kIdSlider, 0), static_cast<float>(BalanceFromLevels(levels_)), design::kSpringDefaultSpatial);
    const float handleWidth =
        Animate(AnimKey(kIdSlider, 1), pressedId_ == kIdSlider ? 2.0f : 4.0f, design::kSpringFastSpatial);
    DrawBalanceSlider(canvas_, P(), left, right, centerY, position, handleWidth, kStyle);

    Hit hit;
    hit.rect = {left - 12.0f, centerY - kStyle.handleHeight / 2.0f, right + 12.0f,
                centerY + kStyle.handleHeight / 2.0f};
    hit.id = kIdSlider;
    hit.drag = [this, left, right](float x, float) {
        // Every percent without a headset dial; with one, the dial's positions only.
        const float t = std::clamp((x - left) / (right - left), 0.0f, 1.0f);
        int target = static_cast<int>(std::lround((t * 2.0f - 1.0f) * kBalanceRange));
        if (balanceDial_) {
            target = SnapBalance(target, kBalanceSteps);
        }
        if (target != BalanceFromLevels(levels_)) {
            host_.OnBalanceChanged(target);
        }
    };
    hit.doubleClick = [this] { host_.OnBalanceChanged(0); };
    AddHit(std::move(hit));
}

void Panel::DrawGroup() {
    const Palette& p = P();
    constexpr float kAddWidth = 112.0f;
    std::wstring subtitle;
    if (routing_.enabled && (group_ == AppGroup::Game || group_ == AppGroup::Chat)) {
        const int side = group_ == AppGroup::Chat ? 1 : 0;
        // Without a virtual device the group plays straight on the headset's own device.
        const std::wstring& device = routing_.directNames[side].empty() ? routing_.names[side] : routing_.directNames[side];
        const std::wstring playsOn = std::wstring(T(Text::PlaysOn)) + L" ";
        subtitle = playsOn + (device.empty() ? T(Text::NotSelected) : device.c_str());
        // A device name ends with its driver's in parentheses; without room for it the endpoint's own name
        // stays, and the Audio page shows the whole.
        const float room = width_ - 2.0f * kGutter - design::kIconButtonSize - design::kSpace1 - kAddWidth;
        const size_t driver = device.rfind(L" (");
        if (canvas_.Measure(subtitle, TextStyle::BodySmall) > room && driver != std::wstring::npos && driver > 0 &&
            device.back() == L')') {
            subtitle = playsOn + device.substr(0, driver);
        }
    }
    DrawHeader(GroupName(group_), subtitle.c_str(), kAddWidth);
    const float buttonTop = (kHeaderHeight - design::kButtonHeight) / 2.0f;
    TextButton(kIdGroupAdd, {width_ - kGutter - 104.0f, buttonTop, width_ - kGutter, buttonTop + design::kButtonHeight},
               kGlyphAdd, T(Text::Add), true, [this] { OpenAddApp(AddTarget::Group); });

    const Text hint = group_ == AppGroup::Chat    ? Text::GroupChatHint
                      : group_ == AppGroup::Media ? Text::GroupMediaHint
                      : group_ == AppGroup::Aux   ? Text::GroupAuxHint
                                                  : Text::GroupGameHint;
    const float listTop = PageHint(T(hint), kHeaderHeight);

    const std::vector<AppItem> members = AppsInGroup(group_);
    const D2D1_RECT_F list{kGutter, listTop, width_ - kGutter, ContentBottom() - design::kGroupGap};
    if (members.empty()) {
        DrawCard(listTop, {HintItem(T(Text::AppsEmpty))});
        return;
    }
    DrawList(
        list, kIdGroupList, groupScroll_, members.size(), kAppRowHeight, [](size_t) { return 0u; },
        [&](size_t index, float top) { DrawAppRow(members[index], top); });
    (void)p;
}

void Panel::DrawAppIcon(const AppItem& app, const D2D1_RECT_F& rect) {
    if (!app.path.empty()) {
        if (ID2D1Bitmap* bitmap = IconFor(app.path)) {
            canvas_.Bitmap(bitmap, rect);
            return;
        }
    }
    const D2D1_POINT_2F center{(rect.left + rect.right) / 2.0f, (rect.top + rect.bottom) / 2.0f};
    canvas_.FillCircle(center, (rect.right - rect.left) / 2.0f, P().secondaryContainer);
    const wchar_t initial = app.name.empty() ? L'?' : static_cast<wchar_t>(std::towupper(app.name[0]));
    canvas_.Text(std::wstring(1, initial), rect, TextStyle::TitleMedium, P().onSecondaryContainer, TextAlign::Center);
}

void Panel::DrawAppRow(const AppItem& app, float top) {
    const Palette& p = P();
    const std::vector<AppGroup> groups = AvailableGroups();
    // Four groups take narrower segments, so the app's name keeps some room.
    const float segmentWidth = groups.size() > 3 ? 46.0f : 52.0f;
    const float middle = top + kAppRowHeight / 2.0f;
    DrawAppIcon(app, {kInset, middle - 16.0f, kInset + 32.0f, middle + 16.0f});

    // Every app can be removed: from Chat, Media or Aux it goes back to Game, from Game out of ChatMix.
    const bool removable = true;
    const float removeWidth = removable ? design::kSmallIconButtonSize + design::kSpace1 : 0.0f;
    if (removable) {
        const float centerX = width_ - kInset - design::kSmallIconButtonSize / 2.0f + design::kSpace1;
        IconButton(HashId(kKindAppRemove, app.exe), {centerX, middle}, kGlyphDelete, p.onSurfaceVariant,
                   [this, app] { host_.OnAppRemoved(app); });
        Tooltip(HashId(kKindAppRemove, app.exe),
                T(app.group == AppGroup::Game ? Text::TipLeaveOutOfChatMix : Text::TipRemoveFromGroup));
    }
    const float segmentsRight = width_ - kInset + design::kSpace1 - removeWidth;
    const D2D1_RECT_F segments{segmentsRight - groups.size() * segmentWidth, middle - design::kControlHeight / 2.0f,
                               segmentsRight, middle + design::kControlHeight / 2.0f};
    const float textLeft = kInset + 32.0f + design::kSpace3;
    const float textRight = segments.left - design::kSpace2;
    canvas_.Text(app.name, {textLeft, middle - 19.0f, textRight, middle + 1.0f}, TextStyle::BodyLarge,
                 app.running ? p.onSurface : p.onSurfaceVariant);
    std::wstring detail = app.exe;
    if (!app.running) {
        // Without room for both, the state stays: the name above already tells the app.
        detail = std::wstring(T(Text::NotRunning)) + L" · " + app.exe;
        if (canvas_.Measure(detail, TextStyle::BodySmall) > textRight - textLeft) {
            detail = T(Text::NotRunning);
        }
    }
    canvas_.Text(detail, {textLeft, middle + 1.0f, textRight, middle + 18.0f}, TextStyle::BodySmall,
                 p.onSurfaceVariant);

    const AppGroup effective = ShownGroup(settings_, app.group);
    const int selected = static_cast<int>(std::find(groups.begin(), groups.end(), effective) - groups.begin());
    const bool aside = effective == AppGroup::Media || effective == AppGroup::Aux;
    const D2D1_COLOR_F fill = effective == AppGroup::Chat ? p.tertiary : aside ? p.secondaryContainer : p.primary;
    const D2D1_COLOR_F onFill = effective == AppGroup::Chat ? p.onTertiary : aside ? p.onSecondaryContainer : p.onPrimary;
    std::vector<const wchar_t*> labels;
    for (const AppGroup group : groups) {
        labels.push_back(GroupName(group));
    }
    DrawSegmented(segments, HashId(kKindGroup, app.exe), labels, selected, fill, onFill,
                  [this, app, groups](int index) {
                      if (groups[index] != app.group) {
                          host_.OnGroupChanged(app, groups[index]);
                      }
                  });
}

void Panel::DrawAddApp() {
    const Palette& p = P();
    DrawHeader(T(addTarget_ == AddTarget::Profile  ? Text::AddGame
                 : addTarget_ == AddTarget::MicApp ? Text::MicAppToggle
                                                   : Text::AddApp));

    // Search field: a fully rounded bar, as Material 3 search bars are.
    const D2D1_RECT_F search{kGutter, kHeaderHeight, width_ - kGutter, kHeaderHeight + kRowHeight};
    canvas_.FillRound(search, kRowHeight / 2.0f, Alpha(p.surfaceContainerHigh, p.tileAlpha));
    const float middle = (search.top + search.bottom) / 2.0f;
    canvas_.Glyph(kGlyphSearch, {design::kLeadingIconCenter, middle}, 16.0f, p.onSurfaceVariant);
    const D2D1_RECT_F field{design::kLeadingTextInset, search.top, width_ - kInset, search.bottom};
    float caret = field.left - 2.0f;
    if (filter_.empty()) {
        canvas_.Text(T(Text::SearchApps), Inset(field, 2.0f, 0.0f), TextStyle::BodyLarge, p.onSurfaceVariant);
    } else {
        canvas_.Text(filter_, field, TextStyle::BodyLarge, p.onSurface);
        caret = std::min(field.right, field.left + canvas_.Measure(filter_, TextStyle::BodyLarge) + 1.0f);
    }
    canvas_.FillRect({caret, middle - 10.0f, caret + 1.5f, middle + 10.0f}, p.primary);

    float top = search.bottom + design::kGroupGap;
    if (addTarget_ == AddTarget::Group) {
        const std::vector<AppGroup> groups = AvailableGroups();
        const float labelRight = kInset + canvas_.Measure(T(Text::AddTo), TextStyle::BodyMedium);
        canvas_.Text(T(Text::AddTo), {kInset, top, labelRight + 1.0f, top + design::kControlHeight},
                     TextStyle::BodyMedium, p.onSurfaceVariant);
        std::vector<const wchar_t*> labels;
        for (const AppGroup group : groups) {
            labels.push_back(GroupName(group));
        }
        const int selected = static_cast<int>(std::find(groups.begin(), groups.end(), addGroup_) - groups.begin());
        const bool aside = addGroup_ == AppGroup::Media || addGroup_ == AppGroup::Aux;
        const D2D1_COLOR_F fill = addGroup_ == AppGroup::Chat ? p.tertiary : aside ? p.secondaryContainer : p.primary;
        const D2D1_COLOR_F onFill = addGroup_ == AppGroup::Chat ? p.onTertiary
                                    : aside                     ? p.onSecondaryContainer
                                                                : p.onPrimary;
        const float groupsLeft = labelRight + design::kSpace3;
        DrawSegmented({groupsLeft, top, std::min(width_ - kInset, groupsLeft + 84.0f * groups.size()),
                       top + design::kControlHeight},
                      kIdAddGroup, labels, selected, fill, onFill, [this, groups](int index) {
                          addGroup_ = groups[index];
                          Invalidate();
                      });
        top += design::kControlHeight + design::kGroupGap;
    }
    // Apps that are not running are picked by file under the list.
    const float bottom = ContentBottom() - design::kGroupGap;
    TextButton(kIdBrowse, {kGutter, bottom - design::kButtonHeight, width_ - kGutter, bottom}, kGlyphFolder,
               T(Text::BrowseExe), true, [this] { RunFileDialog(FileDialog::BrowseExe); });

    const std::vector<AppItem> items = FilteredRunningApps();
    const D2D1_RECT_F list{kGutter, top, width_ - kGutter, bottom - design::kButtonHeight - design::kGroupGap};
    if (items.empty()) {
        DrawCard(top, {HintItem(T(filter_.empty() ? Text::NoRunningApps : Text::NothingFound))});
        return;
    }
    DrawList(
        list, kIdRunningList, addScroll_, items.size(), kAppRowHeight,
        [&](size_t index) { return HashId(kKindRunning, items[index].exe); },
        [&](size_t index, float rowTop) { DrawRunningRow(items[index], rowTop); });
}

void Panel::DrawRunningRow(const AppItem& app, float top) {
    const Palette& p = P();
    const bool group = addTarget_ == AddTarget::Group;
    const bool profile = addTarget_ == AddTarget::Profile;
    const uint32_t id = HashId(kKindRunning, app.exe);
    const float middle = top + kAppRowHeight / 2.0f;
    DrawAppIcon(app, {kInset, middle - 16.0f, kInset + 32.0f, middle + 16.0f});
    const float textLeft = kInset + 32.0f + design::kSpace3;
    const float textRight = TrailingIconCenter() - design::kSpace4;
    canvas_.Text(app.name, {textLeft, middle - 19.0f, textRight, middle + 1.0f}, TextStyle::BodyLarge, p.onSurface);
    std::wstring detail = app.exe;
    if (group && app.ignored) {
        detail += std::wstring(L" · ") + T(Text::OutOfChatMix);
    } else if (group && app.group != AppGroup::Game) {
        detail += std::wstring(L" · ") + GroupName(app.group);
    }
    canvas_.Text(detail, {textLeft, middle + 1.0f, textRight, middle + 18.0f}, TextStyle::BodySmall,
                 p.onSurfaceVariant);
    const bool added = profile ? std::any_of(settings_.profiles.begin(), settings_.profiles.end(),
                                             [&](const GameProfile& item) {
                                                 return _wcsicmp(item.exe.c_str(), app.exe.c_str()) == 0;
                                             })
                       : group ? !app.ignored && app.group == addGroup_
                               : _wcsicmp(settings_.mic.appExe.c_str(), app.exe.c_str()) == 0;
    canvas_.Glyph(added ? kGlyphCheck : kGlyphAdd, {TrailingIconCenter(), middle}, 16.0f,
                  added ? p.primary : p.onSurfaceVariant);
    AddHit({TileRect(top, kAppRowHeight), id, [this, app, group, profile] {
                if (!group && !profile) {
                    ChooseMicApp(app);
                } else if (profile) {
                    Edit([app](Settings& s) {
                        const bool known = std::any_of(
                            s.profiles.begin(), s.profiles.end(),
                            [&](const GameProfile& item) { return _wcsicmp(item.exe.c_str(), app.exe.c_str()) == 0; });
                        if (!known) {
                            s.profiles.push_back({app.exe, app.path});
                        }
                    });
                    OpenProfile(app.exe);
                } else {
                    host_.OnGroupChanged(app, addGroup_);
                    group_ = addGroup_;
                    GoTo(Page::Group);
                }
            }});
}

}  // namespace ui

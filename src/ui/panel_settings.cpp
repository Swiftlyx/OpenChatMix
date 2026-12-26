// Settings and their sub-pages.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <string>
#include <vector>

#include "../app.h"
#include "../app_info.h"
#include "../version.h"
#include "panel.h"
#include "panel_internal.h"
#include "widgets.h"

namespace ui {

using namespace detail;

namespace {

constexpr int kDuckingMin = 10;  // Ducking amount in percent, in steps of 10.
constexpr int kDuckingMax = 90;
constexpr int kBatteryMin = 5;  // Battery warning threshold in percent, in steps of 5.
constexpr int kBatteryMax = 50;
constexpr SliderStyle kPickerSlider{12.0f, 5.0f, 32.0f};

std::wstring BalanceText(int balance) {
    const Levels levels = LevelsFromBalance(balance);
    return std::wstring(T(Text::Game)) + L" " + Percent(levels.game) + L" · " + T(Text::Chat) + L" " +
           Percent(levels.chat);
}

}  // namespace

GameProfile* Panel::EditedProfile() {
    const auto found = std::find_if(
        settings_.profiles.begin(), settings_.profiles.end(),
        [&](const GameProfile& profile) { return _wcsicmp(profile.exe.c_str(), profileExe_.c_str()) == 0; });
    return found == settings_.profiles.end() ? nullptr : &*found;
}

void Panel::OpenProfile(const std::wstring& exe) {
    profileExe_ = exe;
    const GameProfile* profile = EditedProfile();
    profileDevice_ = profile && profile->devices.contains(settings_.outputDevice) ? settings_.outputDevice : L"";
    GoTo(Page::ProfileEdit);
}

void Panel::DrawSettings() {
    const Palette& p = P();
    DrawTitle(T(Text::Settings));
    float y = BeginScroll(Page::Settings, kHeaderHeight);

    // Every group of settings has a page of its own; only the update state stays here, at the bottom.
    std::wstring profiles;
    for (const auto& profile : settings_.profiles) {
        profiles += (profiles.empty() ? L"" : L", ") + profile.exe;
    }
    std::wstring addOns;
    for (const auto& addOn : settings_.addOns) {
        addOns += (addOns.empty() ? L"" : L", ") + host_.AppName(addOn.path);
    }
    auto open = [this](Page page) { return [this, page] { GoTo(page); }; };
    y = DrawCard(y, {
                        NavItem(HashId(kKindNav, L"general"), kGlyphSettings, p.primary, T(Text::General),
                                T(Text::GeneralSummary), open(Page::General)),
                        NavItem(HashId(kKindNav, L"appearance"), kGlyphPalette, p.primary, T(Text::Appearance),
                                T(Text::AppearanceSummary), open(Page::Appearance)),
                        NavItem(HashId(kKindNav, L"audio"), kGlyphVolume, p.primary, T(Text::AudioSection),
                                T(Text::AudioSummary), open(Page::Audio)),
                        NavItem(HashId(kKindNav, L"outputs"), kGlyphSpeakers, p.primary, T(Text::DevicesTitle),
                                T(Text::DevicesSummary), open(Page::Outputs)),
                        NavItem(HashId(kKindNav, L"microphone"), kGlyphMicrophone, p.primary, T(Text::Microphone),
                                T(Text::MicSummary), open(Page::Microphone)),
                        NavItem(HashId(kKindNav, L"hotkeys"), kGlyphKeyboard, p.primary, T(Text::Hotkeys), HotkeyHint(),
                                open(Page::Hotkeys)),
                        NavItem(HashId(kKindNav, L"notifications"), kGlyphBell, p.primary, T(Text::Notifications),
                                T(Text::NotificationsSummary), open(Page::Notifications)),
                        NavItem(HashId(kKindNav, L"profiles"), kGlyphGame, p.primary, T(Text::Profiles),
                                profiles.empty() ? T(Text::ProfilesSummary) : profiles, open(Page::Profiles)),
                        NavItem(HashId(kKindNav, L"addons"), kGlyphPlugin, p.primary, T(Text::AddOns),
                                addOns.empty() ? T(Text::AddOnsSummary) : addOns, open(Page::AddOns)),
                    });

    y = SectionTitle(T(Text::Updates), y + design::kSectionGap);
    CardRow status{kRowHeight, [this, &p](float top) {
        using State = UpdateView::State;
        const std::wstring current = std::wstring(T(Text::VersionLabel)) + L" " + APP_VERSION_WSTRING;
        std::wstring text = current;
        const wchar_t* action = T(Text::UpdateCheckNow);
        std::function<void()> click = [this] { host_.OnCheckForUpdates(); };
        D2D1_COLOR_F color = p.onSurface;
        switch (update_.state) {
        case State::Idle:
            break;
        case State::Checking:
            text = T(Text::UpdateChecking);
            action = nullptr;
            break;
        case State::UpToDate:
            text = std::wstring(T(Text::UpdateCurrent)) + L" · " + APP_VERSION_WSTRING;
            break;
        case State::Available:
            text = std::wstring(T(Text::UpdateAvailable)) + L" · " + update_.version;
            color = p.primary;
            action = T(Text::UpdateInstall);
            click = [this] { host_.OnInstallUpdate(); };
            break;
        case State::Installing:
            text = T(Text::UpdateDownloading);
            action = nullptr;
            break;
        case State::Failed:
            text = T(Text::UpdateFailed);
            color = p.error;
            action = T(Text::UpdateOpenPage);
            click = [this] { host_.OnOpenReleasePage(); };
            break;
        case State::CheckFailed:
            text = T(Text::UpdateCheckFailed);
            color = p.error;
            break;
        }
        const float buttonWidth =
            action ? canvas_.Measure(action, TextStyle::LabelLarge) + 2.0f * design::kSpace5 : 0.0f;
        const float right = width_ - design::kContentInset;
        canvas_.Text(text, {design::kContentInset, top, right - buttonWidth - design::kSpace2, top + kRowHeight},
                     TextStyle::BodyLarge, color);
        if (action) {
            const float buttonTop = top + (kRowHeight - design::kControlHeight) / 2.0f;
            TextButton(kIdUpdateAction, {right - buttonWidth, buttonTop, right, buttonTop + design::kControlHeight}, 0,
                       action, true, std::move(click));
        }
    }};
    y = DrawCard(y, {
        SwitchItem(kIdCheckUpdates, T(Text::CheckUpdates), settings_.checkUpdates,
                   [this] { Edit([](Settings& s) { s.checkUpdates = !s.checkUpdates; }); }, T(Text::CheckUpdatesHint)),
        status,
    });
    // Support for the project: a quiet link at the end, a heart and the words in the primary color. Explorer opens
    // it, so the browser does not start with the app's rights.
    constexpr float kLinkHeight = 32.0f;
    constexpr float kHeartWidth = 20.0f;
    y += design::kSpace2;
    const wchar_t* support = T(Text::SupportKofi);
    const float textWidth = std::ceil(canvas_.Measure(support, TextStyle::LabelLarge));
    const D2D1_RECT_F link{kInset - design::kSpace2, y, kInset + kHeartWidth + textWidth + design::kSpace2,
                           y + kLinkHeight};
    StateLayer(kIdKofi, link, kLinkHeight / 2.0f, P().primary);
    canvas_.Glyph(kGlyphHeart, {kInset + 7.0f, y + kLinkHeight / 2.0f}, 14.0f, P().primary);
    canvas_.Text(support, {kInset + kHeartWidth, y, link.right, y + kLinkHeight}, TextStyle::LabelLarge, P().primary);
    AddHit({link, kIdKofi, [] { OpenWithExplorer(L"https://ko-fi.com/swiftlyx"); }});
    Tooltip(kIdKofi, L"ko-fi.com/swiftlyx");
    y += kLinkHeight;
    EndScroll(Page::Settings, kHeaderHeight, y);
}

void Panel::DrawGeneral() {
    const Palette& p = P();
    DrawHeader(T(Text::General));
    float y = BeginSections(BeginScroll(Page::General, kHeaderHeight));

    // A list, so more languages fit later; each is named in its own language.
    const int languages = static_cast<int>(std::size(kLanguages));
    const int current = static_cast<int>(std::find(std::begin(kLanguages), std::end(kLanguages), CurrentLanguage()) -
                                         std::begin(kLanguages)) %
                        languages;
    const CardRow language = DropdownItem(
        kIdLanguage, T(Text::LanguageLabel), current, languages, [](int index) { return std::wstring(InfoOf(kLanguages[index]).name); },
        [this](int index) {
            if (kLanguages[index] != CurrentLanguage()) {
                host_.OnLanguageChanged(kLanguages[index]);
            }
        },
        nullptr);
    y = SectionHeading(T(Text::SectionBasics), y);
    y = DrawCard(y, {
        language,
        ChoiceItem(kIdTrayOpens, T(Text::OpenFromTray), {T(Text::OpenLast), T(Text::OpenPanel), T(Text::OpenWindow)},
                   static_cast<int>(settings_.window.trayOpens),
                   [this](int index) {
                       Edit([index](Settings& s) { s.window.trayOpens = static_cast<TrayOpens>(index); });
                   },
                   T(Text::OpenFromTrayHint)),
        SwitchItem(kIdAutostart, T(Text::StartWithWindows), autostart_, [this] {
            autostart_ = !autostart_;
            host_.OnAutostartChanged(autostart_);
            Invalidate();
        }),
        SwitchItem(
            kIdAllowSleep, T(Text::AllowSleep), settings_.allowSleep,
            [this] { Edit([](Settings& s) { s.allowSleep = !s.allowSleep; }); }, T(Text::AllowSleepHint)),
    }) + design::kGroupGap;

    y = SectionHeading(T(Text::SectionHelp), NextSection(y));
    y = DrawCard(y, {NavItem(kIdTourShow, kGlyphInfo, p.primary, T(Text::TourShow), T(Text::TourShowHint),
                             [this] { GoTo(Page::Welcome); })}) +
        design::kSectionGap;

    // Every setting in one file, and back: two buttons with what they do, or how the last one went.
    y = NextSection(y);
    y = SectionTitle(T(Text::SettingsBackup), y);
    CardRow transfer{kRowHeight, [this](float top) {
                         const float width = (width_ - 2.0f * kInset - design::kSpace2) / 2.0f;
                         const float buttonTop = top + (kRowHeight - design::kControlHeight) / 2.0f;
                         const float bottom = buttonTop + design::kControlHeight;
                         TextButton(kIdSettingsExport, {kInset, buttonTop, kInset + width, bottom}, kGlyphSave,
                                    T(Text::SettingsExport), true, [this] { RunFileDialog(FileDialog::ExportSettings); });
                         TextButton(kIdSettingsImport, {width_ - kInset - width, buttonTop, width_ - kInset, bottom},
                                    kGlyphImport, T(Text::SettingsImport), true,
                                    [this] { RunFileDialog(FileDialog::ImportSettings); });
                     }};
    const CardRow portable =
        SwitchItem(kIdPortable, T(Text::PortableMode), settings_.portable,
                   [this] {
                       portableNote_ = host_.OnPortableChanged(!settings_.portable) ? L"" : T(Text::PortableFailed);
                       Invalidate();
                   },
                   portableNote_.empty() ? T(Text::PortableModeHint) : portableNote_.c_str());
    y = DrawCard(y, {transfer, HintItem(transferNote_.empty() ? T(Text::SettingsTransferHint) : transferNote_.c_str()),
                     portable}) +
        design::kSectionGap;

    // The log for bug reports, without editing the settings file.
    y = NextSection(y);
    y = SectionTitle(T(Text::LogSection), y);
    CardRow folder{kRowHeight, [this](float top) {
                       const float buttonTop = top + (kRowHeight - design::kControlHeight) / 2.0f;
                       TextButton(kIdLogFolder,
                                  {kInset, buttonTop, width_ - kInset, buttonTop + design::kControlHeight},
                                  kGlyphFolder, T(Text::LogFolder), true, [] { OpenWithExplorer(ConfigDirectory()); });
                   }};
    y = DrawCard(y, {SwitchItem(kIdLog, T(Text::LogEnabled), settings_.log,
                                [this] { Edit([](Settings& s) { s.log = !s.log; }); }, T(Text::LogHint)),
                     folder}) +
        design::kGroupGap;

    CardRow quit{kRowHeight,
                 [this, &p](float top) {
                     canvas_.Glyph(kGlyphPower, {design::kLeadingIconCenter, top + kRowHeight / 2.0f},
                                   design::kIconSize - 2.0f, p.error);
                     canvas_.Text(T(Text::Quit), {design::kLeadingTextInset, top, width_ - kInset, top + kRowHeight},
                                  TextStyle::BodyLarge, p.error);
                     AddHit({TileRect(top, kRowHeight), kIdQuit, [this] { host_.OnQuit(); }});
                 },
                 kIdQuit};
    y = DrawCard(y, {quit}) + design::kGroupGap;

    y = WideSection(y);
    y = PageHint(T(Text::SupportFooter), y);
    canvas_.Text(std::wstring(kAppName) + L" " + APP_VERSION_WSTRING, {kInset, y, width_ - kInset, y + design::kSpace5},
                 TextStyle::BodySmall, Alpha(p.onSurfaceVariant, 0.7f));
    y += design::kSpace5;
    EndScroll(Page::General, kHeaderHeight, EndSections(y));
}

void Panel::DrawAppearance() {
    const Palette& p = P();
    const AppearanceSettings& appearance = settings_.appearance;
    DrawHeader(T(Text::Appearance));
    float y = BeginSections(BeginScroll(Page::Appearance, kHeaderHeight));

    y = SectionHeading(T(Text::SectionStyle), y);
    y = DrawCard(
            y,
            {
                ChoiceItem(kIdTheme, T(Text::Theme), {T(Text::ThemeAuto), T(Text::ThemeLight), T(Text::ThemeDark)},
                           static_cast<int>(appearance.theme),
                           [this](int index) {
                               Edit([index](Settings& s) { s.appearance.theme = static_cast<ThemeMode>(index); });
                           }),
                ChoiceItem(kIdBackdrop, T(Text::Background), {T(Text::Acrylic), T(Text::Mica), T(Text::Solid)},
                           static_cast<int>(appearance.backdrop),
                           [this](int index) {
                               Edit([index](Settings& s) { s.appearance.backdrop = static_cast<Backdrop>(index); });
                           }),
                ChoiceItem(kIdContrast, T(Text::Contrast),
                           {T(Text::ContrastStandard), T(Text::ContrastMedium), T(Text::ContrastHigh)},
                           static_cast<int>(appearance.contrast),
                           [this](int index) {
                               Edit([index](Settings& s) { s.appearance.contrast = static_cast<ContrastLevel>(index); });
                           }),
            }) +
        design::kSectionGap;

    // Swatches for each side: Game takes the Windows accent, a preset or a custom color; Chat is paired
    // automatically or takes a preset or a custom color, within the limits the theme sets.
    y = NextSection(y);
    y = SectionTitle(T(Text::Color), y);
    const bool dark = palette_->dark;
    const uint32_t windowsAccent = WindowsAccentColor();
    const uint32_t accent = appearance.windowsAccent ? windowsAccent : appearance.accent;
    auto isPreset = [](uint32_t seed) {
        return std::find(std::begin(kAccentPresets), std::end(kAccentPresets), seed) != std::end(kAccentPresets);
    };

    enum class Mark { None, Windows, Paired, Edit };
    struct Swatch {
        D2D1_COLOR_F color;
        bool selected;
        Mark mark;
        std::function<void()> click;
    };
    constexpr float kLabelHeight = 28.0f;
    constexpr float kSwatchRow = 56.0f;
    constexpr float kCaptionHeight = 28.0f;
    auto swatchRow = [this, &p](const wchar_t* label, uint32_t firstId, std::vector<Swatch> swatches,
                                std::wstring caption) {
        return CardRow{kLabelHeight + 2.0f * kSwatchRow + design::kSpace2 + kCaptionHeight,
                       [this, &p, label, firstId, swatches = std::move(swatches), caption = std::move(caption)](float top) {
            canvas_.Text(label, {kInset, top + design::kHintBottomGap, width_ - kInset, top + kLabelHeight + 6.0f},
                         TextStyle::BodyLarge, p.onSurface);
            const float spacing = (width_ - 2.0f * kInset) / 5.0f;
            for (size_t i = 0; i < swatches.size(); ++i) {
                const float cx = kInset + spacing * (i % 5 + 0.5f);
                const float cy = top + kLabelHeight + design::kSpace2 + kSwatchRow / 2.0f + kSwatchRow * (i / 5);
                const uint32_t id = firstId + static_cast<uint32_t>(i);
                const Swatch& swatch = swatches[i];
                // The chosen swatch springs from a circle into a rounded square, as Material 3 selections do.
                const float chosen = Animate(AnimKey(id, 0), swatch.selected ? 1.0f : 0.0f, design::kSpringFastSpatial);
                const float half = kSwatchSize / 2.0f;
                const float radius = half + (design::kRadiusMedium - half) * std::clamp(chosen, 0.0f, 1.2f);
                const D2D1_RECT_F shape{cx - half, cy - half, cx + half, cy + half};
                const D2D1_RECT_F hover = Inset(shape, -4.0f, -4.0f);
                StateLayer(id, hover, radius + 4.0f, p.onSurface);
                const D2D1_COLOR_F white{1.0f, 1.0f, 1.0f, 0.95f};
                switch (swatch.mark) {
                case Mark::Windows: {
                    canvas_.FillRound(shape, radius, swatch.color);
                    // A four-pane window marks the system accent.
                    for (int index = 0; index < 4; ++index) {
                        const float x = cx - 7.0f + (index % 2) * 7.5f;
                        const float paneTop = cy - 7.0f + (index / 2) * 7.5f;
                        canvas_.FillRound({x, paneTop, x + 6.5f, paneTop + 6.5f}, 1.0f, Alpha(white, 0.97f));
                    }
                    break;
                }
                case Mark::Paired: {
                    // Game blending into the paired Chat color, as the tray icon blends the two sides.
                    const D2D1_COLOR_F blend[] = {p.primary, p.primary, swatch.color, swatch.color};
                    canvas_.FillRoundGradient(shape, radius, blend);
                    if (swatch.selected) {
                        canvas_.Glyph(kGlyphCheck, {cx, cy}, 16.0f, white);
                    }
                    break;
                }
                case Mark::Edit:
                    canvas_.FillRound(shape, radius, swatch.selected ? swatch.color : p.surfaceContainerHighest);
                    canvas_.Glyph(kGlyphEdit, {cx, cy}, 16.0f, swatch.selected ? white : p.onSurface);
                    break;
                case Mark::None:
                    canvas_.FillRound(shape, radius, swatch.color);
                    if (swatch.selected) {
                        canvas_.Glyph(kGlyphCheck, {cx, cy}, 16.0f, white);
                    }
                    break;
                }
                AddHit({hover, id, swatch.click});
            }
            const float captionTop = top + kLabelHeight + design::kSpace2 + 2.0f * kSwatchRow;
            canvas_.Text(caption, {kInset, captionTop, width_ - kInset, captionTop + kCaptionHeight - 4.0f},
                         TextStyle::BodySmall, p.onSurfaceVariant, TextAlign::Center);
        }};
    };

    // Game: the Windows accent, the presets and the custom color.
    const bool gameCustom = !appearance.windowsAccent && !isPreset(appearance.accent);
    std::vector<Swatch> game;
    game.push_back({SeedSwatch(windowsAccent, dark), appearance.windowsAccent, Mark::Windows,
                    [this] { Edit([](Settings& s) { s.appearance.windowsAccent = true; }); }});
    for (const uint32_t seed : kAccentPresets) {
        game.push_back({SeedSwatch(seed, dark), !appearance.windowsAccent && appearance.accent == seed, Mark::None,
                        [this, seed] {
                            Edit([seed](Settings& s) {
                                s.appearance.windowsAccent = false;
                                s.appearance.accent = seed;
                            });
                        }});
    }
    game.push_back({SeedSwatch(appearance.accent, dark), gameCustom, Mark::Edit, [this] {
                        pickerLightZone_.reset();
                        pickerChat_ = false;
                        GoTo(Page::ColorPicker);
                    }});
    const std::wstring gameCaption =
        appearance.windowsAccent ? std::wstring(T(Text::WindowsColor)) + L" · " + HexColor(windowsAccent)
        : gameCustom             ? std::wstring(T(Text::CustomColor)) + L" · " + HexColor(appearance.accent)
                                 : HexColor(appearance.accent);

    // Chat: paired automatically, the presets and the custom color. Swatches show each color as it
    // will be used next to the current Game color.
    const std::optional<uint32_t>& chatAccent = appearance.chatAccent;
    const bool chatCustom = chatAccent && !isPreset(*chatAccent);
    std::vector<Swatch> chat;
    chat.push_back({ChatSwatch(accent, std::nullopt, dark), !chatAccent, Mark::Paired,
                    [this] { Edit([](Settings& s) { s.appearance.chatAccent.reset(); }); }});
    for (const uint32_t seed : kAccentPresets) {
        chat.push_back({ChatSwatch(accent, seed, dark), chatAccent == seed, Mark::None,
                        [this, seed] { Edit([seed](Settings& s) { s.appearance.chatAccent = seed; }); }});
    }
    chat.push_back({ChatSwatch(accent, chatAccent, dark), chatCustom, Mark::Edit, [this] {
                        pickerLightZone_.reset();
                        pickerChat_ = true;
                        GoTo(Page::ColorPicker);
                    }});
    const std::wstring chatHex = HexColor(EffectiveChatSeed(accent, chatAccent));
    const std::wstring chatCaption = !chatAccent ? std::wstring(T(Text::ChatColorAuto)) + L" · " + chatHex
                                     : chatCustom ? std::wstring(T(Text::CustomColor)) + L" · " + chatHex
                                                  : chatHex;

    std::vector<CardRow> colorRows{
        swatchRow(T(Text::GameColor), kIdSwatch, std::move(game), gameCaption),
        swatchRow(T(Text::ChatColor), kIdChatSwatch, std::move(chat), chatCaption),
    };
    // The battery's color is offered only with a headset that reports one, or while it is not the default.
    const bool batteryHeadset = (features_ && features_->batteryQuery) || headset_.battery >= 0;
    if (batteryHeadset || appearance.battery != BatteryTint::Theme) {
        colorRows.push_back(BatteryTintItem(kIdBatteryTint, appearance.battery,
                                            [](Settings& s, BatteryTint tint) { s.appearance.battery = tint; }));
    }
    y = DrawCard(y, colorRows);
    // The hint sits close under the group; with its own gap below that makes a section gap.
    y = PageHint(T(Text::ColorsHint), y + design::kSpace2) + design::kSectionGap - design::kPageHintGap;

    y = NextSection(y);
    y = SectionTitle(T(Text::TrayIcon), y);
    // The battery mark is offered only with a headset that reports one, or while it is the choice.
    std::vector<CardRow> trayRows{
        SwitchItem(kIdTrayShown, T(Text::TrayIconShown), appearance.trayIcon,
                   [this] { Edit([](Settings& s) { s.appearance.trayIcon = !s.appearance.trayIcon; }); },
                   T(Text::TrayIconShownHint)),
        ChoiceItem(kIdTray, T(Text::TrayIconColors), {T(Text::TrayColor), T(Text::TrayMono)},
                   static_cast<int>(appearance.tray),
                   [this](int index) { Edit([index](Settings& s) { s.appearance.tray = static_cast<TrayStyle>(index); }); }),
        BalancedIconItem(kIdTrayBalanced, appearance.balancedIcon,
                         batteryHeadset || appearance.balancedIcon == BalancedIcon::Battery,
                         [](Settings& s, BalancedIcon icon) { s.appearance.balancedIcon = icon; }),
    };
    if (appearance.balancedIcon == BalancedIcon::Battery) {
        trayRows.push_back(HintItem(T(Text::TrayBatteryHint)));
        // The monochrome icon has the taskbar's text color only.
        if (appearance.tray == TrayStyle::Color) {
            trayRows.push_back(BatteryTintItem(kIdTrayBatteryTint, appearance.trayBattery,
                                               [](Settings& s, BatteryTint tint) { s.appearance.trayBattery = tint; }));
        }
    }
    y = DrawCard(y, trayRows) + design::kGroupGap;

    y = DrawCard(y, {
        SwitchItem(kIdReduceMotion, T(Text::ReduceMotion), appearance.reduceMotion,
                   [this] { Edit([](Settings& s) { s.appearance.reduceMotion = !s.appearance.reduceMotion; }); },
                   T(Text::ReduceMotionHint)),
    }) + design::kSectionGap;

    // The icon at the top of the Mixer tab: the tray icon's mark, or one of its own.
    y = NextSection(y);
    y = SectionTitle(T(Text::PanelIcon), y);
    std::vector<CardRow> panelRows{
        SwitchItem(kIdPanelIconLikeTray, T(Text::PanelIconLikeTray), appearance.panelIconLikeTray,
                   [this] { Edit([](Settings& s) { s.appearance.panelIconLikeTray = !s.appearance.panelIconLikeTray; }); },
                   T(Text::PanelIconLikeTrayHint)),
    };
    if (!appearance.panelIconLikeTray) {
        panelRows.push_back(BalancedIconItem(kIdPanelBalanced, appearance.panelBalancedIcon,
                                             batteryHeadset || appearance.panelBalancedIcon == BalancedIcon::Battery,
                                             [](Settings& s, BalancedIcon icon) { s.appearance.panelBalancedIcon = icon; }));
    }
    // The battery's colors matter only while the panel's mark is the battery.
    const BalancedIcon panelMark = appearance.panelIconLikeTray ? appearance.balancedIcon : appearance.panelBalancedIcon;
    if (panelMark == BalancedIcon::Battery) {
        panelRows.push_back(ChoiceItem(
            kIdPanelBatteryColors, T(Text::BatteryColor), {T(Text::BatteryAndroid), T(Text::BatteryByTheme)},
            appearance.panelBatteryAndroid ? 0 : 1,
            [this](int index) { Edit([index](Settings& s) { s.appearance.panelBatteryAndroid = index == 0; }); },
            T(appearance.panelBatteryAndroid ? Text::PanelBatteryAndroidHint : Text::PanelBatteryThemeHint)));
    }
    y = DrawCard(y, panelRows) + design::kSectionGap;

    // The window: the Mixer's column beside ChatMix and the groups.
    y = SectionTitle(T(Text::OpenWindow), NextSection(y));
    y = DrawCard(y, {SwitchItem(kIdMixerColumn, T(Text::MixerColumn), settings_.window.mixerColumn,
                                [this] { Edit([](Settings& s) { s.window.mixerColumn = !s.window.mixerColumn; }); },
                                T(Text::MixerColumnHint))});
    EndScroll(Page::Appearance, kHeaderHeight, EndSections(y));
}

Panel::CardRow Panel::BalancedIconItem(uint32_t id, BalancedIcon icon, bool battery,
                                       std::function<void(Settings&, BalancedIcon)> edit) {
    // Each choice shows the mark itself, in the Game and Chat colors.
    return {design::kChoiceRowHeight, [this, id, icon, battery, edit = std::move(edit)](float top) {
        const Palette& p = P();
        canvas_.Text(T(Text::TrayBalancedIcon), {kInset, top + design::kHintBottomGap, width_ - kInset, top + 34.0f},
                     TextStyle::BodyLarge, p.onSurface);
        const wchar_t* marks[] = {L"", L"", L"", L"", L""};
        const int markCount = static_cast<int>(std::size(marks)) - (battery ? 0 : 1);
        const float bottom = top + design::kChoiceRowHeight - design::kHintBottomGap;
        const D2D1_RECT_F choices{kInset, bottom - design::kControlHeight, width_ - kInset, bottom};
        DrawSegmented(choices, id, std::span(marks, markCount), static_cast<int>(icon), p.secondaryContainer,
                      p.onSecondaryContainer, [this, edit](int index) {
                          Edit([edit, index](Settings& s) { edit(s, static_cast<BalancedIcon>(index)); });
                      });
        // The marks have no labels; their names show as tooltips.
        constexpr Text kMarkNames[] = {Text::TipMarkBars, Text::TipMarkSquare, Text::TipMarkRing, Text::TipMarkEquals,
                                       Text::TipMarkBattery};
        for (int index = 0; index < markCount; ++index) {
            Tooltip(PartId(id, static_cast<uint32_t>(index) + 1), T(kMarkNames[index]));
        }
        const float width = (choices.right - choices.left - (markCount - 1) * design::kButtonGroupGap) / markCount;
        for (int index = 0; index < markCount; ++index) {
            const D2D1_POINT_2F c{choices.left + index * (width + design::kButtonGroupGap) + width / 2.0f,
                                  (choices.top + choices.bottom) / 2.0f};
            DrawBalancedIconPreview(static_cast<BalancedIcon>(index), c);
        }
    }};
}

void Panel::DrawBalancedIconPreview(BalancedIcon icon, D2D1_POINT_2F c) {
    const Palette& p = P();
    constexpr float kHalf = 8.0f;  // The marks fill a 16 x 16 square, like the tray icon.
    // The square and the ring blend Game into Chat across their middle third, as the tray icon does.
    const D2D1_COLOR_F blend[] = {p.primary, p.primary, p.tertiary, p.tertiary};
    switch (icon) {
    case BalancedIcon::Bars:
        canvas_.FillRound({c.x - 7.0f, c.y - kHalf, c.x - 2.0f, c.y + kHalf}, 2.5f, p.primary);
        canvas_.FillRound({c.x + 2.0f, c.y - kHalf, c.x + 7.0f, c.y + kHalf}, 2.5f, p.tertiary);
        break;
    case BalancedIcon::Square:
        canvas_.FillRoundGradient({c.x - 6.5f, c.y - 6.5f, c.x + 6.5f, c.y + 6.5f}, 3.0f, blend);
        break;
    case BalancedIcon::Ring:
        canvas_.StrokeCircleGradient(c, 5.5f, blend, 2.5f);
        break;
    case BalancedIcon::Equals:
        canvas_.FillRound({c.x - 7.0f, c.y - 5.5f, c.x + 7.0f, c.y - 1.5f}, 2.0f, p.primary);
        canvas_.FillRound({c.x - 7.0f, c.y + 1.5f, c.x + 7.0f, c.y + 5.5f}, 2.0f, p.tertiary);
        break;
    case BalancedIcon::Battery: {
        // The tray battery: a body on its side, the terminal on the right, the charge from the left in
        // its color and the rest of the body faded (the headset's charge when known, else most of one).
        const float charge = headset_.battery >= 0 ? headset_.battery / 100.0f : 0.7f;
        DrawBatteryIcon(canvas_, p, c, 8.4f, charge, false, BatteryTintColor(settings_.appearance.trayBattery, charge));
        break;
    }
    }
}

D2D1_COLOR_F Panel::BatteryTintColor(BatteryTint tint, float charge) const {
    const Palette& p = P();
    return tint == BatteryTint::Theme ? p.primary : BatteryColor(charge, p.dark);
}

Panel::CardRow Panel::BatteryTintItem(uint32_t id, BatteryTint tint, std::function<void(Settings&, BatteryTint)> edit) {
    return ChoiceItem(id, T(Text::BatteryColor), {T(Text::BatteryByTheme), T(Text::BatteryByCharge)},
                      static_cast<int>(tint),
                      [this, edit = std::move(edit)](int index) {
                          Edit([edit, index](Settings& s) { edit(s, static_cast<BatteryTint>(index)); });
                      },
                      T(tint == BatteryTint::Theme ? Text::BatteryThemeHint : Text::BatteryChargeHint));
}

void Panel::DrawColorPicker() {
    const Palette& p = P();
    const SettingSpec* lightSpec =
        (pickerLightZone_ && features_)
            ? features_->FindSetting(static_cast<uint8_t>(0xAA + *pickerLightZone_))
            : nullptr;
    DrawHeader(T(lightSpec ? lightSpec->label : (pickerChat_ ? Text::ChatColor : Text::GameColor)));
    float y = BeginScroll(Page::ColorPicker, kHeaderHeight);
    const bool dark = palette_->dark;
    const AppearanceSettings& appearance = settings_.appearance;
    const uint32_t accent = appearance.windowsAccent ? WindowsAccentColor() : appearance.accent;

    // Preview of the scheme the colors produce, or the LED RGB color and hex when editing a headset light zone.
    D2D1_RECT_F card = Card(y, 96.0f);
    const Palette preview = MakePalette(accent, dark, appearance.chatAccent, appearance.contrast);
    if (pickerLightZone_) {
        const uint32_t rgb = headset_.lightColors[*pickerLightZone_];
        canvas_.FillCircle({60.0f, card.top + 48.0f}, 28.0f, D2D1::ColorF(rgb));
        canvas_.StrokeCircle({60.0f, card.top + 48.0f}, 28.0f, p.outlineVariant, 1.0f);
        canvas_.Text(HexColor(rgb), {108.0f, card.top, width_ - kInset, card.bottom}, TextStyle::BodyLarge, p.onSurface);
    } else {
        canvas_.FillCircle({60.0f, card.top + 48.0f}, 28.0f,
                           pickerChat_ ? ChatSwatch(accent, appearance.chatAccent, dark) : SeedSwatch(accent, dark));
        const D2D1_COLOR_F chips[] = {preview.primary, preview.primaryContainer, preview.secondaryContainer,
                                      preview.tertiary, preview.tertiaryContainer};
        for (int i = 0; i < 5; ++i) {
            const float left = 108.0f + i * 50.0f;
            canvas_.FillRound({left, card.top + 28.0f, left + 42.0f, card.top + 68.0f}, 12.0f, chips[i]);
        }
    }
    y = card.bottom + design::kGroupGap;

    // Hue and saturation sliders over OKLCH; the palette uses only these two. Tracks show each color as
    // the theme will use it, so for Chat the hues kept away from Game show as a flat stretch. A headset light uses
    // HSV at full brightness instead, so its sliders reach the pure colors and white that LEDs show best.
    const bool light = pickerLightZone_.has_value();
    const float maxChroma = light ? 1.0f : kMaxSeedChroma;
    auto colorOf = [light](float hueDegrees, float chroma) {
        return light ? LedColor(hueDegrees, chroma) : SeedFromHueChroma(hueDegrees, chroma);
    };
    auto shown = [this, accent, dark, light](float hueDegrees, float chroma) -> D2D1_COLOR_F {
        if (light) {
            return D2D1::ColorF(LedColor(hueDegrees, chroma));
        }
        return pickerChat_ ? ChatSwatch(accent, SeedFromHueChroma(hueDegrees, chroma), dark)
                           : HueChromaColor(hueDegrees, chroma, dark);
    };
    card = Card(y, 2.0f * 80.0f + 16.0f);
    const float left = 40.0f;
    const float right = width_ - 40.0f;
    auto slider = [&](float top, const wchar_t* label, const std::wstring& value, uint32_t id, float t,
                      const std::function<D2D1_COLOR_F(float)>& colorAt, const std::function<void(float)>& set) {
        canvas_.Text(label, {kInset, top + 8.0f, width_ - 110.0f, top + 32.0f}, TextStyle::BodyLarge, p.onSurface);
        canvas_.Text(value, {width_ - 110.0f, top + 8.0f, width_ - kInset, top + 32.0f}, TextStyle::LabelLarge,
                     p.onSurfaceVariant, TextAlign::Trailing);
        const float centerY = top + 54.0f;
        constexpr int kStops = 13;
        std::array<D2D1_COLOR_F, kStops> stops{};
        for (int i = 0; i < kStops; ++i) {
            stops[i] = colorAt(static_cast<float>(i) / (kStops - 1));
        }
        constexpr float kTrack = 16.0f;
        canvas_.FillRoundGradient({left, centerY - kTrack / 2.0f, right, centerY + kTrack / 2.0f}, kTrack / 2.0f,
                                  stops);
        // The handle stays within the rounded ends; a ring of the card color separates it from the track.
        const float travelLeft = left + kTrack / 2.0f;
        const float travelRight = right - kTrack / 2.0f;
        const float x = travelLeft + (travelRight - travelLeft) * t;
        const float grow =
            Animate(AnimKey(id, 0), pressedId_ == id ? 1.0f : (hotId_ == id ? 0.5f : 0.0f), design::kSpringFastEffects);
        canvas_.FillCircle({x, centerY}, 13.0f + 2.0f * grow, p.surfaceContainer);
        canvas_.FillCircle({x, centerY}, 10.0f + 2.0f * grow, colorAt(t));
        canvas_.StrokeCircle({x, centerY}, 10.0f + 2.0f * grow, Alpha(p.onSurface, 0.35f), 1.0f);
        Hit hit;
        hit.rect = {left - 12.0f, centerY - 20.0f, right + 12.0f, centerY + 20.0f};
        hit.id = id;
        hit.drag = [travelLeft, travelRight, set](float pointerX, float) {
            set(std::clamp((pointerX - travelLeft) / (travelRight - travelLeft), 0.0f, 1.0f));
        };
        AddHit(std::move(hit));
    };
    auto apply = [this, colorOf]() {
        const uint32_t rgb = colorOf(pickerHue_, pickerChroma_);
        hexInput_ = HexColor(rgb);
        SetPickedColor(rgb);
    };
    wchar_t hueText[16];
    swprintf_s(hueText, L"%.0f°", pickerHue_);
    slider(card.top + 8.0f, T(Text::Hue), hueText, kIdHueSlider, pickerHue_ / 360.0f,
           [shown, maxChroma](float t) { return shown(t * 360.0f, maxChroma); },
           [this, apply](float t) {
               pickerHue_ = t * 360.0f;
               apply();
           });
    slider(
        card.top + 88.0f, T(Text::Saturation),
        Percent(static_cast<int>(std::lround(pickerChroma_ / maxChroma * 100.0f))), kIdChromaSlider,
        pickerChroma_ / maxChroma, [this, shown, maxChroma](float t) { return shown(pickerHue_, t * maxChroma); },
        [this, apply, maxChroma](float t) {
            pickerChroma_ = t * maxChroma;
            apply();
        });
    y = card.bottom + design::kGroupGap;

    // HEX field: typing a complete code applies it.
    const D2D1_RECT_F field{kGutter, y, width_ - kGutter, y + kRowHeight};
    canvas_.FillRound(field, design::kRadiusGroup, Alpha(p.surfaceContainer, p.tileAlpha));
    canvas_.StrokeRound(Inset(field, 1.0f, 1.0f), design::kRadiusGroup - 1.0f, p.primary, 2.0f);
    canvas_.Text(L"HEX", {kInset, field.top, kInset + 52.0f, field.bottom}, TextStyle::LabelLarge, p.onSurfaceVariant);
    canvas_.Text(hexInput_, {kInset + 52.0f, field.top, width_ - kInset, field.bottom}, TextStyle::BodyLarge,
                 p.onSurface);
    const float caret = kInset + 52.0f + canvas_.Measure(hexInput_, TextStyle::BodyLarge) + 1.0f;
    canvas_.FillRect({caret, field.top + 14.0f, caret + 1.5f, field.bottom - 14.0f}, p.primary);
    y = PageHint(T(Text::HexHint), field.bottom + design::kSpace2);
    if (!pickerLightZone_) {
        y = PageHint(T(Text::ColorsHint), y);
    }
    EndScroll(Page::ColorPicker, kHeaderHeight, y);
}

void Panel::SetPickerSliders(uint32_t rgb) {
    if (pickerLightZone_) {
        LedHueSaturationOf(rgb, pickerHue_, pickerChroma_);
    } else {
        HueChromaOf(rgb, pickerHue_, pickerChroma_);
    }
}

void Panel::SetPickedColor(uint32_t rgb) {
    if (pickerLightZone_) {
        host_.OnLightColor(*pickerLightZone_, rgb);
        return;
    }
    const bool chat = pickerChat_;
    Edit([rgb, chat](Settings& s) {
        if (chat) {
            s.appearance.chatAccent = rgb;
        } else {
            s.appearance.windowsAccent = false;
            s.appearance.accent = rgb;
        }
    });
}

void Panel::DrawAudio() {
    DrawHeader(T(Text::AudioSection));
    float y = BeginSections(BeginScroll(Page::Audio, kHeaderHeight));

    y = SectionTitle(T(Text::Groups), y);
    std::vector<CardRow> groups{
        SwitchItem(kIdMediaGroup, T(Text::MediaGroupToggle), settings_.mediaGroup,
                   [this] { Edit([](Settings& s) { s.mediaGroup = !s.mediaGroup; }); }, T(Text::MediaGroupHint)),
        SwitchItem(kIdAuxGroup, T(Text::AuxGroupToggle), settings_.auxGroup,
                   [this] { Edit([](Settings& s) { s.auxGroup = !s.auxGroup; }); }, T(Text::AuxGroupHint)),
        SwitchItem(kIdDucking, T(Text::Ducking), settings_.ducking.enabled,
                   [this] { Edit([](Settings& s) { s.ducking.enabled = !s.ducking.enabled; }); }, T(Text::DuckingHint)),
    };
    // Only for a headset whose dial the app cannot read, or while it is on.
    if (dialUnread_ || settings_.balanceInApp) {
        groups.insert(groups.begin(),
                      SwitchItem(kIdBalanceInApp, T(Text::BalanceInApp), settings_.balanceInApp,
                                 [this] { Edit([](Settings& s) { s.balanceInApp = !s.balanceInApp; }); },
                                 T(Text::BalanceInAppHint)));
    }
    if (settings_.ducking.enabled) {
        const int amount = settings_.ducking.amount;
        groups.push_back(NumberItem(
            kIdDuckingAmount, T(Text::DuckingAmount), Percent(amount), amount > kDuckingMin, amount < kDuckingMax,
            [this] { Edit([](Settings& s) { s.ducking.amount = std::max(kDuckingMin, s.ducking.amount - 10); }); },
            [this] { Edit([](Settings& s) { s.ducking.amount = std::min(kDuckingMax, s.ducking.amount + 10); }); },
            [this](const std::wstring& text) {
                const int value = _wtoi(text.c_str());
                if (value <= 0) {
                    return false;
                }
                Edit([value](Settings& s) { s.ducking.amount = std::clamp(value, kDuckingMin, kDuckingMax); });
                return true;
            }));
    }
    y = DrawCard(y, groups) + design::kSectionGap;
    y = NextSection(y);
    y = DrawRoutingSettings(y) + design::kSectionGap - design::kGroupGap;

    y = NextSection(y);
    y = SectionTitle(T(Text::Equalizers), y);
    y = DrawCard(y, {
        SwitchItem(kIdEqFeature, T(Text::Equalizers), settings_.equalizer,
                   [this] { Edit([](Settings& s) { s.equalizer = !s.equalizer; }); }, T(Text::EqFeatureHint)),
    });
    EndScroll(Page::Audio, kHeaderHeight, EndSections(y));
}

void Panel::DrawHotkeys() {
    const Palette& p = P();
    DrawHeader(T(Text::Hotkeys));
    float y = BeginSections(BeginScroll(Page::Hotkeys, kHeaderHeight));
    static_assert(kIdMicAppDuck < kIdHotkeyRow, "The fixed IDs run into the hotkey rows");
    const Text labels[kHotkeyCount] = {
        Text::MoreGame,   Text::MoreChat,    Text::Balanced,   Text::MuteGame,    Text::MuteChat,
        Text::MuteMedia,  Text::MuteAux,     Text::NextOutput, Text::NextMicrophone, Text::StartScreensaver,
        Text::GameLouder, Text::GameQuieter, Text::ChatLouder, Text::ChatQuieter, Text::MediaLouder,
        Text::MediaQuieter, Text::AuxLouder, Text::AuxQuieter, Text::MicLouder,  Text::MicQuieter,
        Text::MicAppToggle};
    // Media and Aux only mean something while their group is in use, the next microphone and the app's sound while
    // the microphone is processed.
    auto shown = [this](int action) {
        switch (action) {
        case kHotkeyMuteMedia:
        case kHotkeyMediaLouder:
        case kHotkeyMediaQuieter: return settings_.MediaAvailable();
        case kHotkeyMuteAux:
        case kHotkeyAuxLouder:
        case kHotkeyAuxQuieter: return settings_.AuxAvailable();
        case kHotkeyNextMicrophone:
        case kHotkeyMicApp: return settings_.mic.enabled;
        }
        return true;
    };
    // A card of shortcuts and the hint below it: how to record while one of them records, a warning while one is
    // taken, idleHint otherwise.
    auto drawKeys = [&](std::initializer_list<int> actions, Text idleHint) {
        bool anyFailed = false;
        bool anyRecording = false;
        std::vector<CardRow> keys;
        for (const int action : actions) {
            if (!shown(action)) {
                continue;
            }
            const uint32_t id = kIdHotkeyRow + action;
            const bool recording = recording_ == action;
            const bool failed = !recording && hotkeyFailed_[action];
            anyFailed = anyFailed || failed;
            anyRecording = anyRecording || recording;
            keys.push_back({kRowHeight,
                            [this, &p, action, recording, failed, id, label = labels[action]](float top) {
                                std::wstring text;
                                if (recording) {
                                    text = heldModifiers_ ? ModifiersText(heldModifiers_) + L"…" : T(Text::PressKeys);
                                } else {
                                    text = hotkeys_[action].IsEmpty() ? T(Text::NotAssigned)
                                                                      : HotkeyText(hotkeys_[action]);
                                }
                                // The shortcut sits in a chip; while recording the chip fills.
                                const float chipWidth =
                                    canvas_.Measure(text, TextStyle::LabelLarge) + 2.0f * design::kSpace3;
                                const float chipTop = top + (kRowHeight - design::kControlHeight) / 2.0f;
                                const D2D1_RECT_F chip{width_ - kInset - chipWidth, chipTop, width_ - kInset,
                                                       chipTop + design::kControlHeight};
                                DrawRowLabel(T(label), {kInset, top, chip.left - design::kSpace3, top + kRowHeight},
                                             p.onSurface);
                                if (recording) {
                                    canvas_.FillRound(chip, design::kRadiusSmall, p.primaryContainer);
                                    canvas_.Text(text, chip, TextStyle::LabelLarge, p.onPrimaryContainer,
                                                 TextAlign::Center);
                                } else {
                                    canvas_.StrokeRound(Inset(chip, 0.5f, 0.5f), design::kRadiusSmall,
                                                        failed ? p.error : p.outlineVariant, 1.0f);
                                    const D2D1_COLOR_F color = failed                         ? p.error
                                                               : hotkeys_[action].IsEmpty() ? p.onSurfaceVariant
                                                                                            : p.onSurface;
                                    canvas_.Text(text, chip, TextStyle::LabelLarge, color, TextAlign::Center);
                                }
                                AddHit({TileRect(top, kRowHeight), id, [this, action] {
                                            if (recording_ == action) {
                                                StopRecording();
                                            } else {
                                                StartRecording(action);
                                            }
                                            Invalidate();
                                        }});
                            },
                            id});
        }
        y = DrawCard(y, keys) + design::kSpace2;
        const Text hint = anyRecording ? Text::HotkeyHintRecording : anyFailed ? Text::HotkeyTaken : idleHint;
        y = PageHint(T(hint), y, !anyRecording && anyFailed ? std::optional(p.error) : std::nullopt) +
            design::kSpace1;
    };
    y = SectionHeading(T(Text::SectionActions), y);
    drawKeys({kHotkeyTowardGame, kHotkeyTowardChat, kHotkeyCenter, kHotkeyMuteGame, kHotkeyMuteChat, kHotkeyMuteMedia,
              kHotkeyMuteAux, kHotkeyNextOutput, kHotkeyNextMicrophone, kHotkeyMicApp, kHotkeyScreensaver},
             Text::HotkeyHintIdle);

    // The balance on the mouse wheel while a modifier combination is held.
    const int choices = static_cast<int>(std::size(kWheelModifierChoices));
    const int wheel = static_cast<int>(std::find(std::begin(kWheelModifierChoices), std::end(kWheelModifierChoices),
                                                 settings_.wheelModifiers) -
                                       std::begin(kWheelModifierChoices)) %
                      choices;
    y = DrawCard(y, {
        DropdownItem(
            kIdWheelControl, T(Text::WheelControl), wheel, choices,
            [](int index) {
                const std::wstring keys = ModifiersText(kWheelModifierChoices[index]);
                return index == 0 ? std::wstring(T(Text::OptOff)) : keys.substr(0, keys.size() - 3);
            },
            [this](int index) { Edit([index](Settings& s) { s.wheelModifiers = kWheelModifierChoices[index]; }); },
            T(Text::WheelControlHint)),
    });

    // The volume of each group in use and of the microphone a step at a time, e.g. from the dials of a
    // Stream Deck + (issue #22).
    y = NextSection(y + design::kSectionGap);
    y = SectionTitle(T(Text::VolumeHotkeys), y);
    drawKeys({kHotkeyGameLouder, kHotkeyGameQuieter, kHotkeyChatLouder, kHotkeyChatQuieter, kHotkeyMediaLouder,
              kHotkeyMediaQuieter, kHotkeyAuxLouder, kHotkeyAuxQuieter, kHotkeyMicLouder, kHotkeyMicQuieter},
             Text::VolumeHotkeysHint);
    EndScroll(Page::Hotkeys, kHeaderHeight, EndSections(y));
}

void Panel::DrawNotifications() {
    DrawHeader(T(Text::Notifications));
    float y = BeginSections(BeginScroll(Page::Notifications, kHeaderHeight));

    // Popups: one switch for all, their corner, and a switch for each thing that shows one.
    std::vector<CardRow> popups{
        SwitchItem(kIdPopups, T(Text::ShowPopups), settings_.popups,
                   [this] { Edit([](Settings& s) { s.popups = !s.popups; }); }, T(Text::ShowPopupsHint)),
    };
    if (settings_.popups) {
        static constexpr Text kCorners[] = {Text::CornerTopRight, Text::CornerTopLeft, Text::CornerBottomRight,
                                            Text::CornerBottomLeft};
        popups.push_back(DropdownItem(
            kIdPopupCorner, T(Text::PopupCorner), static_cast<int>(settings_.popupCorner),
            static_cast<int>(std::size(kCorners)), [](int index) { return std::wstring(T(kCorners[index])); },
            [this](int index) { Edit([index](Settings& s) { s.popupCorner = static_cast<PopupCorner>(index); }); }));
        popups.push_back(SwitchItem(kIdShowPopup, T(Text::ShowPopup), settings_.showPopup,
                                    [this] { Edit([](Settings& s) { s.showPopup = !s.showPopup; }); }));
        // A ChatMix wheel on the headset itself; GameDACs and base stations have a knob that also sets the volume.
        if (features_ && !features_->volumeKnob) {
            popups.push_back(SwitchItem(kIdDialPopup, T(Text::DialPopup), settings_.dialPopup,
                                        [this] { Edit([](Settings& s) { s.dialPopup = !s.dialPopup; }); },
                                        T(Text::DialPopupHint)));
        }
        // Base stations with noise control (Nova Pro Wireless, Nova Elite).
        if (features_ && features_->FindSetting(kNoiseControlCommand)) {
            popups.push_back(SwitchItem(kIdNoisePopup, T(Text::NoisePopup), settings_.noisePopup,
                                        [this] { Edit([](Settings& s) { s.noisePopup = !s.noisePopup; }); },
                                        T(Text::NoisePopupHint)));
        }
        if (features_ && features_->volumeKnob) {
            popups.push_back(SwitchItem(kIdKnobPopup, T(Text::KnobPopup), settings_.knobPopup,
                                        [this] { Edit([](Settings& s) { s.knobPopup = !s.knobPopup; }); },
                                        T(Text::KnobPopupHint)));
            popups.push_back(SwitchItem(kIdVolumePopup, T(Text::VolumePopup), settings_.volumePopup,
                                        [this] { Edit([](Settings& s) { s.volumePopup = !s.volumePopup; }); },
                                        T(Text::VolumePopupHint)));
        }
    }
    y = SectionHeading(T(Text::SectionPopups), y);
    y = DrawCard(y, popups) + design::kGroupGap;

    // The base station screen shows the new mode too, where it has a display the app can draw on.
    if (features_ && features_->oled && features_->FindSetting(kNoiseControlCommand)) {
        y = DrawCard(y, {SwitchItem(kIdNoiseScreen, T(Text::NoiseScreen), settings_.noiseScreen,
                                    [this] { Edit([](Settings& s) { s.noiseScreen = !s.noiseScreen; }); },
                                    T(Text::NoiseScreenHint))}) +
            design::kGroupGap;
    }

    // Wired headsets report no battery, so the warning is not offered for them.
    if ((features_ && features_->batteryQuery) || headset_.battery >= 0) {
        std::vector<CardRow> battery{
            SwitchItem(kIdBatteryAlert, T(Text::BatteryAlert), settings_.battery.enabled,
                       [this] { Edit([](Settings& s) { s.battery.enabled = !s.battery.enabled; }); },
                       settings_.popups ? nullptr : T(Text::BatteryAlertHint)),
        };
        if (settings_.battery.enabled) {
            const int threshold = settings_.battery.threshold;
            battery.push_back(NumberItem(
                kIdBatteryThreshold, T(Text::BatteryThreshold), Percent(threshold), threshold > kBatteryMin,
                threshold < kBatteryMax,
                [this] {
                    Edit([](Settings& s) { s.battery.threshold = std::max(kBatteryMin, s.battery.threshold - 5); });
                },
                [this] {
                    Edit([](Settings& s) { s.battery.threshold = std::min(kBatteryMax, s.battery.threshold + 5); });
                },
                [this](const std::wstring& text) {
                    const int value = _wtoi(text.c_str());
                    if (value <= 0) {
                        return false;
                    }
                    Edit([value](Settings& s) { s.battery.threshold = std::clamp(value, kBatteryMin, kBatteryMax); });
                    return true;
                }));
        }
        y = SectionHeading(T(Text::Battery), NextSection(y));
        y = DrawCard(y, battery) + design::kGroupGap;
    }

    y = SectionHeading(L"SteelSeries GG", NextSection(y));
    y = DrawCard(y, {
                        SwitchItem(kIdWarnGg, T(Text::WarnGg), settings_.warnGg,
                                   [this] { Edit([](Settings& s) { s.warnGg = !s.warnGg; }); }),
                    });
    EndScroll(Page::Notifications, kHeaderHeight, EndSections(y));
}

void Panel::DrawProfiles() {
    const Palette& p = P();
    DrawHeader(T(Text::Profiles), nullptr, 104.0f);
    const float buttonTop = (kHeaderHeight - design::kButtonHeight) / 2.0f;
    TextButton(kIdAddProfile,
               {width_ - kGutter - 104.0f, buttonTop, width_ - kGutter, buttonTop + design::kButtonHeight}, kGlyphAdd,
               T(Text::Add), true, [this] { OpenAddApp(AddTarget::Profile); });
    float y = BeginScroll(Page::Profiles, kHeaderHeight);
    y = PageHint(T(Text::NoProfiles), y);
    std::vector<CardRow> rows;
    for (const auto& profile : settings_.profiles) {
        const uint32_t id = HashId(kKindProfile, profile.exe);
        rows.push_back({design::kTwoLineRowHeight,
                        [this, &p, &profile, id](float top) {
                            AppItem app{profile.exe, profile.path,
                                        profile.path.empty() ? profile.exe : host_.AppName(profile.path)};
                            const float iconTop = top + (design::kTwoLineRowHeight - 32.0f) / 2.0f;
                            DrawAppIcon(app, {kInset, iconTop, kInset + 32.0f, iconTop + 32.0f});
                            // What applies on the device in use.
                            const ProfileSound& sound = profile.SoundFor(settings_.outputDevice);
                            std::wstring summary;
                            if (profile.balance) {
                                summary = BalanceText(*profile.balance);
                            }
                            if (!sound.gameEq.empty()) {
                                summary += (summary.empty() ? L"" : L" · ") + sound.gameEq;
                            }
                            if (sound.headsetEq >= 0 && features_ &&
                                sound.headsetEq <= features_->equalizer.CustomIndex()) {
                                const int custom = features_->equalizer.CustomIndex();
                                summary += (summary.empty() ? L"" : L" · ") +
                                           std::wstring(sound.headsetEq == custom
                                                            ? T(Text::EqCustom)
                                                            : features_->equalizer.presets[sound.headsetEq].name);
                            }
                            const float textLeft = kInset + 32.0f + design::kSpace3;
                            const float textRight = TrailingIconCenter() - design::kSpace4;
                            canvas_.Text(app.name, {textLeft, top + 9.0f, textRight, top + 31.0f}, TextStyle::BodyLarge,
                                         p.onSurface);
                            canvas_.Text(summary.empty() ? T(Text::Unchanged) : summary,
                                         {textLeft, top + 31.0f, textRight, top + 50.0f}, TextStyle::BodySmall,
                                         p.onSurfaceVariant);
                            canvas_.Glyph(kGlyphChevronRight,
                                          {TrailingIconCenter(), top + design::kTwoLineRowHeight / 2.0f},
                                          design::kSmallIconSize, p.onSurfaceVariant);
                            AddHit({TileRect(top, design::kTwoLineRowHeight), id,
                                    [this, exe = profile.exe] { OpenProfile(exe); }});
                        },
                        id});
    }
    if (!rows.empty()) {
        y = DrawCard(y, rows);
    }
    EndScroll(Page::Profiles, kHeaderHeight, y);
}

void Panel::DrawProfileEdit() {
    const Palette& p = P();
    GameProfile* profile = EditedProfile();
    if (!profile) {
        DrawHeader(T(Text::Profiles));
        return;
    }
    const std::wstring name = profile->path.empty() ? profile->exe : host_.AppName(profile->path);
    DrawHeader(name.c_str(), _wcsicmp(name.c_str(), profile->exe.c_str()) == 0 ? nullptr : profile->exe.c_str());
    // In a wide window the balance and the removal take one column, the equalizers the other.
    const bool columns = SectionColumns() > 1;
    float y = BeginSections(BeginScroll(Page::ProfileEdit, kHeaderHeight), 2);
    const std::wstring exe = profile->exe;
    auto editProfile = [this, exe](std::function<void(GameProfile&)> change) {
        Edit([exe, change](Settings& s) {
            for (auto& item : s.profiles) {
                if (_wcsicmp(item.exe.c_str(), exe.c_str()) == 0) {
                    change(item);
                }
            }
        });
    };
    std::vector<CardRow> rows;

    // Balance: unchanged, then the positions from full Game to full Chat (the dial's, or 5% steps).
    const int grid = balanceDial_ ? kBalanceSteps : kCoarseSteps;
    const int balance = profile->balance ? GridIndex(*profile->balance, grid) + grid + 1 : 0;
    auto balanceAt = [grid](int index) {
        return index == 0 ? std::optional<int>() : std::optional<int>(BalanceAt(index - 1 - grid, grid));
    };
    rows.push_back(DropdownItem(
        kIdProfileBalance, T(Text::ProfileBalance), balance, 2 * grid + 2,
        [balanceAt](int index) {
            return index == 0 ? std::wstring(T(Text::Unchanged)) : BalanceText(*balanceAt(index));
        },
        [editProfile, balanceAt](int index) {
            editProfile([&](GameProfile& item) { item.balance = balanceAt(index); });
        }));

    CardRow remove{kRowHeight,
                   [this, &p, exe](float top) {
                       canvas_.Glyph(kGlyphDelete, {design::kLeadingIconCenter, top + kRowHeight / 2.0f},
                                     design::kIconSize - 2.0f, p.error);
                       canvas_.Text(T(Text::RemoveProfile),
                                    {design::kLeadingTextInset, top, width_ - kInset, top + kRowHeight},
                                    TextStyle::BodyLarge, p.error);
                       AddHit({TileRect(top, kRowHeight), kIdRemoveProfile, [this, exe] {
                                   Edit([exe](Settings& s) {
                                       std::erase_if(s.profiles, [&](const GameProfile& item) {
                                           return _wcsicmp(item.exe.c_str(), exe.c_str()) == 0;
                                       });
                                   });
                                   GoTo(Page::Profiles);
                               }});
                   },
                   kIdRemoveProfile};
    if (columns) {
        y = DrawCard(SectionHeading(T(Text::ProfileBalance), y), rows) + design::kGroupGap;
        rows.clear();
        y = DrawCard(y, {remove});
        y = SectionHeading(T(Text::Equalizers), NextSection(y));
    }

    // Devices the profile can keep equalizers of their own for: the one in use first, then the others seen, by name.
    auto nameOf = [this](const std::wstring& device) {
        if (device == settings_.outputDevice && !settings_.outputDeviceName.empty()) {
            return settings_.outputDeviceName;
        }
        const auto kept = settings_.otherOutputs.find(device);
        return kept != settings_.otherOutputs.end() && !kept->second.name.empty() ? kept->second.name : device;
    };
    std::vector<std::wstring> devices;
    for (const auto& [device, kept] : settings_.otherOutputs) {
        if (device != settings_.outputDevice) {
            devices.push_back(device);
        }
    }
    for (const auto& [device, sound] : profile->devices) {
        if (device != settings_.outputDevice && !settings_.otherOutputs.contains(device)) {
            devices.push_back(device);
        }
    }
    std::sort(devices.begin(), devices.end(), [&nameOf](const std::wstring& a, const std::wstring& b) {
        return _wcsicmp(nameOf(a).c_str(), nameOf(b).c_str()) < 0;
    });
    if (!settings_.outputDevice.empty()) {
        devices.insert(devices.begin(), settings_.outputDevice);
    }
    devices.insert(devices.begin(), L"");
    if (std::find(devices.begin(), devices.end(), profileDevice_) == devices.end()) {
        profileDevice_.clear();
    }
    const std::wstring device = profileDevice_;
    const bool own = profile->devices.contains(device);
    const ProfileSound& sound = profile->SoundFor(device);
    if (devices.size() > 1) {
        if (!rows.empty()) {
            y = DrawCard(y, rows) + design::kGroupGap;
            rows.clear();
        }
        const auto shown = std::find(devices.begin(), devices.end(), device);
        rows.push_back(DropdownItem(
            kIdProfileDevice, T(Text::ProfileDevice), static_cast<int>(shown - devices.begin()),
            static_cast<int>(devices.size()),
            [devices, nameOf](int i) { return i == 0 ? std::wstring(T(Text::AllDevices)) : nameOf(devices[i]); },
            [this, devices](int i) {
                profileDevice_ = devices[i];
                Invalidate();
            },
            T(device.empty() ? Text::ProfileAllDevicesHint : own ? Text::ProfileOwnHint : Text::ProfileInheritsHint),
            260.0f));
    }
    // Changes go to the shown device's settings; a device without its own starts from those for all devices.
    auto editSound = [editProfile, device](std::function<void(ProfileSound&)> change) {
        editProfile([device, change](GameProfile& item) {
            change(device.empty() ? item.sound : item.devices.try_emplace(device, item.sound).first->second);
        });
    };

    // An equalizer preset per channel, from every source and by name; each menu loads its channel's library.
    auto eqRow = [this, &p, editSound, path = profile->path, name](uint32_t id, Text label, EqChannel channel,
                                                                  const std::wstring& current,
                                                                  std::wstring ProfileSound::*field) {
        auto set = [editSound, field](const std::wstring& name) {
            editSound([&](ProfileSound& item) { item.*field = name; });
        };
        return CardRow{kRowHeight, [this, &p, id, label, channel, current, set, path, name](float top) {
                           const D2D1_RECT_F dropdown = DrawDropdown(
                               id, width_ - kInset, top + kRowHeight / 2.0f,
                               current.empty() ? std::wstring(T(Text::Unchanged)) : current, 200.0f,
                               [this, channel, current, set, path, name](const D2D1_RECT_F& anchor) {
                                   LoadEqLibrary(channel);
                                   std::vector<const NamedEq*> presets{nullptr};
                                   std::vector<MenuItem> items{{T(Text::Unchanged)}};
                                   // GG's presets for this game come first, above the whole library.
                                   if (channel == EqChannel::Game) {
                                       bool titled = false;
                                       for (const std::wstring& suggested : SuggestedEqPresets(path, name)) {
                                           const NamedEq* found = FindInEqLibrary(suggested);
                                           if (!found) {
                                               continue;
                                           }
                                           if (!titled) {
                                               items.push_back({T(Text::PresetsForGame), true});
                                               presets.push_back(nullptr);
                                               titled = true;
                                           }
                                           items.push_back({found->name});
                                           presets.push_back(found);
                                       }
                                   }
                                   for (MenuItem& item : EqLibraryMenu(presets)) {
                                       items.push_back(std::move(item));
                                   }
                                   std::vector<std::wstring> chosen;
                                   int selected = current.empty() ? 0 : -1;
                                   for (size_t i = 0; i < presets.size(); ++i) {
                                       chosen.push_back(presets[i] ? presets[i]->name : L"");
                                       if (presets[i] && selected < 0 &&
                                           _wcsicmp(presets[i]->name.c_str(), current.c_str()) == 0) {
                                           selected = static_cast<int>(i);
                                       }
                                   }
                                   OpenMenu(
                                       anchor, std::move(items), selected,
                                       [set, chosen = std::move(chosen)](int index) { set(chosen[index]); }, true);
                               });
                           DrawRowLabel(T(label), {kInset, top, dropdown.left - design::kSpace3, top + kRowHeight},
                                        p.onSurface);
                       }};
    };
    rows.push_back(eqRow(kIdProfileGameEq, Text::ProfileGameEq, EqChannel::Game, sound.gameEq, &ProfileSound::gameEq));
    rows.push_back(eqRow(kIdProfileChatEq, Text::ProfileChatEq, EqChannel::Chat, sound.chatEq, &ProfileSound::chatEq));
    if (routing_.mediaRouted || !sound.mediaEq.empty()) {
        rows.push_back(
            eqRow(kIdProfileMediaEq, Text::ProfileMediaEq, EqChannel::Media, sound.mediaEq, &ProfileSound::mediaEq));
    }
    if (routing_.auxRouted || !sound.auxEq.empty()) {
        rows.push_back(eqRow(kIdProfileAuxEq, Text::ProfileAuxEq, EqChannel::Aux, sound.auxEq, &ProfileSound::auxEq));
    }

    // The headset equalizer: for all devices the connected headset's presets, for a SteelSeries device its own;
    // other devices have none.
    const HeadsetFeatures* headset = features_;
    if (!device.empty()) {
        const DeviceModel* model = FindAudioModel(SteelSeriesProductOf(device));
        headset = model ? &FeaturesFor(model->family) : nullptr;
    }
    if (headset && headset->equalizer.bandsCommand && headset->equalizer.presetCommand) {
        // Unchanged, presets, custom. The features are static, so the dropdown may read them later.
        // A preset index set for another model may lie past this one's list.
        const EqualizerSpec* eq = &headset->equalizer;
        const int chosen = sound.headsetEq <= eq->CustomIndex() ? sound.headsetEq + 1 : 0;
        rows.push_back(DropdownItem(
            kIdProfileHeadsetEq, T(Text::ProfileHeadsetEq), chosen, eq->CustomIndex() + 2,
            [eq](int i) {
                return i == 0                      ? std::wstring(T(Text::Unchanged))
                       : i - 1 == eq->CustomIndex() ? std::wstring(T(Text::EqCustom))
                                                    : std::wstring(eq->presets[i - 1].name);
            },
            [editSound](int choice) { editSound([&](ProfileSound& item) { item.headsetEq = choice - 1; }); }));
    }
    if (own) {
        rows.push_back({kRowHeight,
                        [this, &p, editProfile, device](float top) {
                            canvas_.Glyph(kGlyphReset, {design::kLeadingIconCenter, top + kRowHeight / 2.0f},
                                          design::kIconSize - 2.0f, p.onSurfaceVariant);
                            canvas_.Text(T(Text::ProfileUseAllDevices),
                                         {design::kLeadingTextInset, top, width_ - kInset, top + kRowHeight},
                                         TextStyle::BodyLarge, p.onSurface);
                            AddHit({TileRect(top, kRowHeight), kIdProfileForget, [editProfile, device] {
                                        editProfile([&](GameProfile& item) { item.devices.erase(device); });
                                    }});
                        },
                        kIdProfileForget});
    }
    y = DrawCard(y, rows) + design::kGroupGap;
    if (!columns) {
        y = DrawCard(y, {remove});
    }
    EndScroll(Page::ProfileEdit, kHeaderHeight, EndSections(y));
}

}  // namespace ui

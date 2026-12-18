// The window form of the panel: a resizable top-level window with a Material 3 frame of its own. The rail at the left
// switches the tabs, the top bar holds the status and the window buttons, and the pages draw beside and below them.

#include <dwmapi.h>
#include <shellscalingapi.h>
#include <windowsx.h>

#include <algorithm>
#include <cmath>

#include "../app.h"
#include "panel.h"
#include "panel_internal.h"
#include "tray_flyout.h"

namespace ui {

using namespace detail;

namespace {

// The edge Windows keeps for resizing, in pixels at the window's scale.
int ResizeFrame(HWND window) {
    const UINT dpi = GetDpiForWindow(window);
    return GetSystemMetricsForDpi(SM_CXSIZEFRAME, dpi) + GetSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi);
}

// Workspace coordinates, which GetWindowPlacement uses, are offset from the screen's by the primary work area.
POINT WorkspaceOffset() {
    MONITORINFO primary{};
    primary.cbSize = sizeof(primary);
    GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY), &primary);
    return {primary.rcWork.left - primary.rcMonitor.left, primary.rcWork.top - primary.rcMonitor.top};
}

}  // namespace

PanelMode Panel::TrayMode() const {
    switch (settings_.window.trayOpens) {
    case TrayOpens::Panel: return PanelMode::Panel;
    case TrayOpens::Window: return PanelMode::Window;
    case TrayOpens::Last: break;
    }
    return settings_.window.lastMode;
}

void Panel::CreateMainWindow() {
    static bool registered = false;
    if (!registered) {
        WNDCLASSEXW windowClass{};
        windowClass.cbSize = sizeof(windowClass);
        windowClass.style = CS_DBLCLKS;
        windowClass.lpfnWndProc = WindowProc;
        windowClass.hInstance = instance_;
        windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        // The executable's first icon resource is the app's.
        windowClass.hIcon = LoadIconW(instance_, MAKEINTRESOURCEW(1));
        windowClass.lpszClassName = kMainWindowClass;
        RegisterClassExW(&windowClass);
        registered = true;
    }

    // The last normal place while it still lies on a monitor; otherwise centered on the tray's monitor.
    const WindowSettings& saved = settings_.window;
    const RECT normal{saved.left, saved.top, saved.right, saved.bottom};
    RECT screen = normal;
    const POINT offset = WorkspaceOffset();
    OffsetRect(&screen, offset.x, offset.y);
    const bool known = normal.right > normal.left && normal.bottom > normal.top &&
                       MonitorFromRect(&screen, MONITOR_DEFAULTTONULL) != nullptr;
    if (!known) {
        POINT anchor{};
        RECT icon{};
        if (TrayIconRect(trayWindow_, trayId_, icon)) {
            anchor = {(icon.left + icon.right) / 2, (icon.top + icon.bottom) / 2};
        } else {
            GetCursorPos(&anchor);
        }
        HMONITOR monitor = MonitorFromPoint(anchor, MONITOR_DEFAULTTONEAREST);
        MONITORINFO info{};
        info.cbSize = sizeof(info);
        GetMonitorInfoW(monitor, &info);
        UINT dpiX = 96;
        UINT dpiY = 96;
        GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
        if (dpiOverride_) {
            dpiX = dpiOverride_;
        }
        const RECT& work = info.rcWork;
        const float scale = dpiX / 96.0f;
        const LONG width =
            std::min<LONG>(std::lround(design::kWindowWidth * scale), (work.right - work.left) * 9 / 10);
        const LONG height =
            std::min<LONG>(std::lround(design::kWindowHeight * scale), (work.bottom - work.top) * 9 / 10);
        screen.left = work.left + (work.right - work.left - width) / 2;
        screen.top = work.top + (work.bottom - work.top - height) / 2;
        screen.right = screen.left + width;
        screen.bottom = screen.top + height;
    }
    // Without WS_SYSMENU: over a frame extended into the whole client area, as Mica needs, Windows would draw its
    // own caption buttons beside the window's.
    constexpr DWORD kStyle = WS_OVERLAPPEDWINDOW & ~WS_SYSMENU;
    CreateWindowExW(WS_EX_APPWINDOW, kMainWindowClass, kAppName, kStyle, screen.left, screen.top,
                    screen.right - screen.left, screen.bottom - screen.top, nullptr, nullptr, instance_, this);
    if (!window_) {
        return;
    }
    UpdateWindowDpi();
    ApplyWindowTheme();
    // The frame Windows would draw gives way to the window's own from the first frame on.
    SetWindowPos(window_, nullptr, 0, 0, 0, 0,
                 SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    canvas_.Attach(window_, dpi_);
    UpdateLayout();
    meters_ = {};
    SetTimer(window_, kMeterTimer, kMeterIntervalMs, nullptr);
    if (known) {
        WINDOWPLACEMENT placement{};
        placement.length = sizeof(placement);
        placement.rcNormalPosition = normal;
        placement.showCmd = saved.maximized ? SW_SHOWMAXIMIZED : SW_SHOWNORMAL;
        SetWindowPlacement(window_, &placement);
    } else {
        ShowWindow(window_, SW_SHOW);
    }
    SetForegroundWindow(window_);
}

void Panel::UpdateWindowDpi() {
    const float monitorDpi = static_cast<float>(dpiOverride_ ? dpiOverride_ : GetDpiForWindow(window_));
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    GetMonitorInfoW(MonitorFromWindow(window_, MONITOR_DEFAULTTONEAREST), &info);
    const float workWidth = (info.rcWork.right - info.rcWork.left) * 96.0f / monitorDpi;
    const float workHeight = (info.rcWork.bottom - info.rcWork.top) * 96.0f / monitorDpi;
    // A work area below the minimum size gets a uniformly smaller layout, as the panel does on short screens.
    const float fit =
        std::min({1.0f, workWidth / design::kWindowMinWidth, workHeight / design::kWindowMinHeight});
    dpi_ = monitorDpi * fit;
}

void Panel::UpdateLayout() {
    if (mode_ == PanelMode::Panel || !window_) {
        clientWidth_ = width_ = design::kPanelWidth;
        clientHeight_ = height_ = design::kPanelHeight;
        contentOrigin_ = {};
        clickOrigin_ = {};
        return;
    }
    RECT client{};
    GetClientRect(window_, &client);
    clientWidth_ = client.right * 96.0f / dpi_;
    clientHeight_ = client.bottom * 96.0f / dpi_;
    contentOrigin_ = {design::kRailWidth, design::kTopBarHeight};
    clickOrigin_ = contentOrigin_;
    width_ = std::max(0.0f, clientWidth_ - design::kRailWidth);
    height_ = std::max(0.0f, clientHeight_ - design::kTopBarHeight);
}

LRESULT Panel::HitTestFrame(LPARAM screenPoint) {
    POINT point{GET_X_LPARAM(screenPoint), GET_Y_LPARAM(screenPoint)};
    ScreenToClient(window_, &point);
    RECT client{};
    GetClientRect(window_, &client);
    if (!IsZoomed(window_)) {
        const int frame = ResizeFrame(window_);
        const bool left = point.x < frame;
        const bool right = point.x >= client.right - frame;
        const bool top = point.y < frame;
        const bool bottom = point.y >= client.bottom - frame;
        if (top) {
            return left ? HTTOPLEFT : right ? HTTOPRIGHT : HTTOP;
        }
        if (bottom) {
            return left ? HTBOTTOMLEFT : right ? HTBOTTOMRIGHT : HTBOTTOM;
        }
        if (left) {
            return HTLEFT;
        }
        if (right) {
            return HTRIGHT;
        }
    }
    const float x = point.x * 96.0f / dpi_;
    const float y = point.y * 96.0f / dpi_;
    // Windows 11 shows its snap layouts over a button that answers as the maximize button.
    if (Contains(maximizeRect_, x, y)) {
        return HTMAXBUTTON;
    }
    // The rail and the top bar move the window wherever nothing there takes the click.
    const bool chrome = x < design::kRailWidth || y < design::kTopBarHeight;
    if (chrome && !HitAt(x, y, false)) {
        return HTCAPTION;
    }
    return HTCLIENT;
}

void Panel::SavePlacement() {
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    if (!window_ || !GetWindowPlacement(window_, &placement)) {
        return;
    }
    const RECT normal = placement.rcNormalPosition;
    // A minimized window keeps whether it comes back maximized.
    const bool maximized = placement.showCmd == SW_SHOWMAXIMIZED ||
                           (placement.showCmd == SW_SHOWMINIMIZED && (placement.flags & WPF_RESTORETOMAXIMIZED));
    const WindowSettings& saved = settings_.window;
    if (saved.left == normal.left && saved.top == normal.top && saved.right == normal.right &&
        saved.bottom == normal.bottom && saved.maximized == maximized) {
        return;
    }
    Edit([normal, maximized](Settings& s) {
        s.window.left = normal.left;
        s.window.top = normal.top;
        s.window.right = normal.right;
        s.window.bottom = normal.bottom;
        s.window.maximized = maximized;
    });
}

void Panel::ToggleMaximize() {
    ShowWindow(window_, IsZoomed(window_) ? SW_RESTORE : SW_MAXIMIZE);
}

void Panel::DrawRail() {
    const Palette& p = P();
    const float center = design::kRailWidth / 2.0f;
    // The app's live mark heads the rail, level with the status in the top bar.
    markBatteryShown_ = DrawHeaderMark({center, design::kTopBarHeight / 2.0f});

    // Material 3 Expressive navigation rail: icons with their labels below; the active indicator springs open.
    constexpr float kItemPitch = 64.0f;
    constexpr float kIndicatorHeight = 32.0f;
    constexpr float kIndicatorHalf = 28.0f;
    const Page current = TabOf(page_);
    float top = design::kTopBarHeight + design::kSpace3;
    for (const NavDestination& destination : NavDestinations()) {
        const uint32_t id = kIdNavigation + static_cast<uint32_t>(destination.page);
        const bool active = destination.page == current;
        const float open = Animate(AnimKey(id, 0), active ? 1.0f : 0.0f, design::kSpringFastSpatial);
        const float fill = Animate(AnimKey(id, kSelectChannel), active ? 1.0f : 0.0f, design::kSpringDefaultEffects);
        const float half = 16.0f + 12.0f * std::max(0.0f, open);
        if (fill > 0.01f) {
            canvas_.FillRound({center - half, top, center + half, top + kIndicatorHeight}, kIndicatorHeight / 2.0f,
                              Alpha(p.secondaryContainer, fill));
        }
        StateLayer(id, {center - kIndicatorHalf, top, center + kIndicatorHalf, top + kIndicatorHeight},
                   kIndicatorHeight / 2.0f, p.onSurface);
        canvas_.Glyph(destination.glyph, {center, top + kIndicatorHeight / 2.0f}, design::kIconSize - 2.0f,
                      Mix(p.onSurfaceVariant, p.onSecondaryContainer, fill));
        if (destination.page == Page::Settings && update_.state == UpdateView::State::Available) {
            canvas_.FillCircle({center + 12.0f, top + 7.0f}, 4.0f, p.error);
        }
        canvas_.Text(T(destination.label),
                     {0.0f, top + kIndicatorHeight + 4.0f, design::kRailWidth, top + kIndicatorHeight + 20.0f},
                     TextStyle::LabelMedium, Mix(p.onSurfaceVariant, p.onSurface, fill), TextAlign::Center);
        AddHit({{0.0f, top, design::kRailWidth, top + kItemPitch - design::kSpace2}, id,
                [this, page = destination.page] { GoTo(page); }});
        top += kItemPitch;
    }

    // Back to the panel: an item of the rail like the tabs, at its bottom.
    const float dock = clientHeight_ - design::kSpace4 - (kItemPitch - design::kSpace2);
    StateLayer(kIdDockPanel, {center - kIndicatorHalf, dock, center + kIndicatorHalf, dock + kIndicatorHeight},
               kIndicatorHeight / 2.0f, p.onSurface);
    canvas_.Glyph(kGlyphDockPanel, {center, dock + kIndicatorHeight / 2.0f}, design::kIconSize - 2.0f,
                  p.onSurfaceVariant);
    canvas_.Text(T(Text::OpenPanel),
                 {0.0f, dock + kIndicatorHeight + 4.0f, design::kRailWidth, dock + kIndicatorHeight + 20.0f},
                 TextStyle::LabelMedium, p.onSurfaceVariant, TextAlign::Center);
    AddHit({{0.0f, dock, design::kRailWidth, dock + kItemPitch - design::kSpace2}, kIdDockPanel,
            [this] { PostMessageW(window_, WM_APP_SWITCH_MODE, static_cast<WPARAM>(PanelMode::Panel), 0); }});
    Tooltip(kIdDockPanel, T(Text::TipDockPanel));
}

void Panel::DrawTopBar() {
    const Palette& p = P();
    constexpr float kButtonPitch = 44.0f;  // Between the centers of the window buttons.
    constexpr float kChromeGlyph = 12.0f;  // Segoe's window glyphs are drawn for small sizes.
    const float half = design::kIconButtonSize / 2.0f;
    const float closeX = clientWidth_ - design::kSpace2 - half;
    const float maximizeX = closeX - kButtonPitch;
    const float minimizeX = maximizeX - kButtonPitch;

    // The status as it heads the panel's Mixer tab, aligned with the page titles; the mark heads the rail. The
    // window buttons stand level with the app's name.
    const float top = companion_.name.empty() ? (design::kTopBarHeight - kHeaderHeight) / 2.0f : 0.0f;
    const float middle = top + 19.0f;
    DrawMixerHeader(design::kRailWidth + kInset, minimizeX - half - design::kSpace3, top, false);

    const D2D1_COLOR_F glyph = windowActive_ ? p.onSurface : p.onSurfaceVariant;
    auto button = [&](uint32_t id, float x, wchar_t symbol, D2D1_COLOR_F color, std::function<void()> click) {
        const D2D1_RECT_F rect{x - half, middle - half, x + half, middle + half};
        StateLayer(id, rect, half, color);
        canvas_.Glyph(symbol, {x, middle}, kChromeGlyph, color);
        AddHit({rect, id, std::move(click)});
        return rect;
    };
    button(kIdWinMinimize, minimizeX, kGlyphChromeMinimize, glyph, [this] { ShowWindow(window_, SW_MINIMIZE); });
    Tooltip(kIdWinMinimize, T(Text::TipMinimize));
    const bool zoomed = IsZoomed(window_) != FALSE;
    maximizeRect_ = button(kIdWinMaximize, maximizeX, zoomed ? kGlyphChromeRestore : kGlyphChromeMaximize, glyph,
                           [this] { ToggleMaximize(); });
    Tooltip(kIdWinMaximize, T(zoomed ? Text::TipRestore : Text::TipMaximize));
    // Close takes the error color under the pointer, as window close buttons do.
    const bool closeHot = hotId_ == kIdWinClose;
    if (closeHot) {
        canvas_.FillCircle({closeX, middle}, half, p.error);
    }
    button(kIdWinClose, closeX, kGlyphChromeClose, closeHot ? p.surface : glyph,
           [this] { PostMessageW(window_, WM_CLOSE, 0, 0); });
    Tooltip(kIdWinClose, T(Text::TipClose));
}

}  // namespace ui

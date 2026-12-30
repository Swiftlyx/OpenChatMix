#pragma once

#include <windows.h>

#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "chatmix_device.h"

// GameDAC / base station OLED, 128 pixels wide and 64 or 48 tall (OledSpec in headset.h).
// - Regions, as documented by ggoled (github.com/JerwuQu/ggoled): feature report [id] 93 [x] [y] [width <= 64]
//   [height, multiple of 8] followed by column-major pixels; output report [id] 95 hands the display back to the
//   device's own interface.
// - Frames, as SteelSeries GG draws on the Arctis Pro Wireless in the captures of issue #30: feature report D2 00
//   followed by the whole picture, eight rows at a time from the top, a byte per column with its top pixel in the
//   lowest bit; output report D0 hands the display back. GG fills the upper 48 of the display's 64 rows.

constexpr int kOledWidth = 128;
constexpr int kOledMaxHeight = 64;

// Where an icon sits over the animation.
enum class OledCorner : uint8_t { TopLeft, TopRight, BottomLeft, BottomRight };
// How an icon over the animation blinks.
enum class OledBlink : uint8_t { None, Slow, Fast };

// One frame, one byte per pixel (0 off, 1 on), row-major.
struct OledBitmap {
    std::array<uint8_t, kOledWidth * kOledMaxHeight> pixels{};
    int height = kOledMaxHeight;  // Rows of the display it is for; those below them stay off.

    void Clear() { pixels.fill(0); }
    bool Get(int x, int y) const { return pixels[y * kOledWidth + x] != 0; }
    // Ignores coordinates outside the screen.
    void Set(int x, int y, bool on = true) {
        if (x >= 0 && x < kOledWidth && y >= 0 && y < height) {
            pixels[y * kOledWidth + x] = on ? 1 : 0;
        }
    }
    // Puts a picture of another height in the middle; what is taller than this display is cut off above and below.
    void Place(const OledBitmap& other) {
        const int top = (height - other.height) / 2;
        for (int y = 0; y < other.height; ++y) {
            for (int x = 0; x < kOledWidth; ++x) {
                Set(x, top + y, other.Get(x, y));
            }
        }
    }
    bool operator==(const OledBitmap&) const = default;
};

class IdleAnimation {
public:
    virtual ~IdleAnimation() = default;
    // Runs on the display thread (COM MTA) before the first frame, for a display of that many rows; may take a
    // while, e.g. to decode a GIF, and should return early once cancel is set.
    virtual bool Load(const std::atomic<bool>& cancel, int height) {
        (void)cancel;
        (void)height;
        return true;
    }
    // Draws the frame elapsedMs after the animation started, as tall as frame.height; returns the milliseconds
    // until the next frame is due.
    virtual DWORD Render(ULONGLONG elapsedMs, OledBitmap& frame) = 0;
    // Whether it still looks right with pictures further apart than it asks for. A base station that takes only whole
    // pictures then gets them slowly enough for its knob and buttons to work.
    virtual bool CanSlowDown() const { return false; }
};

// Plays an animation on the display from its own thread and its own HID handle, so drawing never
// blocks the ChatMix commands of the main thread.
class OledDisplay {
public:
    OledDisplay() = default;
    ~OledDisplay();
    OledDisplay(const OledDisplay&) = delete;
    OledDisplay& operator=(const OledDisplay&) = delete;

    bool Open(const DisplayCollection& collection);
    // Returns the display to the device and stops the thread.
    void Close();
    bool IsOpen() const { return thread_ != nullptr; }

    // Starts drawing the animation, replacing the current one. After Pause() or with another
    // animation it starts again at elapsed time 0.
    void Play(std::shared_ptr<IdleAnimation> animation);
    // Returns the display to the device and waits until it shows its own interface again, so commands
    // sent right after appear on it; Play() resumes. Does not wait for a display that takes whole pictures.
    void Pause();
    bool IsPlaying() const { return playing_.load(); }
    // Stops drawing but keeps the display, so what another app (SteelSeries GG) draws meanwhile stays
    // whole; drawing resumes with a complete frame. Pause() still gives the display back.
    void Hold(bool hold);
    // Starts holding from any thread: drawing stops before its next report, even within a frame. Hold()
    // decides afterwards when it ends.
    void HoldNow() { holding_ = true; }
    // Shows the Bluetooth icon over the animation in a corner, steady or blinking. Like a still image it moves by a
    // pixel every half minute, so it does not burn in.
    void SetBluetoothIcon(bool shown, OledBlink blink, OledCorner corner);
    // Shows an add-on's screen over the screensaver, or instead of the device's own screen, until it is replaced
    // or cleared with null; what was there before comes back after it. GG holds do not apply to it.
    void SetOverlay(std::shared_ptr<IdleAnimation> overlay);

private:
    static DWORD WINAPI ThreadProc(void* self);
    void Run();
    // interrupted: a hold began before the frame was sent whole.
    bool Draw(const OledBitmap& frame, const OledBitmap* shown, bool& interrupted);
    bool SendRegion(const OledBitmap& frame, int x, int y, int width, int height);
    bool SendFrame(const OledBitmap& frame);
    bool Send(std::vector<uint8_t>& report);
    bool ReturnToDevice();
    // The milliseconds a display that takes whole pictures still needs before the hand-back, or before the first
    // picture after one; 0 for the others.
    DWORD HandBackPause() const;
    // Draws the icon of badge_ into the frame; returns the milliseconds until it changes.
    static DWORD DrawBadge(OledBitmap& frame, uint8_t badge, ULONGLONG now);

    HANDLE handle_ = INVALID_HANDLE_VALUE;
    USHORT featureLength_ = 0;
    USHORT outputLength_ = 0;
    uint8_t reportId_ = 0;
    OledSpec spec_;
    HANDLE thread_ = nullptr;
    HANDLE wake_ = nullptr;      // Auto-reset: a request changed.
    HANDLE released_ = nullptr;  // Manual-reset: the device shows its own interface.
    std::atomic<bool> stop_{false};
    std::atomic<bool> playing_{false};
    std::atomic<bool> holding_{false};
    std::atomic<uint8_t> badge_{0};  // 0 none; otherwise bit 0 shown, bits 2-3 the corner, bits 4-5 the blink.
    std::atomic<bool> overlaid_{false};
    SRWLOCK lock_ = SRWLOCK_INIT;
    std::shared_ptr<IdleAnimation> requested_;
    std::shared_ptr<IdleAnimation> overlay_;  // Under lock_.
    // Reports since the display was taken over, logged when it goes back to the device. Display thread only.
    struct SendStats {
        ULONGLONG since = 0;
        int reports = 0;
        int retries = 0;
        ULONGLONG slowestMs = 0;
        int logged = 0;  // Failed or slow reports logged one by one.
    };
    SendStats stats_;
    // The last picture or hand-back of a display that takes whole pictures. Kept from one thread to the next, as the
    // display may be closed and opened again at once.
    ULONGLONG lastExchangeTick_ = 0;
};

#pragma once

#include <windows.h>

#include <atomic>
#include <memory>
#include <string>
#include <vector>

#include "peak_limiter.h"

// How an app's sound joins the microphone.
struct AppSoundMix {
    float level = 0.5f;     // As the others hear it; 1 is the app's own loudness, more is louder.
    bool duck = false;      // Quieter while the microphone hears speech.
    float appLevel = 1.0f;  // The volume the app plays at, which the capture hears; made up for.

    bool operator==(const AppSoundMix&) const = default;
};

// The sound of one app for the microphone chain: hears the app's processes as they come and go (process loopback,
// Windows 10 2004 and later) on a thread of its own and mixes them, as mono, into the chain's blocks.
class AppSound {
public:
    AppSound();
    ~AppSound();
    AppSound(const AppSound&) = delete;
    AppSound& operator=(const AppSound&) = delete;

    // Posts message to window when IsUnavailable() changes.
    void Start(const std::wstring& exe, HWND window, UINT message);
    void Stop();
    bool IsRunning() const { return thread_ != nullptr; }
    const std::wstring& Exe() const { return exe_; }
    void SetMix(const AppSoundMix& mix);
    // The app runs, but Windows does not let its sound be captured.
    bool IsUnavailable() const { return unavailable_; }

    // Audio thread of the chain: adds the app's next count samples at MicProcessor::kRate to the microphone's, whose
    // level decides on ducking. Adds nothing while the app plays nothing.
    void AddTo(float* block, size_t count);

private:
    struct Source;

    static DWORD WINAPI ThreadProc(void* self);
    void Run();
    void Refresh(ULONGLONG now);
    void SetUnavailable(bool unavailable);
    float NextGain(float micRms);

    std::wstring exe_;
    HWND window_ = nullptr;
    UINT message_ = 0;
    HANDLE thread_ = nullptr;
    HANDLE stop_ = nullptr;
    std::atomic<bool> unavailable_{false};
    std::atomic<bool> active_{false};
    std::atomic<float> level_{0.5f};
    std::atomic<bool> duck_{false};
    std::atomic<float> appLevel_{1.0f};

    SRWLOCK lock_ = SRWLOCK_INIT;
    std::vector<std::unique_ptr<Source>> sources_;  // Changed by the capture thread under lock_.
    // Capture thread only.
    ULONGLONG nextRefresh_ = 0;
    ULONGLONG retryAt_ = 0;  // After a failed capture.
    // Audio thread only.
    std::vector<float> mixed_;
    std::vector<float> scratch_;
    float gain_ = 0.0f;
    float duckGain_ = 1.0f;
    int speechHold_ = 0;     // Blocks the app stays quieter after the last speech.
    float makeUp_ = 1.0f;    // Makes up for appLevel_.
    int makeUpDelay_ = 0;    // Blocks until makeUp_ may rise.
    PeakLimiter limiter_;    // A raised level would distort loud sound.
};

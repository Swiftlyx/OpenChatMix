#include "app_sound.h"

#include <audioclient.h>
#include <avrt.h>
#include <wrl/client.h>

#include <algorithm>
#include <cmath>

#include "app_info.h"
#include "drift_queue.h"
#include "eq_processor.h"
#include "log.h"
#include "mic_dsp.h"
#include "process_loopback.h"

using Microsoft::WRL::ComPtr;

static_assert(kLoopbackRate == MicProcessor::kRate, "The app's sound joins the blocks without resampling");

namespace {

constexpr REFERENCE_TIME kCaptureBuffer = 2000000;  // 200 ms in 100 ns units: room while another capture opens.
constexpr DWORD kPollMs = 5;                        // Loopback delivers whole 10 ms engine periods.
constexpr ULONGLONG kRefreshMs = 1000;              // How often the app's processes are looked up.
constexpr ULONGLONG kRetryMs = 10000;               // After a process could not be captured.
constexpr size_t kMaxProcesses = 8;                 // Each process heard takes a capture of its own.
constexpr double kLatencyTarget = kLoopbackRate * 30 / 1000.0;  // Kept between the capture and the blocks.
constexpr double kStallLimit = kLoopbackRate * 120 / 1000.0;

constexpr float kSpeechRms = 0.0056f;  // -45 dBFS, above what noise suppression leaves of a quiet room.
constexpr int kSpeechHoldBlocks = 60;  // 600 ms, so the app does not come back between words.
constexpr float kDuckGain = 0.25f;     // -12 dB.
constexpr float kDuckRate = 0.4f;      // Of the way per block: quick to duck, slow to come back.
constexpr float kUnduckRate = 0.04f;
constexpr float kLowestAppLevel = 0.01f;
constexpr int kMakeUpDelayBlocks = 12;  // Longer than sound takes from the app to the blocks.
constexpr float kMakeUpRate = 0.2f;

}  // namespace

// The capture of one process and what it started.
struct AppSound::Source {
    DWORD process = 0;
    ComPtr<IAudioClient> client;
    ComPtr<IAudioCaptureClient> capture;
    bool lost = false;                                          // Capture thread only.
    DriftQueue queue{1, kLoopbackRate, kLoopbackRate};          // Under lock_.
    bool playing = false;                                       // Under lock_; false until enough is queued.
};

AppSound::AppSound() : limiter_(kLoopbackRate, EqProcessor::kSoftLimitKnee) {}

AppSound::~AppSound() {
    Stop();
}

void AppSound::Start(const std::wstring& exe, HWND window, UINT message) {
    Stop();
    if (exe.empty()) {
        return;
    }
    exe_ = exe;
    window_ = window;
    message_ = message;
    nextRefresh_ = retryAt_ = 0;
    stop_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    thread_ = stop_ ? CreateThread(nullptr, 0, ThreadProc, this, 0, nullptr) : nullptr;
    if (!thread_) {
        Stop();
        return;
    }
    active_ = true;
}

void AppSound::Stop() {
    active_ = false;
    if (thread_) {
        SetEvent(stop_);
        WaitForSingleObject(thread_, INFINITE);
        CloseHandle(thread_);
        thread_ = nullptr;
    }
    if (stop_) {
        CloseHandle(stop_);
        stop_ = nullptr;
    }
    exe_.clear();
    unavailable_ = false;
}

void AppSound::SetMix(const AppSoundMix& mix) {
    level_ = std::max(mix.level, 0.0f);
    duck_ = mix.duck;
    appLevel_ = std::clamp(mix.appLevel, 0.0f, 1.0f);
}

void AppSound::SetUnavailable(bool unavailable) {
    if (unavailable_.exchange(unavailable) != unavailable) {
        PostMessageW(window_, message_, 0, 0);
    }
}

DWORD WINAPI AppSound::ThreadProc(void* self) {
    auto* sound = static_cast<AppSound*>(self);
    const HRESULT apartment = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    // Shares lock_ with the chain's audio thread, so it must not be kept waiting while it holds the lock.
    DWORD taskIndex = 0;
    HANDLE mmcss = AvSetMmThreadCharacteristicsW(L"Audio", &taskIndex);
    sound->Run();
    if (mmcss) {
        AvRevertMmThreadCharacteristics(mmcss);
    }
    if (SUCCEEDED(apartment)) {
        CoUninitialize();
    }
    return 0;
}

void AppSound::Run() {
    std::vector<float> mono;
    do {
        const ULONGLONG now = GetTickCount64();
        if (now >= nextRefresh_) {
            nextRefresh_ = now + kRefreshMs;
            Refresh(now);
        }
        for (const std::unique_ptr<Source>& source : sources_) {
            UINT32 packet = 0;
            HRESULT hr = S_OK;
            while (!source->lost && SUCCEEDED(hr = source->capture->GetNextPacketSize(&packet)) && packet > 0) {
                BYTE* data = nullptr;
                UINT32 frames = 0;
                DWORD flags = 0;
                if (FAILED(hr = source->capture->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) {
                    break;
                }
                mono.assign(frames, 0.0f);
                if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT)) {
                    const auto* samples = reinterpret_cast<const float*>(data);
                    for (UINT32 frame = 0; frame < frames; ++frame) {
                        for (int channel = 0; channel < kLoopbackChannels; ++channel) {
                            mono[frame] += samples[frame * kLoopbackChannels + channel] / kLoopbackChannels;
                        }
                    }
                }
                source->capture->ReleaseBuffer(frames);
                AcquireSRWLockExclusive(&lock_);
                source->queue.Push(mono.data(), frames, 1);
                ReleaseSRWLockExclusive(&lock_);
            }
            source->lost = source->lost || FAILED(hr);
        }
    } while (WaitForSingleObject(stop_, kPollMs) == WAIT_TIMEOUT);

    std::vector<std::unique_ptr<Source>> ended;
    AcquireSRWLockExclusive(&lock_);
    ended.swap(sources_);
    ReleaseSRWLockExclusive(&lock_);
    for (const std::unique_ptr<Source>& source : ended) {
        source->client->Stop();
    }
}

// Follows the app's processes: drops the captures of those that ended and opens one for each new root.
void AppSound::Refresh(ULONGLONG now) {
    std::vector<DWORD> processes = RootProcesses(exe_);
    if (processes.size() > kMaxProcesses) {
        processes.resize(kMaxProcesses);
    }
    std::vector<std::unique_ptr<Source>> ended;
    AcquireSRWLockExclusive(&lock_);
    for (auto it = sources_.begin(); it != sources_.end();) {
        if ((*it)->lost || std::find(processes.begin(), processes.end(), (*it)->process) == processes.end()) {
            ended.push_back(std::move(*it));
            it = sources_.erase(it);
        } else {
            ++it;
        }
    }
    ReleaseSRWLockExclusive(&lock_);
    for (const std::unique_ptr<Source>& source : ended) {
        source->client->Stop();
        Log("app sound: capture of process %lu ended", source->process);
    }
    if (now < retryAt_) {
        return;
    }
    bool failed = false;
    for (const DWORD process : processes) {
        if (std::any_of(sources_.begin(), sources_.end(),
                        [process](const std::unique_ptr<Source>& source) { return source->process == process; })) {
            continue;
        }
        auto source = std::make_unique<Source>();
        source->process = process;
        HRESULT hr = OpenProcessLoopback(process, kCaptureBuffer, stop_, source->client);
        if (SUCCEEDED(hr)) {
            hr = source->client->GetService(IID_PPV_ARGS(&source->capture));
        }
        if (SUCCEEDED(hr)) {
            hr = source->client->Start();
        }
        if (WaitForSingleObject(stop_, 0) == WAIT_OBJECT_0) {
            return;
        }
        if (FAILED(hr)) {
            Log("app sound: process %lu cannot be captured, hr 0x%08lx", process, static_cast<unsigned long>(hr));
            failed = true;
            continue;
        }
        Log("app sound: capturing process %lu", process);
        AcquireSRWLockExclusive(&lock_);
        sources_.push_back(std::move(source));
        ReleaseSRWLockExclusive(&lock_);
    }
    if (failed) {
        retryAt_ = now + kRetryMs;
    }
    SetUnavailable(failed && sources_.empty());
}

// The gain for the next block, from the level the user chose, the volume the app plays at and ducking.
float AppSound::NextGain(float micRms) {
    if (micRms > kSpeechRms) {
        speechHold_ = kSpeechHoldBlocks;
    } else if (speechHold_ > 0) {
        --speechHold_;
    }
    const float duckTarget = duck_ && speechHold_ > 0 ? kDuckGain : 1.0f;
    duckGain_ += (duckTarget - duckGain_) * (duckTarget < duckGain_ ? kDuckRate : kUnduckRate);

    // Sound captured before a volume change arrives after it. A gain that drops at once and rises late can only make
    // the app too quiet for that moment, never too loud. An app at zero sends nothing to make up for.
    const float appLevel = appLevel_;
    if (appLevel > 0.0f) {
        const float target = 1.0f / std::max(appLevel, kLowestAppLevel);
        if (target <= makeUp_) {
            makeUp_ = target;
            makeUpDelay_ = kMakeUpDelayBlocks;
        } else if (makeUpDelay_ > 0) {
            --makeUpDelay_;
        } else {
            makeUp_ += (target - makeUp_) * kMakeUpRate;
        }
    }
    return level_ * duckGain_ * makeUp_;
}

void AppSound::AddTo(float* block, size_t count) {
    if (!active_) {
        if (gain_ > 0.0f) {
            gain_ = 0.0f;
            limiter_.Reset();
        }
        return;
    }
    float energy = 0.0f;
    for (size_t i = 0; i < count; ++i) {
        energy += block[i] * block[i];
    }
    const float from = gain_;
    gain_ = NextGain(std::sqrt(energy / static_cast<float>(count)));

    mixed_.assign(count, 0.0f);
    scratch_.resize(count);
    AcquireSRWLockExclusive(&lock_);
    for (const std::unique_ptr<Source>& source : sources_) {
        DriftQueue& queue = source->queue;
        if (!source->playing) {
            source->playing = queue.Size() >= kLatencyTarget;
            if (!source->playing) {
                continue;
            }
        }
        if (queue.Size() > kStallLimit) {
            queue.Drop(queue.Size() - kLatencyTarget);
        }
        queue.Steer(queue.Size(), kLatencyTarget, static_cast<double>(count) / kLoopbackRate);
        const size_t frames = queue.Pop(scratch_.data(), count, 1.0f, 1.0f);
        for (size_t i = 0; i < frames; ++i) {
            mixed_[i] += scratch_[i];
        }
        if (frames < count) {
            // The app stopped playing; it starts again once enough is queued.
            queue.Hold();
            source->playing = false;
        }
    }
    ReleaseSRWLockExclusive(&lock_);
    // Silence goes through as well: the limiter still holds the last samples.
    for (size_t i = 0; i < count; ++i) {
        const float gain = from + (gain_ - from) * static_cast<float>(i + 1) / static_cast<float>(count);
        block[i] += limiter_.Process(mixed_[i] * gain);
    }
}

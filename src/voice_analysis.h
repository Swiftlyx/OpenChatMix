#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

// What tells voices from other sounds, for VoiceKeeper and WhisperKeeper: frames of 10 ms at 48 kHz are looked at in
// the band up to 3.5 kHz, at 8 kHz.
namespace voice {

inline constexpr size_t kFrame = 480;
inline constexpr size_t kStep = 6;  // 48 kHz to 8 kHz, where the pitch is looked for.
inline constexpr size_t kLowFrame = kFrame / kStep;
inline constexpr size_t kWindow = 240;  // 30 ms around the frame.
inline constexpr size_t kMinLag = 4;    // 2 kHz: finds beeps, whose lower multiples would pass for a voice.
inline constexpr size_t kMinVoiceLag = 10;  // 800 Hz.
inline constexpr size_t kMaxLag = 114;      // 70 Hz.

// One pole of a filter that takes out what lies below voices.
struct HighPass {
    float in = 0.0f;
    float out = 0.0f;

    float Run(float sample, float coefficient) {
        out = coefficient * (out + sample - in);
        in = sample;
        return out;
    }
};
inline constexpr float kRumble = 0.9922f;  // 60 Hz at 48 kHz.

// The band up to 3.5 kHz without rumble, at 8 kHz.
class LowBand {
public:
    void Run(const float* in, float* out) {
        static const std::array<float, kTaps> taps = MakeTaps();
        std::array<float, kTaps + kFrame> line;
        std::copy(tail_.begin(), tail_.end(), line.begin());
        std::copy(in, in + kFrame, line.begin() + kTaps);
        std::copy(line.end() - kTaps, line.end(), tail_.begin());
        for (size_t i = 0; i < kLowFrame; ++i) {
            float sum = 0.0f;
            const float* const at = line.data() + (i + 1) * kStep;
            for (size_t k = 0; k < kTaps; ++k) {
                sum += at[k] * taps[k];
            }
            out[i] = highPass_[1].Run(highPass_[0].Run(sum, kLowRumble), kLowRumble);
        }
    }

private:
    static constexpr size_t kTaps = 48;
    static constexpr float kLowRumble = 0.955f;  // 60 Hz at 8 kHz.

    static std::array<float, kTaps> MakeTaps() {
        constexpr float kPi = 3.14159265f;
        constexpr float kCutoff = 3500.0f / 48000.0f;
        std::array<float, kTaps> taps{};
        float sum = 0.0f;
        for (size_t i = 0; i < kTaps; ++i) {
            const float x = static_cast<float>(i) - (kTaps - 1) / 2.0f;
            const float window = 0.5f - 0.5f * std::cos(2.0f * kPi * (i + 0.5f) / kTaps);
            taps[i] = std::sin(2.0f * kPi * kCutoff * x) / x * window;
            sum += taps[i];
        }
        for (float& tap : taps) {
            tap /= sum;
        }
        return taps;
    }

    std::array<float, kTaps> tail_{};
    std::array<HighPass, 2> highPass_{};
};

// In dB.
inline float Level(const float* samples, size_t count) {
    float energy = 0.0f;
    for (size_t i = 0; i < count; ++i) {
        energy += samples[i] * samples[i];
    }
    return 10.0f * std::log10(energy / count + 1e-14f);
}

struct Pitch {
    float strength = 0.0f;  // How closely the sound repeats itself, up to 1.
    float lag = 0.0f;       // The period in samples at 8 kHz.
};

// How closely the window around the frame repeats itself after each lag, up to 1.
inline std::array<float, kMaxLag + 2> Repetition(const float* frame) {
    const float* const at = frame + kLowFrame / 2 - kWindow / 2;
    std::array<float, kMaxLag + 2> match{};
    float energy = 1e-12f;
    for (size_t i = 0; i < kWindow; ++i) {
        energy += at[i] * at[i];
    }
    for (size_t lag = kMinLag - 1; lag <= kMaxLag; ++lag) {
        float product = 0.0f;
        float past = 1e-12f;
        const float* const earlier = at - lag;
        for (size_t i = 0; i < kWindow; ++i) {
            product += at[i] * earlier[i];
            past += earlier[i] * earlier[i];
        }
        match[lag] = product / std::sqrt(energy * past);
    }
    return match;
}

// The pitch of the sound around the frame, with no strength outside the range of voices.
inline Pitch FindPitch(const float* frame) {
    const std::array<float, kMaxLag + 2> match = Repetition(frame);
    // Peaks between the samples, as high voices have few samples in a period.
    const auto peak = [&](size_t lag) {
        const float left = match[lag - 1];
        const float right = match[lag + 1];
        const float bend = left - 2.0f * match[lag] + right;
        return match[lag] < left || match[lag] <= right || bend >= 0.0f
                   ? 0.0f
                   : std::min(match[lag] - (left - right) * (left - right) / (8.0f * bend), 1.0f);
    };
    float best = 0.0f;
    for (size_t lag = kMinLag; lag < kMaxLag; ++lag) {
        best = std::max(best, peak(lag));
    }
    // The first peak about as high as the best one is the pitch; the later ones are its multiples.
    for (size_t lag = kMinLag; lag < kMaxLag; ++lag) {
        if (peak(lag) > 0.9f * best) {
            return {lag < kMinVoiceLag ? 0.0f : best, static_cast<float>(lag)};
        }
    }
    return {};
}

}  // namespace voice

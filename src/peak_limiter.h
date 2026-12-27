#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

// Keeps peaks at a ceiling by turning the sound down around them, without the distortion of clipping. The sound comes
// out kDelay samples later, so the gain is already down when a peak plays. Sound below the ceiling keeps its level.
// Single-threaded.
class PeakLimiter {
public:
    static constexpr size_t kDelay = 95;  // Samples: 2 ms at 48 kHz.
    static constexpr double kHoldSeconds = 0.02;  // Longer than half a period of bass, whose waves keep their shape.
    static constexpr double kReleaseSeconds = 0.15;

    PeakLimiter(double rate, float ceiling)
        : ceiling_(ceiling),
          hold_(kWindow + static_cast<int>(rate * kHoldSeconds)),
          release_(static_cast<float>(1.0 - std::exp(-1.0 / (rate * kReleaseSeconds)))) {
        Reset();
    }

    void Reset() {
        samples_.fill(0.0f);
        gains_.fill(1.0f);
        sum_ = static_cast<double>(kWindow);
        held_ = 1.0f;
        holding_ = 0;
        next_ = 0;
    }

    float Process(float sample) {
        const float magnitude = std::fabs(sample);
        const float wanted = magnitude > ceiling_ ? ceiling_ / magnitude : 1.0f;
        if (wanted < 1.0f && wanted <= held_) {
            held_ = wanted;
            holding_ = hold_;
        } else if (holding_ > 0) {
            --holding_;
        } else {
            held_ += (1.0f - held_) * release_;
        }
        // The average over the delay reaches the held gain by the time the peak that asked for it comes out.
        sum_ += static_cast<double>(held_) - gains_[next_];
        gains_[next_] = held_;
        samples_[next_] = sample;
        next_ = (next_ + 1) % kWindow;
        return samples_[next_] * static_cast<float>(sum_ / kWindow);
    }

private:
    static constexpr int kWindow = static_cast<int>(kDelay) + 1;

    float ceiling_;
    int hold_;       // Samples a gain is held for after its peak.
    float release_;  // Of the way back to full gain per sample.
    std::array<float, kWindow> samples_;
    std::array<float, kWindow> gains_;
    double sum_ = 0.0;  // Of gains_.
    float held_ = 1.0f;
    int holding_ = 0;
    int next_ = 0;  // The oldest sample and gain, replaced next.
};

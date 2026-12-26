#pragma once

#include <array>
#include <cstddef>
#include <memory>
#include <vector>
#include "voice_analysis.h"

struct DenoiseState;

// Brings back a whisper that DeepFilterNet took for noise. A whisper has no pitch, so VoiceKeeper cannot follow it, and
// the model often drops it as a whole. RNNoise keeps whispers and removes breath, rustling, typing and hums. It runs
// along, and where the model lost a sound that RNNoise kept for a while and that does not repeat itself as music and
// beeps do, RNNoise's version is mixed in.
class WhisperKeeper {
public:
    static constexpr size_t kFrame = voice::kFrame;

    // delay: samples from the model's input to its output, a multiple of kFrame and at least RNNoise's, one frame.
    explicit WhisperKeeper(size_t delay);

    // Takes the model's next input frame, before the model gets it. gainDb is the gain it goes in with.
    void Feed(const float* in, float gainDb);
    // Repairs the model's output frame.
    void Repair(float* frame);

private:
    struct Destroy {
        void operator()(DenoiseState* state) const;
    };

    bool OverFloor(float levelDb);
    static bool LikeWhisper(const float* dryLow, float levelDb, float keptDb);

    std::unique_ptr<DenoiseState, Destroy> denoise_;
    std::vector<float> kept_;     // RNNoise's output from the frame at the model's output on.
    std::vector<float> keptLow_;  // The same at 8 kHz.
    std::array<float, voice::kLowFrame * 2 + voice::kWindow / 2 + voice::kMaxLag> dryLow_{};  // The input at 8 kHz.
    voice::LowBand dryBand_;
    voice::LowBand keptBand_;
    voice::LowBand outputBand_;
    float lastGainDb_ = 0.0f;
    // The noise floor: frames until it is measured, the quietest frame of the current stretch and of the one before.
    int warmUp_ = 30;
    float floorDb_ = 0.0f;
    float pastFloorDb_ = 0.0f;
    int floorFrames_ = 0;
    // The sound being heard: its loudest frame, its score, the last frames that did not count, how many frames a
    // whisper still counts and how many of it the model lost.
    float peakDb_ = 0.0f;
    int score_ = 0;
    int missed_ = 0;
    int hold_ = 0;
    int lost_ = 0;
    int expected_ = 0;  // Frames in which another whisper is expected.
    float mix_ = 0.0f;  // Share of RNNoise's version at the end of the last frame.
};

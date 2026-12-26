#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <vector>
#include "voice_analysis.h"

// Brings back a voice that a noise remover took for noise. DeepFilterNet and RNNoise get used to a sound that goes on:
// a vowel held for a second or two looks like steady noise to them and disappears. This follows sounds with the pitch
// of a voice. A sound the noise remover kept for a while is the voice, and wherever it gets lost after that, the
// unfiltered sound is mixed in for as much as is missing. A noise remover that lost a held note misses the start of the
// next ones too, so for some time sounds about as loud as the voice need not be kept first. Everything else, such as
// music or a hum, stays out, and what the noise remover keeps stays as it made it.
class VoiceKeeper {
public:
    static constexpr size_t kFrame = voice::kFrame;

    // delay: samples from the noise remover's input to its output, a multiple of voice::kStep and at least one frame,
    // as the pitch is looked for in a window around the frame.
    explicit VoiceKeeper(size_t delay)
        : delay_(delay),
          dry_(delay + kFrame),
          dryLow_(delay / voice::kStep + voice::kLowFrame + voice::kWindow / 2 + voice::kMaxLag) {}

    // Takes the noise remover's next input frame, before the noise remover gets it.
    void Feed(const float* in) {
        std::copy(dry_.begin() + kFrame, dry_.end(), dry_.begin());
        float* const dry = dry_.data() + dry_.size() - kFrame;
        for (size_t i = 0; i < kFrame; ++i) {
            dry[i] = rumble_[1].Run(rumble_[0].Run(in[i], voice::kRumble), voice::kRumble);
        }
        std::copy(dryLow_.begin() + voice::kLowFrame, dryLow_.end(), dryLow_.begin());
        inputBand_.Run(in, dryLow_.data() + dryLow_.size() - voice::kLowFrame);
    }

    // Repairs the noise remover's output frame and tells whether that took any of the unfiltered sound. gainDb is the
    // gain the input went in with.
    bool Repair(float* frame, float gainDb = 0.0f) {
        float low[voice::kLowFrame];
        outputBand_.Run(frame, low);
        const float* const dryLow = dryLow_.data() + dryLow_.size() - delay_ / voice::kStep - voice::kLowFrame;
        const float dryDb = voice::Level(dryLow, voice::kLowFrame);
        const float lossDb = dryDb - voice::Level(low, voice::kLowFrame);
        const float levelDb = dryDb - gainDb;

        // The noise floor drops at once and rises slowly: a hum that goes on becomes part of it.
        floorDb_ = std::clamp(levelDb, kLowestFloorDb, floorDb_ + kFloorRiseDb);
        const voice::Pitch pitch = levelDb > floorDb_ + kOverFloorDb ? voice::FindPitch(dryLow) : voice::Pitch();
        const bool voiced = pitch.strength > (hold_ > 0 ? kStillVoice : kVoice);
        // The periodic share of the frame is the voice's; the rest may well be noise that was removed.
        const float voiceLossDb = lossDb + 10.0f * std::log10(std::max(pitch.strength, 0.5f));
        const bool kept = voiceLossDb < kKeptDb;
        const bool goesOn = hold_ > 0 && Continues(pitch.lag) && levelDb > soundDb_ - kUnderSoundDb;
        const bool asLoud = away_ < kMemoryFrames && levelDb > voiceDb_ - kUnderVoiceDb;
        const bool expected = asLoud && lostAgo_ < kMemoryFrames;
        if (voiced && (goesOn || expected || kept)) {
            if (!goesOn) {
                soundDb_ = levelDb;
                keptFrames_ = 0;
                lostFrames_ = 0;
                isVoice_ = false;
                isExpected_ = false;
            }
            if (kept) {
                soundDb_ += (levelDb - soundDb_) * kSoundStep;
                ++keptFrames_;
            }
            isVoice_ = isVoice_ || keptFrames_ >= (asLoud ? kAsLoudFrames : kVoiceFrames);
            isExpected_ = isExpected_ || expected;
            hold_ = kHoldFrames;
            lag_ = pitch.lag;
        } else if (hold_ > 0) {
            --hold_;
        }
        const bool repairable = hold_ > 0 && (isVoice_ || isExpected_);
        if (repairable && voiced && kept) {
            voiceDb_ = away_ == kMemoryFrames
                           ? soundDb_
                           : voiceDb_ + (levelDb - voiceDb_) * (levelDb > voiceDb_ ? kVoiceRise : kVoiceFall);
        }
        away_ = repairable && voiced ? 0 : std::min(away_ + 1, kMemoryFrames);

        const float wanted = repairable ? std::clamp((voiceLossDb - kRepairDb) / kRepairRangeDb, 0.0f, 1.0f) : 0.0f;
        lostAgo_ = std::min(lostAgo_ + 1, kMemoryFrames);
        if (wanted == 1.0f && isVoice_ && ++lostFrames_ >= kLostFrames) {
            lostAgo_ = 0;
        }
        const float next = wanted > mix_ ? wanted : std::max(wanted, mix_ - kReleaseStep);
        const bool repaired = next > 0.0f || mix_ > 0.0f;
        if (repaired) {
            for (size_t i = 0; i < kFrame; ++i) {
                const float mix = mix_ + (next - mix_) * static_cast<float>(i + 1) / kFrame;
                frame[i] += (dry_[i] - frame[i]) * mix;
            }
        }
        mix_ = next;
        return repaired;
    }

private:
    static constexpr float kVoice = 0.85f;         // Periodicity of a voice,
    static constexpr float kStillVoice = 0.75f;    // and of one that goes on.
    static constexpr int kHoldFrames = 4;          // Frames without it before a sound is given up.
    static constexpr float kPitchStep = 0.07f;     // Largest change of the pitch between two frames, in octaves.
    static constexpr float kUnderSoundDb = 12.0f;  // How far a sound that goes on may fall.
    static constexpr float kSoundStep = 0.1f;      // Part of the way to its current level, per frame.

    static constexpr int kVoiceFrames = 15;       // Frames that must be kept of a sound to count it as the voice,
    static constexpr int kAsLoudFrames = 8;       // and of one about as loud as the voice was.
    static constexpr float kUnderVoiceDb = 9.0f;  // How much quieter that may be.
    static constexpr int kLostFrames = 15;        // Lost frames of a voice that make a held note.
    static constexpr int kMemoryFrames = 1000;    // How long the voice's level and a lost note count.
    static constexpr float kVoiceRise = 0.05f;    // Part of the way to a louder
    static constexpr float kVoiceFall = 0.005f;   // or quieter voice, per frame.

    static constexpr float kKeptDb = 6.0f;         // Losses up to this are the noise remover's normal work.
    static constexpr float kRepairDb = 8.0f;       // Losses from here on are repaired,
    static constexpr float kRepairRangeDb = 6.0f;  // completely once this much larger.
    static constexpr float kReleaseStep = 0.34f;   // Fall of the mix per frame.

    static constexpr float kLowestFloorDb = -85.0f;
    static constexpr float kFloorRiseDb = 0.01f;  // Per frame.
    static constexpr float kOverFloorDb = 10.0f;  // Least level of a voice over the noise floor.

    // Whether the pitch follows the last one; the octaves around it are mistakes of the search.
    bool Continues(float lag) const {
        const float octaves = std::log2(lag / lag_);
        return std::fabs(octaves) < 1.5f && std::fabs(octaves - std::round(octaves)) < kPitchStep;
    }

    const size_t delay_;
    std::vector<float> dry_;     // The input from the frame that is now at the output on.
    std::vector<float> dryLow_;  // The same at 8 kHz, with the past the window and the lags need.
    std::array<voice::HighPass, 2> rumble_{};
    voice::LowBand inputBand_;
    voice::LowBand outputBand_;
    float floorDb_ = kLowestFloorDb;
    // The sound being followed: frames until it is given up, its period and level, how many of its frames were kept and
    // lost, and whether it is the voice or only expected to be.
    int hold_ = 0;
    float lag_ = 1.0f;
    float soundDb_ = 0.0f;
    int keptFrames_ = 0;
    int lostFrames_ = 0;
    bool isVoice_ = false;
    bool isExpected_ = false;
    // The voice: its level, and the frames since it was heard and since a held note of it was lost.
    float voiceDb_ = 0.0f;
    int away_ = kMemoryFrames;
    int lostAgo_ = kMemoryFrames;
    float mix_ = 0.0f;  // Share of the unfiltered sound at the end of the last frame.
};

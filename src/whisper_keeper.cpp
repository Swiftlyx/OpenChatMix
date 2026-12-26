#include "whisper_keeper.h"

#include <algorithm>
#include <cmath>

extern "C" {
#include "../third_party/rnnoise/include/rnnoise.h"
}

namespace {

// RNNoise works on samples in the 16-bit range.
constexpr float kRnnoiseScale = 32768.0f;

// Which frames are like a whisper.
constexpr float kQuietDb = -60.0f;    // Below this there is nothing to bring back.
constexpr int kFloorFrames = 80;      // The noise floor is the quietest frame of the last one to two times this.
constexpr float kOverFloorDb = 8.0f;  // Least level over it: what goes on evenly is no whisper.
constexpr float kKeptDb = 6.0f;       // Largest loss of a sound that RNNoise kept,
constexpr float kClearDb = 1.0f;      // and of one that it is sure of.
constexpr float kRepeats = 0.55f;     // Sounds that repeat themselves this closely have a pitch.
constexpr size_t kMinRepeatLag = 20;  // 2.5 ms: formants still repeat within less.

// How many of them make a whisper; those RNNoise is sure of count twice.
constexpr int kWhisperScore = 9;
constexpr int kExpectedScore = 6;    // While a whisper is expected.
constexpr float kFadeDb = 12.0f;     // Frames this much quieter than the loudest one do not count.
constexpr int kQuieterFrames = 12;   // Length of such frames within a word,
constexpr int kGapFrames = 3;        // and of gaps.
constexpr int kHoldFrames = 20;      // How long a whisper counts after its last frame.
constexpr int kLostFrames = 9;       // Frames the model must lose of a whisper for others to be expected,
constexpr int kExpectFrames = 300;   // and for how long they are.

constexpr float kRepairDb = 6.0f;       // Losses from here on are repaired,
constexpr float kRepairRangeDb = 6.0f;  // completely once this much larger.
constexpr float kReleaseStep = 0.34f;   // Fall of the mix per frame.

// The level in dB of a frame at 8 kHz where whispers sound: the first difference leaves out most of what lies below
// 1 kHz, such as rumble that RNNoise removes from under them.
float WhisperLevel(const float* low) {
    std::array<float, voice::kLowFrame - 1> steps;
    for (size_t i = 0; i < steps.size(); ++i) {
        steps[i] = low[i + 1] - 0.9f * low[i];
    }
    return voice::Level(steps.data(), steps.size());
}

}  // namespace

void WhisperKeeper::Destroy::operator()(DenoiseState* state) const {
    rnnoise_destroy(state);
}

WhisperKeeper::WhisperKeeper(size_t delay)
    : denoise_(rnnoise_create(nullptr)), kept_(delay), keptLow_(delay / voice::kStep) {}

void WhisperKeeper::Feed(const float* in, float gainDb) {
    if (!denoise_) {
        return;
    }
    std::copy(kept_.begin() + kFrame, kept_.end(), kept_.begin());
    std::copy(keptLow_.begin() + voice::kLowFrame, keptLow_.end(), keptLow_.begin());
    std::copy(dryLow_.begin() + voice::kLowFrame, dryLow_.end(), dryLow_.begin());
    float* const kept = kept_.data() + kept_.size() - kFrame;
    for (size_t i = 0; i < kFrame; ++i) {
        kept[i] = in[i] * kRnnoiseScale;
    }
    rnnoise_process_frame(denoise_.get(), kept, kept);
    for (size_t i = 0; i < kFrame; ++i) {
        kept[i] /= kRnnoiseScale;
    }
    float* const keptLow = keptLow_.data() + keptLow_.size() - voice::kLowFrame;
    keptBand_.Run(kept, keptLow);
    dryBand_.Run(in, dryLow_.data() + dryLow_.size() - voice::kLowFrame);

    // RNNoise's output belongs to the input frame before the last.
    const float* const dryLow = dryLow_.data() + dryLow_.size() - 2 * voice::kLowFrame;
    const float levelDb = WhisperLevel(dryLow);
    const float keptDb = WhisperLevel(keptLow);
    const bool like = OverFloor(levelDb - lastGainDb_) && LikeWhisper(dryLow, levelDb, keptDb);
    lastGainDb_ = gainDb;
    if (like && score_ == 0) {
        peakDb_ = levelDb;
    }
    // A knock falls off at once, so its tail does not count. A word may well have quieter sounds in it, such as the h
    // in "aha".
    if (like && levelDb > peakDb_ - kFadeDb) {
        peakDb_ = std::max(peakDb_, levelDb);
        score_ += levelDb - keptDb < kClearDb ? 2 : 1;
        missed_ = 0;
    } else if (++missed_ > (like ? kQuieterFrames : kGapFrames)) {
        score_ = 0;
    }
    if (missed_ == 0 && score_ >= (expected_ > 0 ? kExpectedScore : kWhisperScore)) {
        hold_ = kHoldFrames;
    } else if (hold_ > 0 && --hold_ == 0) {
        lost_ = 0;
    }
    expected_ = std::max(expected_ - 1, 0);
}

void WhisperKeeper::Repair(float* frame) {
    if (!denoise_) {
        return;
    }
    float low[voice::kLowFrame];
    outputBand_.Run(frame, low);
    float wanted = 0.0f;
    if (hold_ > 0) {
        const float lossDb = WhisperLevel(keptLow_.data()) - WhisperLevel(low);
        wanted = std::clamp((lossDb - kRepairDb) / kRepairRangeDb, 0.0f, 1.0f);
        if (wanted == 1.0f && ++lost_ >= kLostFrames) {
            expected_ = kExpectFrames;
        }
    }
    const float next = wanted > mix_ ? wanted : std::max(wanted, mix_ - kReleaseStep);
    if (next > 0.0f || mix_ > 0.0f) {
        for (size_t i = 0; i < kFrame; ++i) {
            const float mix = mix_ + (next - mix_) * static_cast<float>(i + 1) / kFrame;
            frame[i] += (kept_[i] - frame[i]) * mix;
        }
    }
    mix_ = next;
}

bool WhisperKeeper::OverFloor(float levelDb) {
    // The filters and the microphone take a moment to start, which would pass for silence.
    if (warmUp_ > 0) {
        --warmUp_;
        floorDb_ = pastFloorDb_ = levelDb;
        return false;
    }
    if (++floorFrames_ == kFloorFrames) {
        floorFrames_ = 0;
        pastFloorDb_ = floorDb_;
        floorDb_ = levelDb;
    }
    floorDb_ = std::min(floorDb_, levelDb);
    return levelDb > std::min(floorDb_, pastFloorDb_) + kOverFloorDb;
}

bool WhisperKeeper::LikeWhisper(const float* dryLow, float levelDb, float keptDb) {
    if (levelDb < kQuietDb || levelDb - keptDb > kKeptDb) {
        return false;
    }
    const auto match = voice::Repetition(dryLow);
    return *std::max_element(match.begin() + kMinRepeatLag, match.begin() + voice::kMaxLag) < kRepeats;
}

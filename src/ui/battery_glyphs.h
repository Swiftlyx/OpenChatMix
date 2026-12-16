#pragma once

namespace ui {

// An outline of the Android status bar battery in SVG path syntax (absolute M, L, C and Z only) and its exact size,
// in the units of the battery's 24 x 13 body.
struct BatteryGlyph {
    const char* path;
    float width;
    float height;
};

extern const BatteryGlyph kBatteryDigits[10];
extern const BatteryGlyph kBatteryBolt;
inline constexpr float kBatteryGlyphGap = 0.8f;  // Between digits side by side.

}  // namespace ui

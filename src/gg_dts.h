#pragma once

#include <cstdint>
#include <set>

// The DTS Headphone:X v2 effect that SteelSeries GG installs in Windows for some headsets has an operating mode of its
// own, off or on, apart from the switch in the Windows sound settings: the effect changes the sound only with both on.
// GG sets the mode and the effect's settings with its helper program SSHZExecutor.exe, which also works while GG is
// closed. The helper only writes: what is set cannot be read back.

// The helper's commands, by their numbers.
enum class GgDts : uint8_t {
    Mode = 0,      // 1: on.
    Stereo = 1,    // How two-channel sound is widened: 1 small room, 2 large room, 3 not at all.
    Surround = 2,  // The profile for 5.1 and 7.1 sound: 0 Studio, 1 Game, 2 Cinema.
    Bass = 3,      // The level of the enhancement, 0 (off) to 100; GG uses 0, 25 and 50.
    Dialogue = 4,  // As Bass.
};

// Sends a command for the headsets' playback devices, given by their USB product IDs. Returns at once; a thread of its
// own runs the helper, one command after another in the order of the calls, and the log tells the outcome. Does nothing
// without GG installed.
void SendGgDts(const std::set<uint16_t>& productIds, GgDts command, uint8_t value);

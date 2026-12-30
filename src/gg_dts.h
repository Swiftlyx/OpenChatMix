#pragma once

#include <cstdint>
#include <set>

// The DTS Headphone:X v2 effect that SteelSeries GG installs in Windows for some headsets has an operating mode of its
// own, off or on, apart from the switch in the Windows sound settings: the effect changes the sound only with both on.
// GG sets the mode with its helper program SSHZExecutor.exe, which also works while GG is closed.

// Turns the mode on for the headsets' playback devices, given by their USB product IDs. Returns at once; the helper runs
// on a thread of its own, and the log tells the outcome. Does nothing without GG installed.
void TurnOnGgDts(std::set<uint16_t> productIds);

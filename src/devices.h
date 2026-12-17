#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <string_view>

#include "balance.h"

constexpr uint16_t kSteelSeriesVendorId = 0x1038;

enum class DeviceProtocol {
    // GameDAC / Nova Pro base station: commands use report ID 0x06, events report ID 0x07.
    // The dial pushes 07 45 [game] [chat] once ChatMix mode is enabled with 06 49 01.
    NovaPro,
    // Nova 7 / 7X / 7+ / 5X dongles: no report IDs, status polled with 00 b0.
    // Gen 2 firmware additionally pushes 45 [game] [chat] events.
    NovaStatus,
    // Nova Elite base station (experimental): like the Nova Pro, but on interface 3 and with report ID 0x01 for
    // commands and their replies; events still arrive as report ID 0x07.
    Elite,
    // Arctis 7 of 2017 and 2019, Arctis Pro and Arctis Pro + GameDAC (experimental): 31-byte reports with report ID
    // 0x06 on interface 5, answered on the same interface. The dial mixes the Game and Chat devices in the headset;
    // 06 24 asks where it stands.
    ArctisLegacy,
    // Arctis 1 Wireless, Arctis 1 Xbox, Arctis 7X and Arctis 7P (experimental): the same reports on interface 3
    // (page FF43); no dial.
    Arctis1Legacy,
    // Arctis 9 (experimental): unnumbered reports on interface 0. 20 asks for the status: the dial, the battery and
    // whether it charges. Its dial mixes the Game and Chat devices in the headset.
    Arctis9Legacy,
    // Arctis Pro Wireless base station (experimental): unnumbered reports on interface 0, each command followed by
    // AA, its replies without a header. The base station's knob mixes the Game and Chat devices; it is not read.
    ProWirelessLegacy,
    // Arctis Nova 3, wired (experimental): commands as feature reports with report ID 0x06 on page FFC0 of interface
    // 4 (HeadsetControl; Linux-Arctis-Manager assumes 3). Nothing to read and no dial.
    Nova3Wired,
    // Arctis 5 (experimental): register writes with report ID 0x04 on interface 3, page 000C. Nothing to read; the
    // dial mixes the Game and Chat devices in the headset and is not read.
    Arctis5Legacy,
    // Arctis Pro + GameDAC Gen 1 (PID 0x1280): report ID 0x00 on interface 0, events on interface 2, page 000C (Consumer Control).
    // The GameDAC mixes Game and Chat in hardware; its dial position is not exposed over HID.
    GameDacLegacy,
    // The charging case of the GameBuds (experimental), no headset of its own: unnumbered reports, commands on
    // interface 0, events on interface 2. b7 asks for the batteries.
    ChargingCase,
};

// Selects the set of native headset settings (see headset.h).
enum class DeviceFamily {
    NovaProWired,
    NovaProWireless,
    Nova7,
    Nova7Gen2,  // Gen 2 hardware, and Nova 7 models on the Gen 2 firmware: parametric equalizer.
    Nova7P,     // The Nova 7's commands; its dial sets the sidetone, which the app cannot (HeadsetControl #450).
    Nova7PGen2, // The same on the Gen 2 firmware.
    Nova3,          // Wired, commands as feature reports.
    Nova3Wireless,  // Nova 3X Wireless.
    Nova4,          // Nova 4 and 4X.
    GameBuds,       // Arctis GameBuds and GameBuds X: two buds, no dial.
    Arctis5,        // Arctis 5 and its editions, wired.
    GameBudsCase,   // Their charging case, opened beside the GameBuds for its battery.
    Arctis7Plus,
    Nova5X,
    NovaElite,
    Arctis7,
    Arctis7Rev2019,  // The Arctis 7 of 2019, whose link reply HeadsetControl confirms; no 0% guess needed.
    ArctisPro,         // Arctis Pro, wired: no battery.
    ArctisProGameDac,  // Arctis Pro + GameDAC (0x1280, audio 0x1282), wired: no battery.
    Arctis1,
    Arctis7XP,       // Arctis 7X and 7P: the Arctis 1 Wireless' commands, without what only its description has.
    Arctis9,
    ArctisProWireless,
    Nova3PWireless,  // Separate Bluetooth EQ observed on 2269 only.
};

struct DeviceModel {
    uint16_t productId;
    const wchar_t* name;
    DeviceProtocol protocol;
    DeviceFamily family;
    uint8_t statusGameOffset;  // NovaStatus only: offsets inside the b0 status report.
    uint8_t statusChatOffset;
    uint8_t statusBatteryMax = 100;  // NovaStatus only: full battery in the b0 report; 4 on five-step models.
    // The USB device that holds the sound when it is not the one with productId (the Arctis Pro Wireless base
    // station: 1290 for its commands, 1294 for its Game and Chat devices); 0 when both are one.
    uint16_t audioProductId = 0;
};

std::span<const DeviceModel> SupportedDevices();
const DeviceModel* FindDeviceModel(uint16_t productId);
// The model whose playback or recording devices sit on that USB device: by productId or audioProductId.
const DeviceModel* FindAudioModel(uint16_t productId);
// A playback or recording device of the model, by the SteelSeries product ID of its USB device.
bool IsModelAudio(const DeviceModel& model, std::optional<uint16_t> productId);
// The headset mixes Game and Chat itself by its dial, so the app adds no balance of its own.
bool MixesInHeadset(const DeviceModel& model);
// The position of that dial can be read; the Arctis Pro Wireless keeps its knob to itself.
bool ReportsDial(const DeviceModel& model);
// The headset has a ChatMix dial at all; the Nova 7P's dial sets the sidetone instead.
bool HasDial(const DeviceModel& model);
// A charging case rather than a headset (GameBuds).
bool IsChargingCase(const DeviceModel& model);

// Parses "vid_1038&pid_xxxx" and "&mi_xx" from a device path or hardware ID (case-insensitive).
std::optional<uint16_t> ParseSteelSeriesProductId(std::wstring_view path);
std::optional<int> ParseInterfaceNumber(std::wstring_view path);

// Extracts ChatMix levels from an input report. Data starts with the report ID for
// numbered reports; the 0x00 prefix of unnumbered reports must already be stripped.
std::optional<Levels> ParseChatMixReport(const DeviceModel& model, const uint8_t* data, size_t size,
                                         bool& pushedEvent);

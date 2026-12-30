#include "gg_dts.h"

#include <windows.h>

#include <string>
#include <thread>
#include <utility>

#include "log.h"

namespace {

constexpr wchar_t kUninstallKey[] = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\SteelSeries GG";
constexpr wchar_t kHelper[] = L"\\apps\\engine\\SSHZExecutor.exe";
constexpr DWORD kHelperTimeoutMs = 10'000;
// The helper's exit codes.
constexpr DWORD kDone = 0;
constexpr DWORD kNoEffect = 0xBAAAAAAA;  // No DTS service, no such headset, or the effect refused.

// GG's folder from its uninstall entry, which only administrators can change; empty without GG.
std::wstring GgFolder() {
    for (const DWORD view : {RRF_SUBKEY_WOW6464KEY, RRF_SUBKEY_WOW6432KEY}) {
        wchar_t uninstaller[MAX_PATH] = {};
        DWORD size = sizeof(uninstaller);
        if (RegGetValueW(HKEY_LOCAL_MACHINE, kUninstallKey, L"UninstallString", RRF_RT_REG_SZ | view, nullptr,
                         uninstaller, &size) != ERROR_SUCCESS) {
            continue;
        }
        std::wstring folder = uninstaller;
        std::erase(folder, L'"');
        const size_t slash = folder.find_last_of(L'\\');
        if (slash != std::wstring::npos) {
            return folder.substr(0, slash);
        }
    }
    return {};
}

// SSHZExecutor.exe <type> <bytes> <data in hex>: type 11 is DTS Headphone:X v2. The data holds a command (0: the
// operating mode), the length of its arguments, the arguments and padding to four bytes. This command's arguments are
// the product and vendor ID of the playback device, the mode (1: on) and a flag that only counts for off. All numbers
// are little-endian.
std::wstring TurnOnArguments(uint16_t productId) {
    const uint8_t data[] = {0,    0,    0, 0,
                            6,    0,    0, 0,
                            static_cast<uint8_t>(productId), static_cast<uint8_t>(productId >> 8), 0x38, 0x10,
                            1,    0,    0, 0};
    std::wstring arguments = L" 11 " + std::to_wstring(sizeof(data)) + L" ";
    for (const uint8_t byte : data) {
        wchar_t digits[3];
        swprintf_s(digits, L"%02X", byte);
        arguments += digits;
    }
    return arguments;
}

void RunHelper(const std::wstring& path, uint16_t productId) {
    std::wstring command = L"\"" + path + L"\"" + TurnOnArguments(productId);
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(path.c_str(), command.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr,
                        &startup, &process)) {
        Log("surround: GG's DTS helper did not start, error %lu", GetLastError());
        return;
    }
    CloseHandle(process.hThread);
    DWORD code = 0;
    if (WaitForSingleObject(process.hProcess, kHelperTimeoutMs) != WAIT_OBJECT_0) {
        TerminateProcess(process.hProcess, 1);
        Log("surround: GG's DTS helper did not answer for %04X", productId);
    } else if (GetExitCodeProcess(process.hProcess, &code)) {
        Log("surround: DTS mode of %04X %s, GG's helper returned 0x%08lx", productId,
            code == kDone ? "on" : code == kNoEffect ? "unchanged, no effect found" : "unchanged", code);
    }
    CloseHandle(process.hProcess);
}

}  // namespace

void TurnOnGgDts(std::set<uint16_t> productIds) {
    if (productIds.empty()) {
        return;
    }
    std::thread([productIds = std::move(productIds)] {
        const std::wstring folder = GgFolder();
        const std::wstring path = folder + kHelper;
        if (folder.empty() || GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
            Log("surround: GG's DTS helper not found, so the DTS mode stays as it is");
            return;
        }
        for (const uint16_t productId : productIds) {
            RunHelper(path, productId);
        }
    }).detach();
}

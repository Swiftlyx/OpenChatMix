#include "gg_dts.h"

#include <windows.h>

#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "log.h"

namespace {

constexpr wchar_t kUninstallKey[] = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\SteelSeries GG";
constexpr wchar_t kHelper[] = L"\\apps\\engine\\SSHZExecutor.exe";
constexpr DWORD kHelperTimeoutMs = 10'000;
// The helper's exit codes.
constexpr DWORD kDone = 0;
constexpr DWORD kNoEffect = 0xBAAAAAAA;  // No DTS service, no such headset, or the effect refused.

struct Request {
    uint16_t productId;
    GgDts command;
    uint8_t value;
};

struct RequestQueue {
    std::mutex mutex;
    std::deque<Request> waiting;
    bool running = false;  // A thread is working the queue off.
};

// Never freed: the thread may outlive the static objects when the app exits.
RequestQueue& Queue() {
    static RequestQueue& queue = *new RequestQueue;
    return queue;
}

const char* NameOf(GgDts command) {
    switch (command) {
    case GgDts::Mode: return "mode";
    case GgDts::Stereo: return "stereo profile";
    case GgDts::Surround: return "surround profile";
    case GgDts::Bass: return "bass enhancement";
    case GgDts::Dialogue: return "dialogue enhancement";
    }
    return "setting";
}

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

// SSHZExecutor.exe <type> <bytes> <data in hex>: type 11 is DTS Headphone:X v2. The data holds the command, the length of
// its arguments, the arguments and padding to four bytes. The arguments are the product and vendor ID of the playback
// device and the value: a profile alone, the mode with a flag that only counts for off, an enhancement as a switch and
// a level. All numbers are little-endian.
std::wstring Arguments(const Request& request) {
    std::vector<uint8_t> value{request.value};
    if (request.command == GgDts::Mode) {
        value = {request.value, 0};
    } else if (request.command == GgDts::Bass || request.command == GgDts::Dialogue) {
        value = {static_cast<uint8_t>(request.value > 0 ? 1 : 0), request.value};
    }
    std::vector<uint8_t> data{static_cast<uint8_t>(request.command), 0, 0, 0,
                              static_cast<uint8_t>(4 + value.size()), 0, 0, 0,
                              static_cast<uint8_t>(request.productId), static_cast<uint8_t>(request.productId >> 8),
                              0x38, 0x10};
    data.insert(data.end(), value.begin(), value.end());
    data.resize((data.size() + 3) / 4 * 4);
    std::wstring arguments = L" 11 " + std::to_wstring(data.size()) + L" ";
    for (const uint8_t byte : data) {
        wchar_t digits[3];
        swprintf_s(digits, L"%02X", byte);
        arguments += digits;
    }
    return arguments;
}

void RunHelper(const std::wstring& path, const Request& request) {
    std::wstring command = L"\"" + path + L"\"" + Arguments(request);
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
        Log("surround: GG's DTS helper did not answer for %04X", request.productId);
    } else if (GetExitCodeProcess(process.hProcess, &code)) {
        Log("surround: DTS %s of %04X %s %d, GG's helper returned 0x%08lx%s", NameOf(request.command),
            request.productId, code == kDone ? "set to" : "not set to", request.value, code,
            code == kNoEffect ? " (no effect found)" : "");
    }
    CloseHandle(process.hProcess);
}

void WorkOffQueue() {
    const std::wstring folder = GgFolder();
    const std::wstring path = folder + kHelper;
    const bool found = !folder.empty() && GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES;
    if (!found) {
        Log("surround: GG's DTS helper not found, so DTS stays as it is");
    }
    RequestQueue& queue = Queue();
    for (;;) {
        Request request;
        {
            const std::lock_guard lock(queue.mutex);
            if (queue.waiting.empty()) {
                queue.running = false;
                return;
            }
            request = queue.waiting.front();
            queue.waiting.pop_front();
        }
        if (found) {
            RunHelper(path, request);
        }
    }
}

}  // namespace

void SendGgDts(const std::set<uint16_t>& productIds, GgDts command, uint8_t value) {
    if (productIds.empty()) {
        return;
    }
    RequestQueue& queue = Queue();
    const std::lock_guard lock(queue.mutex);
    for (const uint16_t productId : productIds) {
        queue.waiting.push_back({productId, command, value});
    }
    if (!queue.running) {
        queue.running = true;
        std::thread(WorkOffQueue).detach();
    }
}

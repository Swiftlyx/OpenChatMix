#pragma once

#include <windows.h>

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "json.h"

// One request of a GameSense client, parsed on the server's threads.
struct GameSenseRequest {
    std::wstring endpoint;  // The path without its slash, e.g. L"game_event".
    JsonValue body;
};

// A local HTTP server for SteelSeries GameSense clients, as the GameSense SDK describes the protocol
// (github.com/SteelSeries/gamesense-sdk). It listens on 127.0.0.1 only; requests are queued for the UI thread,
// which gets message whenever new ones arrive.
class GameSenseServer {
public:
    GameSenseServer() = default;
    ~GameSenseServer();
    GameSenseServer(const GameSenseServer&) = delete;
    GameSenseServer& operator=(const GameSenseServer&) = delete;

    // Listens on a free port and returns it; 0 when it could not.
    int Start(HWND notify, UINT message);
    void Stop();
    bool IsRunning() const { return port_ != 0; }
    int Port() const { return port_; }
    std::vector<GameSenseRequest> TakeRequests();
    // Whether an add-on's idle screen is on the display; replies tell its program, which may then draw less often
    // while it is not.
    void SetIdleShown(bool shown) { idleShown_ = shown; }
    // The rows of the headset display; replies tell them where it has fewer than 64, so OpenChatMix's own add-ons
    // draw their screen to fit.
    void SetDisplayRows(int rows) { displayRows_ = rows; }
    // The headset's status for OpenChatMix's own add-ons, a JSON object; any thread. They read it from
    // POST /openchatmix_status with {"version": n}, which answers once the status is newer than version n, or after
    // 20 s with it unchanged; the answer is the object with "version" added. This endpoint is not queued.
    void SetStatus(const std::string& json);

private:
    struct Worker {
        std::thread thread;
        std::shared_ptr<std::atomic<bool>> done;
    };

    void AcceptLoop();
    void Serve(uintptr_t client, const std::shared_ptr<std::atomic<bool>>& done);
    std::string StatusReply(const JsonValue& body);

    HWND notify_ = nullptr;
    UINT message_ = 0;
    int port_ = 0;
    std::atomic<bool> idleShown_{false};
    std::atomic<int> displayRows_{64};
    bool winsock_ = false;
    uintptr_t listener_ = 0;
    std::thread acceptor_;
    std::mutex mutex_;
    std::vector<uintptr_t> clients_;          // Open connections; under mutex_.
    std::vector<Worker> workers_;             // Under mutex_.
    std::vector<GameSenseRequest> requests_;  // Under mutex_.
    std::mutex statusMutex_;
    std::condition_variable statusChanged_;
    std::string status_ = "{}";               // Under statusMutex_, as the next three.
    uint64_t statusVersion_ = 1;
    bool stopping_ = false;                   // Ends the status requests that wait.
};

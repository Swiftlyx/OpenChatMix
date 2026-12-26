#pragma once

#include <windows.h>

#include <audioclient.h>
#include <wrl/client.h>

// What process loopback delivers: 32-bit float at this rate and channel count.
inline constexpr WORD kLoopbackChannels = 2;
inline constexpr DWORD kLoopbackRate = 48000;

// Loopback of what the process and its children play, wherever they play (Windows 10 2004 and later). Such a client
// has no mix format of its own; Windows converts to the one asked for. stop ends the wait for the activation.
HRESULT OpenProcessLoopback(DWORD processId, REFERENCE_TIME buffer, HANDLE stop,
                            Microsoft::WRL::ComPtr<IAudioClient>& client);

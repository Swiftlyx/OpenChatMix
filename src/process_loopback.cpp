#include "process_loopback.h"

#include <audioclientactivationparams.h>
#include <mmdeviceapi.h>

#include <utility>

using Microsoft::WRL::ComPtr;

namespace {

constexpr DWORD kActivateWaitMs = 2000;  // Activation usually completes within milliseconds.

// Activation may complete on any thread, so the handler is agile; it only signals that activation completed.
class ActivationDone final : public IActivateAudioInterfaceCompletionHandler {
public:
    ActivationDone() : event_(CreateEventW(nullptr, TRUE, FALSE, nullptr)) {}

    HANDLE Event() const { return event_; }

    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&refs_); }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG refs = InterlockedDecrement(&refs_);
        if (refs == 0) {
            delete this;
        }
        return refs;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        // IAgileObject only marks the object; it adds no methods to IUnknown.
        if (iid == __uuidof(IUnknown) || iid == __uuidof(IAgileObject) ||
            iid == __uuidof(IActivateAudioInterfaceCompletionHandler)) {
            *out = static_cast<IActivateAudioInterfaceCompletionHandler*>(this);
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE ActivateCompleted(IActivateAudioInterfaceAsyncOperation*) override {
        SetEvent(event_);
        return S_OK;
    }

private:
    ~ActivationDone() {
        if (event_) {
            CloseHandle(event_);
        }
    }

    LONG refs_ = 1;
    HANDLE event_;
};

}  // namespace

HRESULT OpenProcessLoopback(DWORD processId, REFERENCE_TIME buffer, HANDLE stop, ComPtr<IAudioClient>& client) {
    AUDIOCLIENT_ACTIVATION_PARAMS params{};
    params.ActivationType = AUDIOCLIENT_ACTIVATION_TYPE_PROCESS_LOOPBACK;
    params.ProcessLoopbackParams.TargetProcessId = processId;
    params.ProcessLoopbackParams.ProcessLoopbackMode = PROCESS_LOOPBACK_MODE_INCLUDE_TARGET_PROCESS_TREE;
    PROPVARIANT activation{};
    activation.vt = VT_BLOB;
    activation.blob.cbSize = sizeof(params);
    activation.blob.pBlobData = reinterpret_cast<BYTE*>(&params);
    ComPtr<ActivationDone> done;
    done.Attach(new ActivationDone());
    if (!done->Event()) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    ComPtr<IActivateAudioInterfaceAsyncOperation> operation;
    HRESULT hr = ActivateAudioInterfaceAsync(VIRTUAL_AUDIO_DEVICE_PROCESS_LOOPBACK, __uuidof(IAudioClient),
                                             &activation, done.Get(), &operation);
    if (FAILED(hr)) {
        return hr;
    }
    const HANDLE waits[] = {done->Event(), stop};
    if (WaitForMultipleObjects(2, waits, FALSE, kActivateWaitMs) != WAIT_OBJECT_0) {
        return HRESULT_FROM_WIN32(ERROR_TIMEOUT);
    }
    HRESULT result = E_FAIL;
    ComPtr<IUnknown> unknown;
    if (FAILED(hr = operation->GetActivateResult(&result, &unknown))) {
        return hr;
    }
    ComPtr<IAudioClient> audio;
    if (FAILED(result) || FAILED(hr = unknown.As(&audio))) {
        return FAILED(result) ? result : hr;
    }
    WAVEFORMATEX format{};
    format.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
    format.nChannels = kLoopbackChannels;
    format.nSamplesPerSec = kLoopbackRate;
    format.wBitsPerSample = 32;
    format.nBlockAlign = kLoopbackChannels * sizeof(float);
    format.nAvgBytesPerSec = kLoopbackRate * format.nBlockAlign;
    hr = audio->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK | AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM,
                           buffer, 0, &format, nullptr);
    if (SUCCEEDED(hr)) {
        client = std::move(audio);
    }
    return hr;
}

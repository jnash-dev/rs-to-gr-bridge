// GR6AudioProbe - injected into Guitar Rig 6 to log its WASAPI endpoint usage.
#define _WIN32_WINNT 0x0A00
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <objbase.h>
#include <propsys.h>
#include <propkey.h>
#include <functiondiscoverykeys_devpkey.h>
#include <string>
#include <fstream>
#include <mutex>
#include <vector>

EXTERN_C const CLSID CLSID_MMDeviceEnumerator = {
    0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
EXTERN_C const IID IID_IMMDeviceEnumerator = {
    0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
EXTERN_C const IID IID_IAudioClient = {
    0x1CB9AD4C, 0xDBFA, 0x4C32, {0xB1, 0x78, 0xC2, 0xF5, 0x68, 0xA7, 0x03, 0xB2}};
EXTERN_C const IID IID_IAudioClient3 = {
    0x7ED4EE07, 0x8E67, 0x4CD4, {0x8C, 0x1A, 0x2B, 0x7A, 0x59, 0x87, 0xAD, 0x42}};

namespace {

std::mutex g_logMutex;

std::wstring logPath() {
    wchar_t dir[MAX_PATH]{};
    GetTempPathW(MAX_PATH, dir);
    return std::wstring(dir) + L"gr6_audio_probe.log";
}

void logLine(const std::wstring& line) {
    std::lock_guard<std::mutex> lock(g_logMutex);
    std::wofstream out(logPath(), std::ios::app);
    out << line << L'\n';
}

std::wstring guidString(REFIID id) {
    wchar_t buf[64]{};
    StringFromGUID2(id, buf, 64);
    return buf;
}

std::wstring deviceInfo(IMMDevice* device) {
    if (!device) return L"(null)";
    std::wstring id;
    LPWSTR raw = nullptr;
    if (SUCCEEDED(device->GetId(&raw)) && raw) {
        id = raw;
        CoTaskMemFree(raw);
    }
    std::wstring name;
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(device->OpenPropertyStore(STGM_READ, &store)) && store) {
        PROPVARIANT pv;
        PropVariantInit(&pv);
        if (SUCCEEDED(store->GetValue(PKEY_Device_FriendlyName, &pv)) &&
            pv.vt == VT_LPWSTR && pv.pwszVal) {
            name = pv.pwszVal;
        }
        PropVariantClear(&pv);
        store->Release();
    }
    return name + L" [" + id + L"]";
}

using GetDefaultFn = HRESULT(STDMETHODCALLTYPE*)(
    IMMDeviceEnumerator*, EDataFlow, ERole, IMMDevice**);
using ActivateFn = HRESULT(STDMETHODCALLTYPE*)(
    IMMDevice*, REFIID, DWORD, PROPVARIANT*, void**);
using InitFn = HRESULT(STDMETHODCALLTYPE*)(
    IAudioClient*, AUDCLNT_SHAREMODE, DWORD, REFERENCE_TIME,
    REFERENCE_TIME, const WAVEFORMATEX*, const GUID*);
using SharedInitFn = HRESULT(STDMETHODCALLTYPE*)(
    void*, DWORD, UINT32, const WAVEFORMATEX*, const GUID*);
using GetServiceFn = HRESULT(STDMETHODCALLTYPE*)(void*, REFIID, void**);

GetDefaultFn realGetDefault = nullptr;
ActivateFn realActivate = nullptr;
InitFn realInitialize = nullptr;
SharedInitFn realInitShared = nullptr;
GetServiceFn realGetService = nullptr;
std::vector<void*> patchedClientVtables;
void patchClientVtable(void* clientObject, const wchar_t* label);

HRESULT STDMETHODCALLTYPE hookGetDefault(IMMDeviceEnumerator* self,
                                          EDataFlow flow, ERole role,
                                          IMMDevice** out) {
    logLine(L"GetDefaultAudioEndpoint flow=" + std::to_wstring((int)flow) +
            L" role=" + std::to_wstring((int)role));
    HRESULT hr = realGetDefault(self, flow, role, out);
    if (SUCCEEDED(hr) && out && *out) {
        logLine(L"  -> " + deviceInfo(*out));
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE hookActivate(IMMDevice* self, REFIID iid,
                                       DWORD context, PROPVARIANT* param,
                                       void** out) {
    logLine(L"IMMDevice::Activate iid=" + guidString(iid) +
            L" device=" + deviceInfo(self));
    HRESULT hr = realActivate(self, iid, context, param, out);
    logLine(L"  hr=" + std::to_wstring(hr));
    if (SUCCEEDED(hr) && out && *out &&
        (IsEqualIID(iid, IID_IAudioClient) ||
         IsEqualIID(iid, IID_IAudioClient3))) {
        patchClientVtable(*out, L"DynamicInitialize");
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE hookInitialize(
    IAudioClient* self, AUDCLNT_SHAREMODE mode, DWORD flags,
    REFERENCE_TIME duration, REFERENCE_TIME periodicity,
    const WAVEFORMATEX* format, const GUID* session) {
    std::wstring info = L"IAudioClient::Initialize mode=" +
                        std::to_wstring((int)mode) + L" flags=" +
                        std::to_wstring(flags);
    if (format) {
        info += L" format: ch=" + std::to_wstring(format->nChannels) +
                L" rate=" + std::to_wstring(format->nSamplesPerSec) +
                L" bits=" + std::to_wstring(format->wBitsPerSample);
    }
    logLine(info);
    HRESULT hr = realInitialize(self, mode, flags, duration, periodicity,
                                format, session);
    logLine(L"  hr=" + std::to_wstring(hr));
    return hr;
}

HRESULT STDMETHODCALLTYPE hookInitShared(void* self, DWORD flags,
                                          UINT32 period,
                                          const WAVEFORMATEX* format,
                                          const GUID* session) {
    std::wstring info = L"IAudioClient3::InitializeSharedAudioStream flags=" +
                        std::to_wstring(flags) + L" period=" +
                        std::to_wstring(period);
    if (format) {
        info += L" ch=" + std::to_wstring(format->nChannels) +
                L" rate=" + std::to_wstring(format->nSamplesPerSec) +
                L" bits=" + std::to_wstring(format->wBitsPerSample);
    }
    logLine(info);
    HRESULT hr = realInitShared(self, flags, period, format, session);
    logLine(L"  hr=" + std::to_wstring(hr));
    return hr;
}

HRESULT STDMETHODCALLTYPE hookGetService(void* self, REFIID iid,
                                          void** out) {
    logLine(L"IAudioClient::GetService iid=" + guidString(iid));
    HRESULT hr = realGetService(self, iid, out);
    logLine(L"  hr=" + std::to_wstring(hr));
    return hr;
}

void** vtableOf(void* object) {
    return *reinterpret_cast<void***>(object);
}

void patchSlot(void** table, int slot, void* hook, void** original,
               const wchar_t* label) {
    void** address = &table[slot];
    DWORD oldProtect = 0;
    if (VirtualProtect(address, sizeof(void*), PAGE_READWRITE, &oldProtect)) {
        *original = *address;
        *address = hook;
        DWORD ignored = 0;
        VirtualProtect(address, sizeof(void*), oldProtect, &ignored);
        FlushInstructionCache(GetCurrentProcess(), address, sizeof(void*));
        logLine(std::wstring(label) + L" slot " + std::to_wstring(slot) +
                L" patched at " +
                std::to_wstring(reinterpret_cast<uintptr_t>(address)));
    } else {
        logLine(std::wstring(label) + L" patch FAILED");
    }
}

void patchClientVtable(void* clientObject, const wchar_t* label) {
    if (!clientObject) return;
    void** table = vtableOf(clientObject);
    logLine(std::wstring(label) + L" check vtable=" +
            std::to_wstring(reinterpret_cast<uintptr_t>(table)));
    for (void* existing : patchedClientVtables) {
        if (existing == table) return;
    }
    patchedClientVtables.push_back(table);
    patchSlot(table, 3, reinterpret_cast<void*>(&hookInitialize),
              reinterpret_cast<void**>(&realInitialize), label);
    patchSlot(table, 19, reinterpret_cast<void*>(&hookInitShared),
              reinterpret_cast<void**>(&realInitShared), L"SharedInit");
    patchSlot(table, 14, reinterpret_cast<void*>(&hookGetService),
              reinterpret_cast<void**>(&realGetService), L"GetService");
}

void installHooks() {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    logLine(L"--- GR6AudioProbe attached, pid=" +
            std::to_wstring(GetCurrentProcessId()) + L" ---");

    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(CLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                IID_IMMDeviceEnumerator,
                                reinterpret_cast<void**>(&enumerator)))) {
        logLine(L"CoCreateInstance failed");
        return;
    }
    IMMDevice* device = nullptr;
    if (FAILED(enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia,
                                                   &device))) {
        logLine(L"GetDefaultAudioEndpoint failed");
        enumerator->Release();
        return;
    }
    IAudioClient* client = nullptr;
    if (FAILED(device->Activate(IID_IAudioClient, CLSCTX_ALL, nullptr,
                                reinterpret_cast<void**>(&client)))) {
        logLine(L"Activate IAudioClient failed");
        device->Release();
        enumerator->Release();
        return;
    }

    patchSlot(vtableOf(enumerator), 4,
              reinterpret_cast<void*>(&hookGetDefault),
              reinterpret_cast<void**>(&realGetDefault), L"GetDefault");
    patchSlot(vtableOf(device), 3,
              reinterpret_cast<void*>(&hookActivate),
              reinterpret_cast<void**>(&realActivate), L"Activate");
    patchSlot(vtableOf(client), 3,
              reinterpret_cast<void*>(&hookInitialize),
              reinterpret_cast<void**>(&realInitialize), L"Initialize");
    patchSlot(vtableOf(client), 19,
              reinterpret_cast<void*>(&hookInitShared),
              reinterpret_cast<void**>(&realInitShared), L"SharedInit");
    patchSlot(vtableOf(client), 14,
              reinterpret_cast<void*>(&hookGetService),
              reinterpret_cast<void**>(&realGetService), L"GetService");

    patchedClientVtables.push_back(vtableOf(client));
    logLine(L"Hooks installed (GetDefault=4, Activate=3, Initialize=3)");

    client->Release();
    device->Release();
    enumerator->Release();
}

DWORD WINAPI installerThread(LPVOID) {
    installHooks();
    return 0;
}

}  // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        CreateThread(nullptr, 0, installerThread, nullptr, 0, nullptr);
    }
    return TRUE;
}

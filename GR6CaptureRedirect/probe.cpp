// GR6CaptureRedirect - injected into Guitar Rig 6 before audio init.
// Redirects WASAPI *capture* endpoint activation to the Rocksmith USB Guitar
// Adapter while leaving render endpoints (Realtek speakers, shared mode)
// untouched. This gives Guitar Rig guitar input + shared speakers output.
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
    return std::wstring(dir) + L"gr6_capture_redirect.log";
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
    LPWSTR raw = nullptr;
    std::wstring id;
    if (SUCCEEDED(device->GetId(&raw)) && raw) {
        id = raw;
        CoTaskMemFree(raw);
    }
    LPWSTR name = nullptr;
    IPropertyStore* store = nullptr;
    std::wstring friendly;
    if (SUCCEEDED(device->OpenPropertyStore(STGM_READ, &store)) && store) {
        PROPVARIANT pv;
        PropVariantInit(&pv);
        if (SUCCEEDED(store->GetValue(PKEY_Device_FriendlyName, &pv)) &&
            pv.vt == VT_LPWSTR && pv.pwszVal) {
            friendly = pv.pwszVal;
        }
        PropVariantClear(&pv);
        store->Release();
    }
    return friendly + L" [" + id + L"]";
}

bool isCaptureDevice(IMMDevice* device) {
    LPWSTR id = nullptr;
    if (FAILED(device->GetId(&id)) || !id) return false;
    // WASAPI capture endpoint IDs start with {0.0.1.
    bool capture = (wcsncmp(id, L"{0.0.1.", 7) == 0);
    CoTaskMemFree(id);
    return capture;
}

IMMDevice* gRocksmith = nullptr;

void findRocksmith() {
    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(CLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                 IID_IMMDeviceEnumerator,
                                 reinterpret_cast<void**>(&enumerator)))) {
        logLine(L"findRocksmith: CoCreateInstance failed");
        return;
    }
    IMMDeviceCollection* collection = nullptr;
    if (FAILED(enumerator->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE,
                                               &collection))) {
        logLine(L"findRocksmith: EnumAudioEndpoints failed");
        enumerator->Release();
        return;
    }
    UINT count = 0;
    collection->GetCount(&count);
    logLine(L"findRocksmith: capture endpoints=" + std::to_wstring(count));
    for (UINT i = 0; i < count; ++i) {
        IMMDevice* device = nullptr;
        if (FAILED(collection->Item(i, &device)) || !device) continue;
        logLine(L"  capture " + std::to_wstring(i) + L": " + deviceInfo(device));
        IPropertyStore* store = nullptr;
        std::wstring friendly;
        if (SUCCEEDED(device->OpenPropertyStore(STGM_READ, &store)) && store) {
            PROPVARIANT pv;
            PropVariantInit(&pv);
            if (SUCCEEDED(store->GetValue(PKEY_Device_FriendlyName, &pv)) &&
                pv.vt == VT_LPWSTR && pv.pwszVal) {
                friendly = pv.pwszVal;
            }
            PropVariantClear(&pv);
            store->Release();
        }
        if (friendly.find(L"Rocksmith") != std::wstring::npos ||
            friendly.find(L"rocksmith") != std::wstring::npos) {
            if (gRocksmith) gRocksmith->Release();
            gRocksmith = device;
            device = nullptr;  // keep reference
            logLine(L"  SELECTED Rocksmith: " + deviceInfo(gRocksmith));
            break;
        }
        device->Release();
    }
    collection->Release();
    enumerator->Release();
    if (!gRocksmith) logLine(L"findRocksmith: Rocksmith NOT FOUND");
}

using GetDefaultFn = HRESULT(STDMETHODCALLTYPE*)(
    IMMDeviceEnumerator*, EDataFlow, ERole, IMMDevice**);
using ActivateFn = HRESULT(STDMETHODCALLTYPE*)(
    IMMDevice*, REFIID, DWORD, PROPVARIANT*, void**);
using InitFn = HRESULT(STDMETHODCALLTYPE*)(
    void*, DWORD, DWORD, REFERENCE_TIME, REFERENCE_TIME,
    const WAVEFORMATEX*, const GUID*);
using StartFn = HRESULT(STDMETHODCALLTYPE*)(void*);
using GetServiceFn = HRESULT(STDMETHODCALLTYPE*)(void*, REFIID, void**);

GetDefaultFn realGetDefault = nullptr;
ActivateFn realActivate = nullptr;
InitFn realInitialize = nullptr;
StartFn realStart = nullptr;
GetServiceFn realGetService = nullptr;
std::vector<void*> patchedVtables;

void patchClientVtable(void* client);
void patchSlot(void** table, int slot, void* hook, void** original,
               const wchar_t* label);

HRESULT STDMETHODCALLTYPE hookInitialize(
    void* self, DWORD mode, DWORD flags, REFERENCE_TIME duration,
    REFERENCE_TIME periodicity, const WAVEFORMATEX* format,
    const GUID* session) {
    std::wstring info = L"IAudioClient::Initialize mode=" +
                        std::to_wstring(mode) + L" flags=" + std::to_wstring(flags);
    if (format) {
        info += L" ch=" + std::to_wstring(format->nChannels) +
                L" rate=" + std::to_wstring(format->nSamplesPerSec) +
                L" bits=" + std::to_wstring(format->wBitsPerSample);
    }
    HRESULT hr = realInitialize(self, mode, flags, duration, periodicity,
                                format, session);
    info += L" hr=" + std::to_wstring(hr);
    logLine(info);
    return hr;
}

HRESULT STDMETHODCALLTYPE hookStart(void* self) {
    HRESULT hr = realStart(self);
    logLine(L"IAudioClient::Start hr=" + std::to_wstring(hr));
    return hr;
}

HRESULT STDMETHODCALLTYPE hookGetService(void* self, REFIID iid, void** out) {
    HRESULT hr = realGetService(self, iid, out);
    logLine(L"IAudioClient::GetService " + guidString(iid) +
            L" hr=" + std::to_wstring(hr));
    return hr;
}

using SharedInitFn = HRESULT(STDMETHODCALLTYPE*)(
    void*, DWORD, UINT32, const WAVEFORMATEX*, const GUID*);
SharedInitFn realInitShared = nullptr;

HRESULT STDMETHODCALLTYPE hookInitShared(void* self, DWORD flags,
                                         UINT32 period,
                                         const WAVEFORMATEX* format,
                                         const GUID* session) {
    std::wstring info = L"IAudioClient3::InitializeSharedAudioStream flags=" +
                        std::to_wstring(flags) + L" period=" + std::to_wstring(period);
    if (format) {
        info += L" ch=" + std::to_wstring(format->nChannels) +
                L" rate=" + std::to_wstring(format->nSamplesPerSec) +
                L" bits=" + std::to_wstring(format->wBitsPerSample);
    }
    HRESULT hr = realInitShared(self, flags, period, format, session);
    info += L" hr=" + std::to_wstring(hr);
    logLine(info);
    return hr;
}

void patchClientVtable(void* client) {
    if (!client) return;
    void** table = *reinterpret_cast<void***>(client);
    for (void* existing : patchedVtables) {
        if (existing == table) return;
    }
    patchedVtables.push_back(table);
    patchSlot(table, 3, reinterpret_cast<void*>(&hookInitialize),
              reinterpret_cast<void**>(&realInitialize), L"Initialize");
    patchSlot(table, 14, reinterpret_cast<void*>(&hookGetService),
              reinterpret_cast<void**>(&realGetService), L"GetService");
    patchSlot(table, 19, reinterpret_cast<void*>(&hookInitShared),
              reinterpret_cast<void**>(&realInitShared), L"SharedInit");
}

HRESULT STDMETHODCALLTYPE hookGetDefault(IMMDeviceEnumerator* self,
                                         EDataFlow flow, ERole role,
                                         IMMDevice** out) {
    logLine(L"GetDefaultAudioEndpoint flow=" + std::to_wstring((int)flow) +
            L" role=" + std::to_wstring((int)role));
    HRESULT hr = realGetDefault(self, flow, role, out);
    if (SUCCEEDED(hr) && out && *out) {
        logLine(L"  -> " + deviceInfo(*out));
        if (flow == eCapture && gRocksmith) {
            (*out)->Release();
            *out = gRocksmith;
            gRocksmith->AddRef();
            logLine(L"  REDIRECTED capture default -> " + deviceInfo(*out));
        }
    }
    return hr;
}

HRESULT STDMETHODCALLTYPE hookActivate(IMMDevice* self, REFIID iid,
                                       DWORD context, PROPVARIANT* param,
                                       void** out) {
    IMMDevice* target = self;
    if (gRocksmith && isCaptureDevice(self) &&
        (IsEqualIID(iid, IID_IAudioClient) ||
         IsEqualIID(iid, IID_IAudioClient3))) {
        target = gRocksmith;
        logLine(L"Activate REDIRECTED capture -> " + deviceInfo(target));
    } else {
        logLine(L"Activate iid=" + guidString(iid) +
                L" device=" + deviceInfo(self));
    }
    HRESULT hr = realActivate(target, iid, context, param, out);
    logLine(L"  hr=" + std::to_wstring(hr));
    if (SUCCEEDED(hr) && out && *out) patchClientVtable(*out);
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
                L" patched");
    } else {
        logLine(std::wstring(label) + L" patch FAILED");
    }
}

void installHooks() {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    logLine(L"--- GR6CaptureRedirect attached, pid=" +
            std::to_wstring(GetCurrentProcessId()) + L" ---");
    findRocksmith();

    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(CLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                 IID_IMMDeviceEnumerator,
                                 reinterpret_cast<void**>(&enumerator)))) {
        logLine(L"CoCreateInstance enumerator failed");
        return;
    }
    IMMDevice* device = nullptr;
    if (FAILED(enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia,
                                                    &device))) {
        logLine(L"GetDefaultAudioEndpoint render failed");
        enumerator->Release();
        return;
    }
    // Patching one IMMDevice's vtable patches all of them (shared impl).
    patchSlot(vtableOf(enumerator), 4,
              reinterpret_cast<void*>(&hookGetDefault),
              reinterpret_cast<void**>(&realGetDefault), L"GetDefault");
    patchSlot(vtableOf(device), 3,
              reinterpret_cast<void*>(&hookActivate),
              reinterpret_cast<void**>(&realActivate), L"Activate");
    logLine(L"Hooks installed");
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

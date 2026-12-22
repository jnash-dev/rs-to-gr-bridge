//
// GR6AudioBridge
// --------------
// Fixes the "Guitar Rig 6 mutes everything else" problem.
//
// Root cause: Guitar Rig 6 was configured with an exclusive-mode driver
// ("ASIO ASIO4ALL v2" / "WASAPI (Exclusive Mode) ..."). An exclusive client
// owns the audio endpoint, so WASAPI refuses to mix in audio from browsers,
// music players, games, etc.
//
// Fix: point Guitar Rig at a "WASAPI (Shared Mode) <endpoint>" device. In
// shared mode all render clients are mixed by the Windows audio engine, so
// the guitar and the backing track come out of the same endpoint together.
//
// Usage:
//   GR6AudioBridge.exe status        show current GR6 audio device
//   GR6AudioBridge.exe apply         switch GR6 to shared mode (keeps a backup)
//   GR6AudioBridge.exe restore       undo the switch
//   GR6AudioBridge.exe launch        apply, run Guitar Rig 6, leave it patched
//   GR6AudioBridge.exe watch [sec]   keep enforcing shared mode while GR6 runs
//

#define _WIN32_WINNT 0x0A00
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <audiopolicy.h>
#include <objbase.h>
#include <propsys.h>
#include <propkey.h>
#include <functiondiscoverykeys_devpkey.h>
#include <shlwapi.h>

#include <algorithm>
#include <chrono>
#include <cwctype>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

// These two GUIDs live in uuid.lib on some SDKs but not others; define them
// here so the tool links cleanly everywhere.
EXTERN_C const CLSID CLSID_MMDeviceEnumerator = {
    0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
EXTERN_C const IID IID_IMMDeviceEnumerator = {
    0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
EXTERN_C const IID IID_IMMEndpoint = {
    0x1BE09E19, 0x9A31, 0x4987, {0x8A, 0x05, 0x68, 0x12, 0x9E, 0xDC, 0xC1, 0x2A}};
EXTERN_C const IID IID_IAudioClient = {
    0x1CB9AD4C, 0xDBFA, 0x4C32, {0xB1, 0x78, 0xC2, 0xF5, 0x68, 0xA7, 0x03, 0xB2}};
EXTERN_C const IID IID_IAudioSessionManager2 = {
    0x77AA99A0, 0x1BD6, 0x484F, {0x8B, 0xC7, 0x2C, 0x65, 0x4C, 0x9A, 0x9B, 0x6F}};
EXTERN_C const IID IID_IAudioSessionEnumerator = {
    0xE2F5F168, 0x3E68, 0x4BE7, {0x82, 0x59, 0xAF, 0x67, 0x80, 0xC7, 0xC8, 0x4C}};
EXTERN_C const IID IID_IAudioSessionControl2 = {
    0xBFB7FF88, 0x7239, 0x4FC9, {0x8F, 0xA2, 0x07, 0xC9, 0x50, 0xBE, 0x9C, 0x6D}};
EXTERN_C const IID IID_IAudioCaptureClient = {
    0xC8ADBD64, 0xE71E, 0x48A0, {0xA4, 0xDE, 0x18, 0x5C, 0x39, 0x5C, 0xD3, 0x17}};

namespace {

constexpr const wchar_t* kGrKey = L"Software\\Native Instruments\\Guitar Rig 6";
constexpr const wchar_t* kDeviceValue = L"AB2 AudioDevice";
constexpr const wchar_t* kBackupValue = L"AB2 AudioDevice.GR6AudioBridgeBackup";
constexpr const wchar_t* kRateBackup = L"AB2 AudioSampleRate.GR6AudioBridgeBackup";
constexpr const wchar_t* kBlockBackup = L"AB2 AudioBlockSize.GR6AudioBridgeBackup";
const std::wstring kSharedPrefix = L"WASAPI (Shared Mode) ";
constexpr const wchar_t* kProcessName = L"Guitar Rig 6.exe";

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------

std::wstring lower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t c) {
        return static_cast<wchar_t>(std::towlower(c));
    });
    return s;
}

bool contains(const std::wstring& haystack, const std::wstring& needle) {
    return haystack.find(needle) != std::wstring::npos;
}

bool isSharedModeDevice(const std::wstring& device) {
    const std::wstring l = lower(device);
    return contains(l, L"wasapi") && contains(l, L"shared mode") &&
           !contains(l, L"exclusive");
}

bool isExclusiveDevice(const std::wstring& device) {
    const std::wstring l = lower(device);
    return contains(l, L"exclusive") || contains(l, L"asio");
}

void trimTrailingNul(std::wstring& s) {
    while (!s.empty() && s.back() == L'\0') s.pop_back();
}

std::wstring regGetString(HKEY root, const wchar_t* subKey,
                          const wchar_t* valueName) {
    HKEY hk = nullptr;
    if (RegOpenKeyExW(root, subKey, 0, KEY_READ, &hk) != ERROR_SUCCESS) {
        return {};
    }
    DWORD type = 0;
    DWORD size = 0;
    LONG rc = RegQueryValueExW(hk, valueName, nullptr, &type, nullptr, &size);
    std::wstring result;
    if (rc == ERROR_SUCCESS && type == REG_SZ && size >= sizeof(wchar_t)) {
        result.assign(size / sizeof(wchar_t), L'\0');
        rc = RegQueryValueExW(hk, valueName, nullptr, &type,
                              reinterpret_cast<LPBYTE>(result.data()), &size);
        if (rc == ERROR_SUCCESS) {
            trimTrailingNul(result);
        } else {
            result.clear();
        }
    }
    RegCloseKey(hk);
    return result;
}

bool regSetString(HKEY root, const wchar_t* subKey, const wchar_t* valueName,
                  const std::wstring& value) {
    HKEY hk = nullptr;
    LONG rc = RegCreateKeyExW(root, subKey, 0, nullptr, 0,
                              KEY_READ | KEY_WRITE, nullptr, &hk, nullptr);
    if (rc != ERROR_SUCCESS) return false;
    rc = RegSetValueExW(hk, valueName, 0, REG_SZ,
                        reinterpret_cast<const BYTE*>(value.c_str()),
                        static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t)));
    RegCloseKey(hk);
    return rc == ERROR_SUCCESS;
}

DWORD regGetDword(HKEY root, const wchar_t* subKey,
                  const wchar_t* valueName, DWORD fallback = 0) {
    HKEY hk = nullptr;
    DWORD result = fallback;
    if (RegOpenKeyExW(root, subKey, 0, KEY_READ, &hk) == ERROR_SUCCESS) {
        DWORD size = sizeof(result);
        DWORD type = 0;
        RegQueryValueExW(hk, valueName, nullptr, &type,
                         reinterpret_cast<LPBYTE>(&result), &size);
        RegCloseKey(hk);
    }
    return result;
}

void regSetDword(HKEY root, const wchar_t* subKey, const wchar_t* valueName,
                 DWORD value) {
    HKEY hk = nullptr;
    if (RegCreateKeyExW(root, subKey, 0, nullptr, 0, KEY_WRITE, nullptr, &hk,
                        nullptr) == ERROR_SUCCESS) {
        RegSetValueExW(hk, valueName, 0, REG_DWORD,
                       reinterpret_cast<const BYTE*>(&value), sizeof(value));
        RegCloseKey(hk);
    }
}

void regDeleteValue(HKEY root, const wchar_t* subKey,
                    const wchar_t* valueName) {
    HKEY hk = nullptr;
    if (RegOpenKeyExW(root, subKey, 0, KEY_WRITE, &hk) == ERROR_SUCCESS) {
        RegDeleteValueW(hk, valueName);
        RegCloseKey(hk);
    }
}

bool isGrRunning() {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return false;
    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);
    bool found = false;
    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, kProcessName) == 0) {
                found = true;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return found;
}

// ---------------------------------------------------------------------------
// Core Audio: find the endpoint that other apps actually play through.
// ---------------------------------------------------------------------------

std::wstring propertyString(IMMDevice* device, REFPROPERTYKEY key) {
    IPropertyStore* store = nullptr;
    if (FAILED(device->OpenPropertyStore(STGM_READ, &store)) || !store) {
        return {};
    }
    PROPVARIANT pv;
    PropVariantInit(&pv);
    std::wstring value;
    if (SUCCEEDED(store->GetValue(key, &pv)) && pv.vt == VT_LPWSTR &&
        pv.pwszVal) {
        value = pv.pwszVal;
    }
    PropVariantClear(&pv);
    store->Release();
    return value;
}

struct EndpointNames {
    std::wstring friendly;   // e.g. "Speakers (Realtek USB Audio)"
    std::wstring desc;       // e.g. "Realtek USB Audio"
};

EndpointNames defaultRenderEndpoint() {
    EndpointNames result;
    IMMDeviceEnumerator* enumerator = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_MMDeviceEnumerator, nullptr,
                                  CLSCTX_ALL, IID_IMMDeviceEnumerator,
                                  reinterpret_cast<void**>(&enumerator));
    if (FAILED(hr) || !enumerator) return result;

    IMMDevice* device = nullptr;
    hr = enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &device);
    if (SUCCEEDED(hr) && device) {
        result.friendly = propertyString(device, PKEY_Device_FriendlyName);
        result.desc = propertyString(device, PKEY_Device_DeviceDesc);
        device->Release();
    }
    enumerator->Release();
    return result;
}

// All WASAPI Shared Mode device names Guitar Rig already has routing for.
// Reusing one of these is safest because Guitar Rig is known to accept the
// exact spelling.
std::vector<std::wstring> knownSharedDevices() {
    std::vector<std::wstring> devices;
    HKEY hk = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kGrKey, 0, KEY_READ, &hk) !=
        ERROR_SUCCESS) {
        return devices;
    }
    const std::wstring prefix = L"AB2 AudioIO [";
    for (DWORD i = 0; i < 512; ++i) {
        wchar_t name[512]{};
        DWORD needed = 512;
        LONG rc = RegEnumValueW(hk, i, name, &needed, nullptr, nullptr,
                                nullptr, nullptr);
        if (rc == ERROR_NO_MORE_ITEMS) break;
        if (rc != ERROR_SUCCESS) continue;
        const std::wstring raw(name, needed);
        if (raw.compare(0, prefix.size(), prefix) != 0 ||
            raw.size() <= prefix.size() + 1) {
            continue;
        }
        const std::wstring dev =
            raw.substr(prefix.size(), raw.size() - prefix.size() - 1);
        if (isSharedModeDevice(dev)) devices.push_back(dev);
    }
    RegCloseKey(hk);
    // Shorter names are the canonical ones Guitar Rig originally stored
    // (e.g. "Realtek USB Audio" rather than "Speakers (Realtek USB Audio)"),
    // and they carry the full input/output routing we want to keep.
    std::sort(devices.begin(), devices.end(),
              [](const std::wstring& a, const std::wstring& b) {
                  return a.size() < b.size();
              });
    return devices;
}

// Choose the shared-mode device string Guitar Rig expects. Prefer the current
// default output so the guitar is mixed with whatever the user is listening to.
std::wstring chooseSharedDevice() {
    const EndpointNames endpoint = defaultRenderEndpoint();
    const std::vector<std::wstring> known = knownSharedDevices();

    // Match an existing Guitar Rig entry against the live endpoint. Windows
    // often reports "Speakers (Realtek USB Audio)" while Guitar Rig stored
    // just "Realtek USB Audio", so compare as substrings.
    for (const std::wstring& dev : known) {
        const std::wstring base =
            dev.substr(kSharedPrefix.size());
        const std::wstring h = lower(base);
        const std::wstring f = lower(endpoint.friendly);
        const std::wstring d = lower(endpoint.desc);
        if ((!h.empty() && contains(f, h)) || (!h.empty() && contains(d, h)) ||
            (!f.empty() && contains(h, f)) || (!d.empty() && contains(h, d))) {
            return dev;
        }
    }

    if (!endpoint.friendly.empty()) return kSharedPrefix + endpoint.friendly;
    if (!endpoint.desc.empty()) return kSharedPrefix + endpoint.desc;
    if (!known.empty()) return known.front();
    return {};
}

// Give the newly selected device a sane output routing if it has none yet.
// (Matches the user's existing ASIO4ALL setup: stereo outputs 0/1.)
void ensureRouting(const std::wstring& device) {
    if (device.empty()) return;
    const std::wstring valueName =
        L"AB2 AudioIO [" + device + L"]";
    const std::wstring existing =
        regGetString(HKEY_CURRENT_USER, kGrKey, valueName.c_str());
    if (existing.empty()) {
        regSetString(HKEY_CURRENT_USER, kGrKey, valueName.c_str(),
                     L"O0 0,O1 1,");
    }
}

struct FormatInfo {
    int channels = 0;
    DWORD sampleRate = 0;
};

FormatInfo mixFormat(IMMDevice* device) {
    FormatInfo result;
    IAudioClient* client = nullptr;
    if (FAILED(device->Activate(IID_IAudioClient, CLSCTX_ALL, nullptr,
                                reinterpret_cast<void**>(&client))) ||
        !client) {
        return result;
    }
    WAVEFORMATEX* format = nullptr;
    if (SUCCEEDED(client->GetMixFormat(&format)) && format) {
        result.channels = format->nChannels;
        result.sampleRate = format->nSamplesPerSec;
        CoTaskMemFree(format);
    }
    client->Release();
    return result;
}

FormatInfo defaultFormat(EDataFlow flow) {
    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(CLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                IID_IMMDeviceEnumerator,
                                reinterpret_cast<void**>(&enumerator))) ||
        !enumerator) {
        return {};
    }
    IMMDevice* device = nullptr;
    FormatInfo result;
    if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(flow, eMultimedia,
                                                      &device)) &&
        device) {
        result = mixFormat(device);
        device->Release();
    }
    enumerator->Release();
    return result;
}

// Normalise the channel map and sample rate to the real shared-mode formats.
// Stale entries (e.g. 4 inputs / outputs on channels 4-5, or 192 kHz) make
// Guitar Rig open the stream with invalid channel indices -> silent input.
void fixInputSettings(const std::wstring& device, bool quiet = false) {
    if (device.empty() || !isSharedModeDevice(device)) return;

    const FormatInfo out = defaultFormat(eRender);
    const FormatInfo in = defaultFormat(eCapture);

    std::wstring mapping;
    if (in.channels >= 2) mapping += L"I0 0,I1 1,";
    else if (in.channels == 1) mapping += L"I0 0,";
    if (out.channels >= 2) mapping += L"O0 0,O1 1,";
    else if (out.channels == 1) mapping += L"O0 0,";
    if (mapping.empty()) mapping = L"I0 0,I1 1,O0 0,O1 1,";

    const std::wstring ioName = L"AB2 AudioIO [" + device + L"]";
    const std::wstring ioOld =
        regGetString(HKEY_CURRENT_USER, kGrKey, ioName.c_str());
    const std::wstring ioBackupName = ioName + L".GR6AudioBridgeBackup";
    if (regGetString(HKEY_CURRENT_USER, kGrKey, ioBackupName.c_str()).empty()) {
        regSetString(HKEY_CURRENT_USER, kGrKey, ioBackupName.c_str(), ioOld);
    }
    regSetString(HKEY_CURRENT_USER, kGrKey, ioName.c_str(), mapping);

    if (out.sampleRate != 0) {
        DWORD currentRate = 0;
        DWORD currentBlock = 0;
        HKEY hk = nullptr;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, kGrKey, 0, KEY_READ, &hk) ==
            ERROR_SUCCESS) {
            DWORD size = sizeof(currentRate);
            DWORD type = 0;
            RegQueryValueExW(hk, L"AB2 AudioSampleRate", nullptr, &type,
                             reinterpret_cast<LPBYTE>(&currentRate), &size);
            size = sizeof(currentBlock);
            RegQueryValueExW(hk, L"AB2 AudioBlockSize", nullptr, &type,
                             reinterpret_cast<LPBYTE>(&currentBlock), &size);
            RegCloseKey(hk);
        }
        if (currentRate != out.sampleRate) {
            const DWORD backupRate = currentRate ? currentRate : 48000;
            DWORD rateExists = 0;
            HKEY key = nullptr;
            if (RegOpenKeyExW(HKEY_CURRENT_USER, kGrKey, 0, KEY_READ, &key) ==
                ERROR_SUCCESS) {
                DWORD size = sizeof(rateExists);
                DWORD type = 0;
                rateExists = (RegQueryValueExW(key, kRateBackup, nullptr,
                                               &type, nullptr, &size) ==
                              ERROR_SUCCESS);
                RegCloseKey(key);
            }
            if (RegCreateKeyExW(HKEY_CURRENT_USER, kGrKey, 0, nullptr, 0,
                                KEY_WRITE, nullptr, &key, nullptr) ==
                ERROR_SUCCESS) {
                if (!rateExists) {
                    RegSetValueExW(key, kRateBackup, 0, REG_DWORD,
                                   reinterpret_cast<const BYTE*>(&backupRate),
                                   sizeof(backupRate));
                    RegSetValueExW(key, kBlockBackup, 0, REG_DWORD,
                                   reinterpret_cast<const BYTE*>(
                                       &currentBlock),
                                   sizeof(currentBlock));
                }
                RegSetValueExW(key, L"AB2 AudioSampleRate", 0, REG_DWORD,
                               reinterpret_cast<const BYTE*>(&out.sampleRate),
                               sizeof(out.sampleRate));
                const DWORD block = (out.sampleRate / 100) * 1;  // 10 ms
                RegSetValueExW(key, L"AB2 AudioBlockSize", 0, REG_DWORD,
                               reinterpret_cast<const BYTE*>(&block),
                               sizeof(block));
                RegCloseKey(key);
            }
        }
    }

    if (!quiet) {
        std::wcout << L"Input/output normalised for shared mode:\n"
                   << L"  capture: " << in.channels << L" ch, render: "
                   << out.channels << L" ch @ " << out.sampleRate << L" Hz\n"
                   << L"  channel map: " << mapping << L'\n';
    }
}

// ---------------------------------------------------------------------------
// Diagnostics: can a hidden/virtual capture endpoint actually be opened?
// ---------------------------------------------------------------------------

void probeCapture(const std::wstring& id) {
    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(CLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                IID_IMMDeviceEnumerator,
                                reinterpret_cast<void**>(&enumerator))) ||
        !enumerator) {
        std::wcerr << L"CoCreateInstance failed\n";
        return;
    }
    IMMDevice* device = nullptr;
    HRESULT hr = enumerator->GetDevice(id.c_str(), &device);
    enumerator->Release();
    if (FAILED(hr) || !device) {
        std::wcerr << L"GetDevice failed: 0x" << std::hex << hr << L'\n';
        return;
    }
    std::wcout << L"Endpoint: " << propertyString(device, PKEY_Device_FriendlyName)
               << L'\n';

    ::IAudioClient* client = nullptr;
    hr = device->Activate(IID_IAudioClient, CLSCTX_ALL, nullptr,
                          reinterpret_cast<void**>(&client));
    device->Release();
    if (FAILED(hr) || !client) {
        std::wcerr << L"Activate failed: 0x" << std::hex << hr << L'\n';
        return;
    }
    WAVEFORMATEX* format = nullptr;
    hr = client->GetMixFormat(&format);
    if (FAILED(hr) || !format) {
        std::wcerr << L"GetMixFormat failed: 0x" << std::hex << hr << L'\n';
        client->Release();
        return;
    }
    std::wcout << L"Mix format: " << format->nChannels << L" ch, "
               << format->nSamplesPerSec << L" Hz, "
               << format->wBitsPerSample << L" bit\n";

    hr = client->Initialize(AUDCLNT_SHAREMODE_SHARED, 0, 300000, 0,
                            format, nullptr);
    CoTaskMemFree(format);
    std::wcout << L"Initialize: 0x" << std::hex << hr << L'\n';
    if (FAILED(hr)) {
        client->Release();
        return;
    }
    ::IAudioCaptureClient* capture = nullptr;
    hr = client->GetService(IID_IAudioCaptureClient,
                            reinterpret_cast<void**>(&capture));
    std::wcout << L"GetService(capture): 0x" << std::hex << hr << L'\n';
    if (SUCCEEDED(hr) && capture) {
        client->Start();
        DWORD64 frames = 0;
        DWORD packets = 0;
        const DWORD end = GetTickCount() + 2000;
        while (GetTickCount() < end) {
            UINT32 packet = 0;
            if (FAILED(capture->GetNextPacketSize(&packet))) break;
            if (packet == 0) {
                Sleep(10);
                continue;
            }
            BYTE* data = nullptr;
            UINT32 count = 0;
            DWORD flags = 0;
            if (SUCCEEDED(capture->GetBuffer(&data, &count, &flags,
                                             nullptr, nullptr))) {
                frames += count;
                packets++;
                capture->ReleaseBuffer(count);
            }
        }
        client->Stop();
        std::wcout << L"Captured " << frames << L" frames in " << packets
                   << L" packets over 2 seconds\n";
        capture->Release();
    }
    client->Release();
}

// ---------------------------------------------------------------------------
// Diagnostics: which process is using which endpoint right now?
// ---------------------------------------------------------------------------

std::wstring processNameFromPid(DWORD pid) {
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return {};
    wchar_t buffer[MAX_PATH]{};
    DWORD size = MAX_PATH;
    std::wstring name;
    if (QueryFullProcessImageNameW(h, 0, buffer, &size)) {
        name = PathFindFileNameW(buffer);
    }
    CloseHandle(h);
    return name;
}

void listSessions() {
    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(CLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                IID_IMMDeviceEnumerator,
                                reinterpret_cast<void**>(&enumerator))) ||
        !enumerator) {
        return;
    }
    IMMDeviceCollection* collection = nullptr;
    if (FAILED(enumerator->EnumAudioEndpoints(eAll, DEVICE_STATE_ACTIVE,
                                              &collection)) ||
        !collection) {
        enumerator->Release();
        return;
    }
    UINT count = 0;
    collection->GetCount(&count);
    std::wcout << L"Live audio sessions by endpoint:\n";
    for (UINT i = 0; i < count; ++i) {
        IMMDevice* device = nullptr;
        if (FAILED(collection->Item(i, &device)) || !device) continue;
        const std::wstring name =
            propertyString(device, PKEY_Device_FriendlyName);
        IAudioSessionManager2* manager = nullptr;
        if (SUCCEEDED(device->Activate(IID_IAudioSessionManager2, CLSCTX_ALL,
                                       nullptr,
                                       reinterpret_cast<void**>(&manager))) &&
            manager) {
            IAudioSessionEnumerator* sessions = nullptr;
            if (SUCCEEDED(manager->GetSessionEnumerator(&sessions)) &&
                sessions) {
                int sessionCount = 0;
                sessions->GetCount(&sessionCount);
                for (int s = 0; s < sessionCount; ++s) {
                    IAudioSessionControl* control = nullptr;
                    if (FAILED(sessions->GetSession(s, &control)) || !control)
                        continue;
                    IAudioSessionControl2* control2 = nullptr;
                    if (SUCCEEDED(control->QueryInterface(
                            IID_IAudioSessionControl2,
                            reinterpret_cast<void**>(&control2))) &&
                        control2) {
                        DWORD pid = 0;
                        control2->GetProcessId(&pid);
                        const std::wstring proc = processNameFromPid(pid);
                        if (!proc.empty()) {
                            std::wcout << L"  " << name << L" <- " << proc
                                       << L" (pid " << pid << L")\n";
                        }
                        control2->Release();
                    }
                    control->Release();
                }
                sessions->Release();
            }
            manager->Release();
        }
        device->Release();
    }
    collection->Release();
    enumerator->Release();
}

// ---------------------------------------------------------------------------
// Diagnostics: list live Windows audio endpoints and their channel counts.
// ---------------------------------------------------------------------------

void listDevices() {
    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(CLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                IID_IMMDeviceEnumerator,
                                reinterpret_cast<void**>(&enumerator))) ||
        !enumerator) {
        std::wcerr << L"Could not create MMDeviceEnumerator.\n";
        return;
    }

    std::wstring defRender;
    std::wstring defCapture;
    const EDataFlow flows[] = {eRender, eCapture};
    std::wstring* defaults[] = {&defRender, &defCapture};
    for (int i = 0; i < 2; ++i) {
        IMMDevice* d = nullptr;
        if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(flows[i],
                                                          eMultimedia, &d)) &&
            d) {
            *defaults[i] = propertyString(d, PKEY_Device_FriendlyName);
            d->Release();
        }
    }

    IMMDeviceCollection* collection = nullptr;
    if (FAILED(enumerator->EnumAudioEndpoints(eAll, DEVICE_STATE_ACTIVE,
                                              &collection)) ||
        !collection) {
        enumerator->Release();
        return;
    }
    UINT count = 0;
    collection->GetCount(&count);
    std::wcout << L"Active audio endpoints (default marked with *):\n";
    for (UINT i = 0; i < count; ++i) {
        IMMDevice* device = nullptr;
        if (FAILED(collection->Item(i, &device)) || !device) continue;
        const std::wstring name =
            propertyString(device, PKEY_Device_FriendlyName);
        const std::wstring desc =
            propertyString(device, PKEY_Device_DeviceDesc);
        EDataFlow flow = eAll;
        IMMEndpoint* endpoint = nullptr;
        HRESULT hrQi = device->QueryInterface(IID_IMMEndpoint,
                                              reinterpret_cast<void**>(
                                                  &endpoint));
        if (SUCCEEDED(hrQi) && endpoint) {
            endpoint->GetDataFlow(&flow);
            endpoint->Release();
        }
        LPWSTR idRaw = nullptr;
        std::wstring id;
        if (SUCCEEDED(device->GetId(&idRaw)) && idRaw) {
            id = idRaw;
            CoTaskMemFree(idRaw);
        }
        // Fallback: classify via MMDevices registry paths.
        if (flow == eAll && !id.empty()) {
            const std::wstring guid = id.substr(id.find_last_of(L'{'));
            if (!guid.empty()) {
                std::wstring path =
                    L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\"
                    L"MMDevices\\Audio\\Render\\" + guid;
                HKEY hk = nullptr;
                if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, path.c_str(), 0,
                                  KEY_READ, &hk) == ERROR_SUCCESS) {
                    flow = eRender;
                    RegCloseKey(hk);
                } else {
                    path = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\"
                           L"MMDevices\\Audio\\Capture\\" + guid;
                    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, path.c_str(), 0,
                                      KEY_READ, &hk) == ERROR_SUCCESS) {
                        flow = eCapture;
                        RegCloseKey(hk);
                    }
                }
            }
        }
        int channels = -1;
        IAudioClient* client = nullptr;
        if (SUCCEEDED(device->Activate(IID_IAudioClient, CLSCTX_ALL, nullptr,
                                       reinterpret_cast<void**>(&client))) &&
            client) {
            WAVEFORMATEX* format = nullptr;
            if (SUCCEEDED(client->GetMixFormat(&format)) && format) {
                channels = format->nChannels;
                CoTaskMemFree(format);
            }
            client->Release();
        }
        const bool isDefault =
            (flow == eRender) ? (name == defRender) : (name == defCapture);
        std::wcout << (isDefault ? L" * " : L"   ")
                   << (flow == eRender ? L"[OUT] " : L"[IN ] ")
                   << name << L"  (desc: " << desc << L", ch: "
                   << channels << L", id: " << id << L")\n";
        device->Release();
    }
    collection->Release();
    enumerator->Release();
}

// ---------------------------------------------------------------------------
// Commands
// ---------------------------------------------------------------------------

std::wstring currentDevice() {
    return regGetString(HKEY_CURRENT_USER, kGrKey, kDeviceValue);
}

void printStatus() {
    const std::wstring dev = currentDevice();
    std::wcout << L"Guitar Rig 6 audio device: "
               << (dev.empty() ? L"(not configured)" : dev) << L'\n';
    if (dev.empty()) return;
    if (isSharedModeDevice(dev)) {
        std::wcout << L"Mode: SHARED - other apps can play at the same time.\n";
    } else if (isExclusiveDevice(dev)) {
        std::wcout << L"Mode: EXCLUSIVE - this is why other apps go silent.\n";
    } else {
        std::wcout << L"Mode: unknown.\n";
    }
    const std::wstring backup =
        regGetString(HKEY_CURRENT_USER, kGrKey, kBackupValue);
    if (!backup.empty()) {
        std::wcout << L"Saved original device: " << backup << L'\n';
    }
    std::wcout << L"Guitar Rig running: " << (isGrRunning() ? L"yes" : L"no")
               << L'\n';
}

bool apply(bool quiet = false) {
    const std::wstring current = currentDevice();
    const std::wstring target = chooseSharedDevice();
    if (target.empty()) {
        std::wcerr << L"Could not find a usable shared-mode audio endpoint.\n";
        return false;
    }
    if (isSharedModeDevice(current)) {
        if (!quiet) {
            std::wcout << L"Already in shared mode: " << current << L'\n';
        }
        // Make sure routing exists even if already shared, and repair a
        // stale channel map / sample rate left behind by a previous driver.
        ensureRouting(current);
        fixInputSettings(current, quiet);
        return true;
    }

    // Keep the very first original device for a clean restore.
    const std::wstring backup =
        regGetString(HKEY_CURRENT_USER, kGrKey, kBackupValue);
    if (backup.empty() && !current.empty()) {
        regSetString(HKEY_CURRENT_USER, kGrKey, kBackupValue, current);
    }

    if (!regSetString(HKEY_CURRENT_USER, kGrKey, kDeviceValue, target)) {
        std::wcerr << L"Failed to write Guitar Rig 6 registry settings.\n";
        return false;
    }
    ensureRouting(target);
    fixInputSettings(target, quiet);

    if (!quiet) {
        std::wcout << L"Patched Guitar Rig 6 audio device:\n"
                   << L"  from: " << (current.empty() ? L"(none)" : current)
                   << L"\n  to:   " << target << L'\n';
    }
    return true;
}

bool restore() {
    const std::wstring current = currentDevice();
    const std::wstring backup =
        regGetString(HKEY_CURRENT_USER, kGrKey, kBackupValue);
    if (backup.empty()) {
        std::wcerr << L"No saved original device to restore.\n";
        return false;
    }
    if (!regSetString(HKEY_CURRENT_USER, kGrKey, kDeviceValue, backup)) {
        std::wcerr << L"Failed to restore Guitar Rig 6 settings.\n";
        return false;
    }
    regDeleteValue(HKEY_CURRENT_USER, kGrKey, kBackupValue);

    // Restore the channel map and rate we changed for shared mode.
    const std::wstring ioName = L"AB2 AudioIO [" + current + L"]";
    const std::wstring ioBackup = regGetString(
        HKEY_CURRENT_USER, kGrKey, (ioName + L".GR6AudioBridgeBackup").c_str());
    if (!ioBackup.empty()) {
        regSetString(HKEY_CURRENT_USER, kGrKey, ioName.c_str(), ioBackup);
        regDeleteValue(HKEY_CURRENT_USER, kGrKey,
                       (ioName + L".GR6AudioBridgeBackup").c_str());
    }
    if (regGetDword(HKEY_CURRENT_USER, kGrKey, kRateBackup, 0) != 0) {
        regSetDword(HKEY_CURRENT_USER, kGrKey, L"AB2 AudioSampleRate",
                    regGetDword(HKEY_CURRENT_USER, kGrKey, kRateBackup, 48000));
        regSetDword(HKEY_CURRENT_USER, kGrKey, L"AB2 AudioBlockSize",
                    regGetDword(HKEY_CURRENT_USER, kGrKey, kBlockBackup, 512));
        regDeleteValue(HKEY_CURRENT_USER, kGrKey, kRateBackup);
        regDeleteValue(HKEY_CURRENT_USER, kGrKey, kBlockBackup);
    }

    std::wcout << L"Restored Guitar Rig 6 audio device to: " << backup << L'\n';
    return true;
}

std::wstring findGuitarRigExe(const std::wstring& overridePath) {
    if (!overridePath.empty()) return overridePath;
    std::wstring path;
    DWORD size = MAX_PATH;
    std::vector<wchar_t> buf(size);
    LONG rc = RegQueryValueExW(HKEY_LOCAL_MACHINE,
                               L"SOFTWARE\\Native Instruments\\Guitar Rig 6",
                               nullptr, nullptr, nullptr, &size);
    if (rc == ERROR_SUCCESS && size > sizeof(wchar_t)) {
        buf.assign(size / sizeof(wchar_t) + 1, L'\0');
        DWORD type = 0;
        if (RegQueryValueExW(HKEY_LOCAL_MACHINE,
                             L"SOFTWARE\\Native Instruments\\Guitar Rig 6",
                             nullptr, &type,
                             reinterpret_cast<LPBYTE>(buf.data()),
                             &size) == ERROR_SUCCESS) {
            path = buf.data();
            trimTrailingNul(path);
        }
    }
    if (!path.empty() && PathFileExistsW(path.c_str())) return path;

    const wchar_t* candidates[] = {
        L"C:\\Program Files\\Native Instruments\\Guitar Rig 6\\Guitar Rig 6.exe",
        L"C:\\Program Files (x86)\\Native Instruments\\Guitar Rig 6\\Guitar Rig 6.exe",
    };
    for (const wchar_t* c : candidates) {
        if (PathFileExistsW(c)) return c;
    }
    return {};
}

int launch(const std::wstring& exeOverride) {
    if (!apply()) return 1;
    const std::wstring exe = findGuitarRigExe(exeOverride);
    if (exe.empty()) {
        std::wcerr << L"Guitar Rig 6.exe not found.\n";
        return 1;
    }
    std::wcout << L"Launching: " << exe << L'\n';
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    std::wstring cmd = L"\"" + exe + L"\"";
    std::vector<wchar_t> mutableCmd(cmd.begin(), cmd.end());
    mutableCmd.push_back(L'\0');
    if (!CreateProcessW(exe.c_str(), mutableCmd.data(), nullptr, nullptr,
                        FALSE, 0, nullptr, nullptr, &si, &pi)) {
        std::wcerr << L"CreateProcess failed (" << GetLastError() << L").\n";
        return 1;
    }
    CloseHandle(pi.hThread);
    std::wcout << L"Guitar Rig started with shared audio. Waiting for it to "
                  L"exit...\n";
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hProcess);
    return 0;
}

int watch(int intervalSeconds) {
    if (intervalSeconds < 1) intervalSeconds = 3;
    std::wcout << L"Watching Guitar Rig 6 audio mode every "
               << intervalSeconds << L"s. Press Ctrl+C to stop.\n";
    for (;;) {
        if (isGrRunning()) {
            const std::wstring dev = currentDevice();
            if (!isSharedModeDevice(dev)) {
                std::wcout << L"Guitar Rig reverted to exclusive mode; "
                              L"re-patching...\n";
                apply(true);
            }
        }
        std::this_thread::sleep_for(
            std::chrono::seconds(intervalSeconds));
    }
}

int usage() {
    std::wcout
        << L"GR6AudioBridge - make Guitar Rig 6 share its audio output\n\n"
        << L"Usage: GR6AudioBridge.exe [command] [options]\n\n"
        << L"Commands:\n"
        << L"  status              Show the current Guitar Rig audio device\n"
        << L"  devices             List live audio endpoints and channel counts\n"
        << L"  sessions            Show which apps are using which endpoint\n"
        << L"  probecapture <id>   Test whether an endpoint can be captured\n"
        << L"  apply               Switch to shared mode + fix input mapping\n"
        << L"  fixinput            Re-apply just the input/rate mapping fix\n"
        << L"  restore             Restore the original audio device\n"
        << L"  launch [--exe PATH] Patch, start Guitar Rig 6, wait for exit\n"
        << L"  watch [seconds]     Re-apply whenever GR6 reverts to exclusive\n"
        << L"  help                Show this help\n";
    return 0;
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    std::wstring command = L"apply";
    std::wstring exeOverride;
    std::wstring probeId;
    int interval = 3;

    for (int i = 1; i < argc; ++i) {
        const std::wstring arg = argv[i];
        if (arg == L"status" || arg == L"devices" || arg == L"sessions" ||
            arg == L"probecapture" || arg == L"apply" || arg == L"fixinput" ||
            arg == L"restore" || arg == L"launch" || arg == L"watch" ||
            arg == L"help") {
            command = arg;
        } else if (arg == L"--exe" && i + 1 < argc) {
            exeOverride = argv[++i];
        } else if (command == L"probecapture") {
            probeId = arg;
        } else if (command == L"watch") {
            try {
                interval = std::stoi(arg);
            } catch (...) {
                // ignore bad interval
            }
        } else {
            std::wcerr << L"Unknown option: " << arg << L'\n';
            CoUninitialize();
            return 2;
        }
    }

    int rc = 0;
    if (command == L"status") {
        printStatus();
    } else if (command == L"devices") {
        listDevices();
    } else if (command == L"sessions") {
        listSessions();
    } else if (command == L"probecapture") {
        if (probeId.empty()) {
            std::wcerr << L"Usage: probecapture <endpoint-id>\n";
            rc = 2;
        } else {
            probeCapture(probeId);
        }
    } else if (command == L"fixinput") {
        fixInputSettings(currentDevice());
    } else if (command == L"apply") {
        rc = apply() ? 0 : 1;
    } else if (command == L"restore") {
        rc = restore() ? 0 : 1;
    } else if (command == L"launch") {
        rc = launch(exeOverride);
    } else if (command == L"watch") {
        rc = watch(interval);
    } else {
        rc = usage();
    }

    CoUninitialize();
    return rc;
}

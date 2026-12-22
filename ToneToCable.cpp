#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <functiondiscoverykeys_devpkey.h>
#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "uuid.lib")
struct ComInit {
    HRESULT hr;
    ComInit() {
        hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    }
    ~ComInit() {
        if (SUCCEEDED(hr))
            CoUninitialize();
    }
};
static std::wstring getName(IMMDevice *d) {
    IPropertyStore *p = nullptr;
    if (FAILED(d->OpenPropertyStore(STGM_READ, &p)) || !p)
        return L"?";
    PROPVARIANT v;
    PropVariantInit(&v);
    std::wstring n = L"?";
    if (SUCCEEDED(p->GetValue(PKEY_Device_FriendlyName, &v)) && v.vt == VT_LPWSTR)
        n = v.pwszVal;
    PropVariantClear(&v);
    p->Release();
    return n;
}
int wmain(int argc, wchar_t **argv) {
    std::wstring needle = L"CABLE Input";
    int seconds = 3;
    for (int i = 1; i < argc; i++) {
        std::wstring a = argv[i];
        if (a == L"--dev" && i + 1 < argc)
            needle = argv[++i];
        else if (a == L"--sec" && i + 1 < argc)
            seconds = _wtoi(argv[++i]);
    }
    ComInit com;
    if (FAILED(com.hr))
        return 1;
    IMMDeviceEnumerator *en = nullptr;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                  (void **)&en);
    if (FAILED(hr))
        return 2;
    IMMDeviceCollection *col = nullptr;
    en->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &col);
    UINT count = 0;
    col->GetCount(&count);
    IMMDevice *dev = nullptr;
    for (UINT i = 0; i < count; i++) {
        IMMDevice *d = nullptr;
        col->Item(i, &d);
        auto n = getName(d);
        std::wcout << L"render: " << n << L"\n";
        if (!dev && n.find(needle) != std::wstring::npos)
            dev = d;
        else
            d->Release();
    }
    col->Release();
    if (!dev) {
        std::wcerr << L"not found\n";
        return 3;
    }
    std::wcout << L"Using: " << getName(dev) << L"\n";
    IAudioClient *ac = nullptr;
    hr = dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, (void **)&ac);
    if (FAILED(hr))
        return 4;
    WAVEFORMATEX *wfx = nullptr;
    ac->GetMixFormat(&wfx);
    std::wcout << L"mix " << wfx->nSamplesPerSec << L"Hz " << wfx->nChannels << L"ch " << wfx->wBitsPerSample
               << L"bits\n";
    hr = ac->Initialize(AUDCLNT_SHAREMODE_SHARED, 0, 10000000, 0, wfx, nullptr);
    if (FAILED(hr)) {
        std::wcerr << L"init " << std::hex << hr << L"\n";
        return 5;
    }
    UINT32 buf = 0;
    ac->GetBufferSize(&buf);
    IAudioRenderClient *rc = nullptr;
    ac->GetService(__uuidof(IAudioRenderClient), (void **)&rc);
    ac->Start();
    double phase = 0;
    double freq = 440.0;
    int total = seconds * wfx->nSamplesPerSec;
    int done = 0;
    while (done < total) {
        UINT32 pad = 0;
        ac->GetCurrentPadding(&pad);
        UINT32 avail = buf - pad;
        if (avail == 0) {
            Sleep(5);
            continue;
        }
        UINT32 frames = avail;
        if ((int)frames > total - done)
            frames = total - done;
        BYTE *data = nullptr;
        rc->GetBuffer(frames, &data);
        float *f = (float *)data;
        for (UINT32 i = 0; i < frames; i++) {
            float s = (float)(sin(phase) * 0.2);
            phase += 2.0 * 3.141592653589793 * freq / wfx->nSamplesPerSec;
            for (UINT32 c = 0; c < wfx->nChannels; c++)
                f[i * wfx->nChannels + c] = s;
        }
        rc->ReleaseBuffer(frames, 0);
        done += frames;
    }
    Sleep(200);
    ac->Stop();
    rc->Release();
    ac->Release();
    CoTaskMemFree(wfx);
    dev->Release();
    en->Release();
    std::wcout << L"done\n";
    return 0;
}

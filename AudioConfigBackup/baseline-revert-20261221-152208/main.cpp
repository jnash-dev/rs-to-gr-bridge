#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <avrt.h>
#include <functiondiscoverykeys_devpkey.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <atomic>
#include <csignal>
#include <cwctype>
#include <algorithm>
#include <cstring>

#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "uuid.lib")
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "avrt.lib")

#ifndef AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM
#define AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM 0x80000000
#endif
#ifndef AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY
#define AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY 0x08000000
#endif

static std::atomic<bool> g_stop{false};
static BOOL WINAPI onCtrl(DWORD) {
    g_stop = true;
    return TRUE;
}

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

static std::wstring getName(IMMDevice *dev) {
    IPropertyStore *props = nullptr;
    if (FAILED(dev->OpenPropertyStore(STGM_READ, &props)) || !props)
        return L"(unknown)";
    PROPVARIANT v;
    PropVariantInit(&v);
    std::wstring name = L"(unknown)";
    if (SUCCEEDED(props->GetValue(PKEY_Device_FriendlyName, &v)) && v.vt == VT_LPWSTR && v.pwszVal)
        name = v.pwszVal;
    PropVariantClear(&v);
    props->Release();
    return name;
}

static IMMDevice *findCapture(IMMDeviceEnumerator *en, const std::wstring &needle) {
    IMMDeviceCollection *col = nullptr;
    if (FAILED(en->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE, &col)) || !col)
        return nullptr;
    UINT count = 0;
    col->GetCount(&count);
    IMMDevice *match = nullptr;
    for (UINT i = 0; i < count && !match; ++i) {
        IMMDevice *d = nullptr;
        if (FAILED(col->Item(i, &d)) || !d)
            continue;
        std::wstring name = getName(d);
        std::wcout << L"  capture: " << name << L"\n";
        if (name.find(needle) != std::wstring::npos)
            match = d;
        else
            d->Release();
    }
    col->Release();
    return match;
}

static IMMDevice *findRender(IMMDeviceEnumerator *en, const std::wstring &needle) {
    if (needle.empty()) {
        IMMDevice *d = nullptr;
        if (SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eConsole, &d)))
            return d;
        return nullptr;
    }
    IMMDeviceCollection *col = nullptr;
    if (FAILED(en->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &col)) || !col)
        return nullptr;
    UINT count = 0;
    col->GetCount(&count);
    IMMDevice *match = nullptr;
    IMMDevice *fallback = nullptr;
    for (UINT i = 0; i < count; ++i) {
        IMMDevice *d = nullptr;
        if (FAILED(col->Item(i, &d)) || !d)
            continue;
        std::wstring name = getName(d);
        std::wcout << L"  render: " << name << L"\n";
        std::wstring lower = name;
        for (auto &c : lower)
            c = (wchar_t)towlower(c);
        bool hasNeedle = name.find(needle) != std::wstring::npos;
        bool isDigital = lower.find(L"digital") != std::wstring::npos;
        if (hasNeedle && !isDigital && !match)
            match = d;
        else if (hasNeedle && !fallback)
            fallback = d;
        else
            d->Release();
    }
    col->Release();
    return match ? match : fallback;
}

int wmain(int argc, wchar_t **argv) {
    std::wstring captureNeedle = L"CABLE Output";
    std::wstring renderNeedle = L"Realtek USB Audio";
    for (int i = 1; i < argc; ++i) {
        std::wstring a = argv[i];
        if (a == L"--capture" && i + 1 < argc)
            captureNeedle = argv[++i];
        else if (a == L"--render" && i + 1 < argc)
            renderNeedle = argv[++i];
        else if (a == L"--default-render")
            renderNeedle.clear();
    }

    SetConsoleCtrlHandler(onCtrl, TRUE);
    ComInit com;
    if (FAILED(com.hr)) {
        std::wcerr << L"CoInitializeEx failed\n";
        return 1;
    }

    IMMDeviceEnumerator *en = nullptr;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                  (void **)&en);
    if (FAILED(hr) || !en) {
        std::wcerr << L"MMDeviceEnumerator failed\n";
        return 1;
    }

    std::wcout << L"Capture endpoints:\n";
    IMMDevice *capDev = findCapture(en, captureNeedle);
    std::wcout << L"Render endpoints:\n";
    IMMDevice *renDev = findRender(en, renderNeedle);
    if (!capDev) {
        std::wcerr << L"Capture device not found: " << captureNeedle << L"\n";
        return 2;
    }
    if (!renDev) {
        std::wcerr << L"Render device not found\n";
        return 2;
    }
    std::wcout << L"Using capture: " << getName(capDev) << L"\n";
    std::wcout << L"Using render:  " << getName(renDev) << L"\n";

    IAudioClient *capClient = nullptr;
    IAudioClient *renClient = nullptr;
    hr = capDev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, (void **)&capClient);
    if (FAILED(hr)) {
        std::wcerr << L"Activate capture failed 0x" << std::hex << hr << L"\n";
        return 3;
    }
    hr = renDev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, (void **)&renClient);
    if (FAILED(hr)) {
        std::wcerr << L"Activate render failed 0x" << std::hex << hr << L"\n";
        return 3;
    }

    WAVEFORMATEX *capWfxOrig = nullptr;
    WAVEFORMATEX *renWfx = nullptr;
    hr = capClient->GetMixFormat(&capWfxOrig);
    if (FAILED(hr)) {
        std::wcerr << L"GetMixFormat capture failed\n";
        return 4;
    }
    hr = renClient->GetMixFormat(&renWfx);
    if (FAILED(hr)) {
        std::wcerr << L"GetMixFormat render failed\n";
        return 4;
    }
    WAVEFORMATEX *capWfx = capWfxOrig;

    // Use capture mix format for both if possible; fall back to render mix format.
    std::wcout << L"Capture mix: ch=" << capWfx->nChannels << L" rate=" << capWfx->nSamplesPerSec << L" bits="
               << capWfx->wBitsPerSample << L"\n";
    std::wcout << L"Render mix:  ch=" << renWfx->nChannels << L" rate=" << renWfx->nSamplesPerSec << L" bits="
               << renWfx->wBitsPerSample << L"\n";

    // Use native formats and resample if needed.
    int bufferMs = 6;
    for (int i = 1; i < argc; ++i) {
        std::wstring a = argv[i];
        if (a == L"--buffer-ms" && i + 1 < argc)
            bufferMs = _wtoi(argv[++i]);
    }
    if (bufferMs < 2)
        bufferMs = 2;
    if (bufferMs > 100)
        bufferMs = 100;
    REFERENCE_TIME bufDur = (REFERENCE_TIME)bufferMs * 10000;
    std::wcout << L"Buffer: " << bufferMs << L" ms\n";
    DWORD streamFlags = AUDCLNT_STREAMFLAGS_EVENTCALLBACK;
    hr = renClient->Initialize(AUDCLNT_SHAREMODE_SHARED, streamFlags, bufDur, 0, renWfx, nullptr);
    if (FAILED(hr)) {
        std::wcerr << L"Initialize render failed 0x" << std::hex << hr << L"\n";
        return 5;
    }

    // Prefer using the render (Realtek) format for capture too, with AUTOCONVERTPCM to avoid manual resample glitches.
    DWORD capFlags = AUDCLNT_STREAMFLAGS_EVENTCALLBACK | AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM |
                     AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY;
    hr = capClient->Initialize(AUDCLNT_SHAREMODE_SHARED, capFlags, bufDur, 0, renWfx, nullptr);
    bool captureUsesCommon = SUCCEEDED(hr);
    if (!captureUsesCommon) {
        // fallback to native capture format
        capWfx = capWfxOrig;
        hr = capClient->Initialize(AUDCLNT_SHAREMODE_SHARED, streamFlags, bufDur, 0, capWfx, nullptr);
        if (FAILED(hr)) {
            std::wcerr << L"Initialize capture failed 0x" << std::hex << hr << L"\n";
            return 5;
        }
    } else {
        capWfx = renWfx; // capture is delivering in render format
    }

    const bool needResample = (capWfx->nSamplesPerSec != renWfx->nSamplesPerSec) ||
                              (capWfx->nChannels != renWfx->nChannels) ||
                              (capWfx->wBitsPerSample != renWfx->wBitsPerSample);
    if (needResample) {
        std::wcout << L"Resampling enabled (linear).\n";
    } else {
        std::wcout << L"Formats matched (no resample).\n";
    }

    UINT32 capBuf = 0, renBuf = 0;
    capClient->GetBufferSize(&capBuf);
    renClient->GetBufferSize(&renBuf);
    std::wcout << L"Buf frames cap=" << capBuf << L" ren=" << renBuf << L"\n";

    HANDLE capEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    HANDLE renEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    capClient->SetEventHandle(capEvent);
    renClient->SetEventHandle(renEvent);

    IAudioCaptureClient *cap = nullptr;
    IAudioRenderClient *ren = nullptr;
    hr = capClient->GetService(__uuidof(IAudioCaptureClient), (void **)&cap);
    if (FAILED(hr)) {
        std::wcerr << L"GetService capture failed\n";
        return 6;
    }
    hr = renClient->GetService(__uuidof(IAudioRenderClient), (void **)&ren);
    if (FAILED(hr)) {
        std::wcerr << L"GetService render failed\n";
        return 6;
    }

    // Pre-fill render buffer with a small amount of silence (keep latency low).
    {
        BYTE *silence = nullptr;
        UINT32 pad0 = 0;
        renClient->GetCurrentPadding(&pad0);
        UINT32 avail0 = renBuf - pad0;
        UINT32 prime = avail0;
        // prime at most ~2ms worth to reduce startup latency
        UINT32 twoMs = renWfx->nSamplesPerSec * 2 / 1000;
        if (prime > twoMs && twoMs > 0)
            prime = twoMs;
        if (prime > 0 && SUCCEEDED(ren->GetBuffer(prime, &silence))) {
            memset(silence, 0, (size_t)prime * renWfx->nBlockAlign);
            ren->ReleaseBuffer(prime, AUDCLNT_BUFFERFLAGS_SILENT);
        }
    }

    hr = capClient->Start();
    if (FAILED(hr)) {
        std::wcerr << L"Capture start failed 0x" << std::hex << hr << L"\n";
        return 7;
    }
    hr = renClient->Start();
    if (FAILED(hr)) {
        std::wcerr << L"Render start failed 0x" << std::hex << hr << L"\n";
        capClient->Stop();
        return 7;
    }

    std::wcout << L"Bridge running. Ctrl+C to stop.\n";
    std::ofstream log("C:/Users/Justin/AppData/Local/Temp/opencode/bridge_stats.log", std::ios::trunc);
    log << "capRate=" << capWfx->nSamplesPerSec << " capCh=" << capWfx->nChannels
        << " capBits=" << capWfx->wBitsPerSample << " renRate=" << renWfx->nSamplesPerSec
        << " renCh=" << renWfx->nChannels << " renBits=" << renWfx->wBitsPerSample
        << " needResample=" << (needResample ? 1 : 0) << " bufMs=" << bufferMs << std::endl;
    UINT64 totalCapFrames = 0, totalOutFrames = 0, silentPackets = 0, droppedNoSpace = 0, truncPackets = 0, packets = 0,
           underruns = 0;
    DWORD lastLog = GetTickCount();

    // Simple FIFO ring buffer (frames) to decouple capture/render pacing.
    const UINT32 ringFrames = renWfx->nSamplesPerSec; // 1 second max
    std::vector<BYTE> ring((size_t)ringFrames * renWfx->nBlockAlign);
    UINT32 ringRead = 0, ringWrite = 0, ringAvail = 0;

    auto ringWriteBytes = [&](const BYTE *src, UINT32 frames) {
        UINT32 toWrite = frames;
        if (ringAvail + toWrite > ringFrames) {
            // drop oldest
            UINT32 drop = (ringAvail + toWrite) - ringFrames;
            ringRead = (ringRead + drop) % ringFrames;
            ringAvail -= drop;
            droppedNoSpace += drop; // reuse counter as dropped frames
        }
        UINT32 first = min(toWrite, ringFrames - ringWrite);
        memcpy(ring.data() + (size_t)ringWrite * renWfx->nBlockAlign, src, (size_t)first * renWfx->nBlockAlign);
        UINT32 second = toWrite - first;
        if (second)
            memcpy(ring.data(), src + (size_t)first * renWfx->nBlockAlign, (size_t)second * renWfx->nBlockAlign);
        ringWrite = (ringWrite + toWrite) % ringFrames;
        ringAvail += toWrite;
    };
    auto ringReadBytes = [&](BYTE *dst, UINT32 frames) -> UINT32 {
        UINT32 toRead = min(frames, ringAvail);
        UINT32 first = min(toRead, ringFrames - ringRead);
        memcpy(dst, ring.data() + (size_t)ringRead * renWfx->nBlockAlign, (size_t)first * renWfx->nBlockAlign);
        UINT32 second = toRead - first;
        if (second)
            memcpy(dst + (size_t)first * renWfx->nBlockAlign, ring.data(), (size_t)second * renWfx->nBlockAlign);
        ringRead = (ringRead + toRead) % ringFrames;
        ringAvail -= toRead;
        return toRead;
    };

    HANDLE eventsArr[2] = {capEvent, renEvent};
    while (!g_stop) {
        DWORD w = WaitForMultipleObjects(2, eventsArr, FALSE, 200);
        if (w == WAIT_TIMEOUT)
            continue;

        // Drain capture into ring
        for (;;) {
            UINT32 packet = 0;
            if (FAILED(cap->GetNextPacketSize(&packet)) || packet == 0)
                break;
            BYTE *capData = nullptr;
            UINT32 capFrames = 0;
            DWORD flags = 0;
            hr = cap->GetBuffer(&capData, &capFrames, &flags, nullptr, nullptr);
            if (FAILED(hr) || capFrames == 0)
                break;
            packets++;
            totalCapFrames += capFrames;
            if (flags & AUDCLNT_BUFFERFLAGS_SILENT)
                silentPackets++;

            UINT32 outFrames = capFrames;
            if (capWfx->nSamplesPerSec != renWfx->nSamplesPerSec) {
                outFrames = (UINT32)((uint64_t)capFrames * renWfx->nSamplesPerSec / capWfx->nSamplesPerSec);
                if (outFrames == 0)
                    outFrames = 1;
            }

            if (flags & AUDCLNT_BUFFERFLAGS_SILENT) {
                std::vector<BYTE> tmp((size_t)outFrames * renWfx->nBlockAlign, 0);
                ringWriteBytes(tmp.data(), outFrames);
            } else if (!needResample) {
                ringWriteBytes(capData, outFrames);
            } else {
                const bool capFloat = (capWfx->wBitsPerSample == 32);
                const bool renFloat = (renWfx->wBitsPerSample == 32);
                UINT32 capCh = capWfx->nChannels;
                UINT32 renCh = renWfx->nChannels;
                std::vector<BYTE> tmp((size_t)outFrames * renWfx->nBlockAlign, 0);
                if (capFloat && renFloat) {
                    const float *in = reinterpret_cast<const float *>(capData);
                    float *out = reinterpret_cast<float *>(tmp.data());
                    for (UINT32 of = 0; of < outFrames; ++of) {
                        double srcPos = (double)of * (double)capFrames / (double)outFrames;
                        UINT32 i0 = (UINT32)srcPos;
                        UINT32 i1 = (i0 + 1 < capFrames) ? (i0 + 1) : i0;
                        double t = srcPos - i0;
                        for (UINT32 ch = 0; ch < renCh; ++ch) {
                            UINT32 c0 = ch < capCh ? ch : (capCh ? capCh - 1 : 0);
                            float s0 = in[i0 * capCh + c0];
                            float s1 = in[i1 * capCh + c0];
                            out[of * renCh + ch] = (float)((1.0 - t) * s0 + t * s1);
                        }
                    }
                }
                ringWriteBytes(tmp.data(), outFrames);
            }
            cap->ReleaseBuffer(capFrames);
        }

        // Fill render from ring
        UINT32 rPad = 0;
        renClient->GetCurrentPadding(&rPad);
        UINT32 rAvail = renBuf > rPad ? (renBuf - rPad) : 0;
        while (rAvail > 0) {
            UINT32 want = rAvail;
            if (want > ringAvail)
                want = ringAvail;
            if (want == 0)
                break;
            BYTE *renData = nullptr;
            if (FAILED(ren->GetBuffer(want, &renData)))
                break;
            UINT32 got = ringReadBytes(renData, want);
            if (got < want) {
                // zero-fill remainder
                memset(renData + (size_t)got * renWfx->nBlockAlign, 0, (size_t)(want - got) * renWfx->nBlockAlign);
                underruns++;
            }
            ren->ReleaseBuffer(want, 0);
            totalOutFrames += want;
            rPad = 0;
            renClient->GetCurrentPadding(&rPad);
            rAvail = renBuf > rPad ? (renBuf - rPad) : 0;
        }

        DWORD now = GetTickCount();
        if (now - lastLog >= 1000) {
            log << "t=" << now << " pkts=" << packets << " capFrames=" << totalCapFrames
                << " outFrames=" << totalOutFrames << " silent=" << silentPackets
                << " drop(overwrite)=" << droppedNoSpace << " underruns=" << underruns << " ringAvail=" << ringAvail
                << std::endl;
            log.flush();
            lastLog = now;
        }
    }

    std::wcout << L"Stopping...\n";
    capClient->Stop();
    renClient->Stop();
    cap->Release();
    ren->Release();
    capClient->Release();
    renClient->Release();
    CloseHandle(capEvent);
    CloseHandle(renEvent);
    CoTaskMemFree(capWfxOrig);
    CoTaskMemFree(renWfx);
    capDev->Release();
    renDev->Release();
    en->Release();
    return 0;
}

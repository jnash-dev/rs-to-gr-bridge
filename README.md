# Rocksmith Guitar Rig 6 Bridge

**Rocksmith Guitar Rig 6 Bridge** is a Windows audio-routing toolkit for playing guitar through **Native Instruments Guitar Rig 6** using a **Rocksmith Real Tone Cable** (or any USB guitar interface) in real time, with **low latency**, **no ASIO exclusive-mode lockout**, and **normal Windows app audio still working** on the same speakers.

It solves the common problem where ASIO drivers take exclusive control of your output device, blocking Discord, browsers, games, and other apps from using your speakers while you play through Guitar Rig.

## Name

**Project name:** Rocksmith Guitar Rig 6 Bridge  
**Short name:** RS-GR6 Bridge  
**Purpose:** Route Rocksmith Real Tone Cable guitar input into Guitar Rig 6 standalone and hear processed guitar audio on shared Windows speakers without exclusive ASIO lock.

## What this project does

- Routes **Rocksmith Real Tone Cable input** into **Guitar Rig 6 standalone**.
- Lets you use the **real Guitar Rig 6 UI, presets, amps, cabinets, and effects** (not a VST-host workaround).
- Avoids **exclusive ASIO output** that blocks other apps from using the same speakers.
- Supports a **shared-mode WASAPI** setup so system audio and Guitar Rig can coexist.
- Includes a lightweight **C++ WASAPI bridge** (`GR6CableBridge`) for routing VB-CABLE output to a real playback device when a virtual-cable hybrid is needed.
- Includes diagnostic utilities for inspecting Windows audio sessions/endpoints and testing the signal path.

## The problem it fixes

A typical Rocksmith + Guitar Rig setup fails in one of these ways:

- **ASIO exclusive mode blocks other apps.** ASIO4ALL / exclusive drivers can lock the output device so only one app can play sound.
- **Guitar Rig can't use input and output as separate WASAPI devices the way you expect.** This makes "guitar in from Rocksmith, sound out to speakers" confusing to configure.
- **Virtual cable routing crackles or goes silent.** Sample-rate mismatches (for example 48 kHz on one cable endpoint and 44.1 kHz on the other) can produce garbled audio, crackling, popping, or no audible guitar.
- **You lose real-time monitoring.** The whole point is to play guitar through Guitar Rig amp sims with usable latency.

This project documents and implements the working fix: use a non-exclusive shared audio path, and when bridging is required, keep formats/rates aligned end-to-end.

## Working setup (recommended)

The simplest working configuration is:

1. Connect the **Rocksmith Real Tone Cable**.
2. Open **Guitar Rig 6 standalone**.
3. Set Guitar Rig 6 audio to **WASAPI (Shared Mode)** (non-exclusive).
4. Set **Input** to `Microphone (Rocksmith USB Guitar Adapter)`.
5. Set **Output** to your speakers/headphones (e.g. `Speakers (Realtek USB Audio)`).
6. Play.

This keeps Windows audio shared, so other apps (browser, Discord, music, games) can still output to the same device.

### Why this works

- **WASAPI Shared Mode** does not exclusively lock the output device.
- Guitar Rig 6 can process the Rocksmith input and render to the normal Windows playback device.
- No virtual cable is required for the basic case.

## Hybrid bridge setup (advanced)

Use this when you need an explicit routing bridge (for example, Guitar Rig -> VB-CABLE -> physical speakers while preserving a controllable bridge).

**Signal path:**

`Rocksmith Real Tone Cable (input) -> Guitar Rig 6 -> CABLE Input (VB-Audio Virtual Cable) -> CABLE Output -> GR6CableBridge -> Realtek/ speakers`

### Components

- **KoordASIO / ASIO driver (optional):** can be used as Guitar Rig's ASIO device when needed.
- **VB-CABLE:** virtual audio cable pair (`CABLE Input` / `CABLE Output`).
- **GR6CableBridge:** captures from `CABLE Output` and renders to your real output device.

### Run the bridge

```powershell
.\GR6CableBridge\build\Release\GR6CableBridge.exe --capture "CABLE Output" --render "Realtek USB Audio" --buffer-ms 100
```

Options:

- `--capture "<name>"` : capture endpoint name substring (default: `CABLE Output`)
- `--render "<name>"`  : render endpoint name substring (default: `Realtek USB Audio`)
- `--buffer-ms <n>`    : buffer size in milliseconds (default: small; 100 ms is stable)

The bridge uses WASAPI shared mode with stream-format conversion flags to handle device format negotiation.

## Build

### Prerequisites

- Windows 10/11
- Visual Studio Build Tools / MSVC (C++ desktop build tools)
- CMake (for CMake-based tools) or `cl.exe` directly

### Build GR6CableBridge (CMake)

```powershell
cmake -S .\GR6CableBridge -B .\GR6CableBridge\build
cmake --build .\GR6CableBridge\build --config Release
```

### Build ToneToCable (quick test tone injector)

```powershell
cl /nologo /EHsc /std:c++17 /O2 ToneToCable.cpp /link ole32.lib uuid.lib
```

## Diagnostics & tools

| Tool | Purpose |
|---|---|
| `GR6CableBridge/` | WASAPI shared bridge: capture CABLE Output -> render to speakers. |
| `GR6AudioBridge/` | Audio session/endpoint probe (lists active sessions, devices). |
| `GR6AudioProbe/` | Audio probing experiments. |
| `ToneToCable.cpp` / `ToneToCable.exe` | Injects a 440 Hz test tone into `CABLE Input` to verify the virtual-cable/bridge path end-to-end. |
| `Restart-VBCableDevice.ps1` | Restarts VB-CABLE device without reboot (admin). |
| `OpenGR6UI.ps1` / `OpenGR6Audio.ps1` | Helper scripts for launching/opening Guitar Rig. |

### Verify the signal path

1. Start the bridge.
2. Run the tone injector:

```powershell
.\ToneToCable.exe --sec 5
```

3. If you hear a tone, the `CABLE Input -> CABLE Output -> bridge -> speakers` path is working.
4. If tone works but Guitar Rig does not, the issue is in the Guitar Rig/driver output configuration (not the cable/bridge).

## Troubleshooting

### No sound but Guitar Rig meter moves

- Confirm Guitar Rig is outputting to the device you think it is (shared WASAPI to speakers, or to CABLE Input when using the bridge).
- Check Windows audio sessions (use `GR6AudioBridge.exe sessions`).
- Verify the bridge is running and attached to the correct capture/render devices.
- Test the path with `ToneToCable.exe`.

### Crackling / popping / garbled audio

- **Sample-rate mismatch is the #1 cause.** Ensure CABLE Input and CABLE Output endpoints use the same sample rate (commonly 48000 Hz).
- Match Guitar Rig/driver sample rate to the cable/endpoint rate.
- Increase buffer size (KoordASIO buffer or bridge `--buffer-ms`).
- Avoid exclusive mode conflicts.

### Other apps have no sound (exclusive mode)

- Do not use exclusive ASIO on the shared speaker device.
- Prefer **WASAPI Shared Mode** in Guitar Rig 6.
- If using ASIO4ALL, be aware it can probe/open devices exclusively; prefer shared WASAPI for coexistence.

### VB-CABLE changes require reboot

- Use `Restart-VBCableDevice.ps1` / `pnputil /restart-device` (admin) to restart the VB-CABLE device and Windows audio service without rebooting.

## Keywords (SEO)

Rocksmith Real Tone Cable Guitar Rig 6, use Rocksmith cable with Guitar Rig, Guitar Rig 6 no exclusive mode, ASIO blocks other apps fix, WASAPI shared mode guitar amp sim, VB-CABLE Guitar Rig bridge, low latency guitar processing Windows, Rocksmith guitar input Guitar Rig 6 standalone, route Rocksmith to Guitar Rig, Windows audio routing guitar, KoordASIO Rocksmith CABLE, real-time guitar effects Windows, Guitar Rig 6 shared audio output, hear guitar through Guitar Rig without ASIO exclusive lock.

## Project status

This repository contains working diagnostic tools, a WASAPI bridge, and the verified configuration that produced clean real-time Guitar Rig 6 audio from a Rocksmith Real Tone Cable on Windows with shared (non-exclusive) output.

## Safety / notes

- Changes to audio drivers/endpoints may require admin privileges.
- Restarting Windows Audio / audio devices can temporarily interrupt sound.
- This project is not affiliated with Native Instruments, Ubisoft/Rocksmith, VB-Audio, or ASIO4ALL. All product names are trademarks of their respective owners.

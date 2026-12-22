# Rocksmith to Guitar Rig Bridge

Use your **Rocksmith Real Tone Cable** as a guitar input for **Guitar Rig 6** on Windows, with low latency and without locking your speakers in exclusive mode (so other apps can still play sound).

## What this is

This project is a small set of tools and notes for a simple goal: plug in a Rocksmith cable, run Guitar Rig 6, and hear your guitar through your normal Windows speakers/headphones.

It also includes a small WASAPI bridge (`GR6CableBridge`) for setups that route audio through VB-CABLE.

## What you need

- Windows 10 or 11
- Rocksmith Real Tone Cable (or another guitar USB interface that shows up in Windows)
- Native Instruments Guitar Rig 6 (standalone)
- (Optional, for the VB-CABLE setup) VB-Audio VB-CABLE
- (Optional, for building from source) Visual Studio Build Tools (C++) and CMake

## Setup (recommended)

This is the simplest setup and the one to try first.

1. Plug in your Rocksmith Real Tone Cable.
2. Open **Guitar Rig 6**.
3. In Guitar Rig 6, open audio settings (`File > Audio and MIDI Settings` / `Options > Audio`).
4. Set the driver to **WASAPI (Shared Mode)**.
5. Set the input to **Microphone (Rocksmith USB Guitar Adapter)**.
6. Set the output to your normal speakers/headphones (for example **Speakers (Realtek USB Audio)**).
7. Apply the settings and play.

If it works, you're done. Other apps should still be able to play audio through the same speakers.

## Setup (VB-CABLE bridge)

Use this if you want to route Guitar Rig's output through VB-CABLE and then to your speakers.

**Signal path:** Rocksmith cable -> Guitar Rig 6 -> CABLE Input -> CABLE Output -> GR6CableBridge -> your speakers

1. Install VB-CABLE and make sure `CABLE Input` / `CABLE Output` are visible in Windows sound devices.
2. Set Guitar Rig 6 input to your Rocksmith cable.
3. Set Guitar Rig 6 output to **CABLE Input (VB-Audio Virtual Cable)**.
4. Build or run `GR6CableBridge` and point it at your real speakers:

```powershell
.\GR6CableBridge\build\Release\GR6CableBridge.exe --capture "CABLE Output" --render "Realtek USB Audio" --buffer-ms 100
```

### Bridge options

- `--capture "<name>"` - capture device name to listen to (default: `CABLE Output`)
- `--render "<name>"` - playback device name to send audio to (default: `Realtek USB Audio`)
- `--buffer-ms <n>` - buffer size in milliseconds (default is small; `100` is a safe starting point)

## Building from source

### GR6CableBridge (CMake)

```powershell
cmake -S .\GR6CableBridge -B .\GR6CableBridge\build
cmake --build .\GR6CableBridge\build --config Release
```

### ToneToCable (test tone)

```powershell
cl /nologo /EHsc /std:c++17 /O2 ToneToCable.cpp /link ole32.lib uuid.lib
```

## Troubleshooting

### I can see the meter moving in Guitar Rig, but I can't hear anything

- Make sure Guitar Rig's output is set to the right device (your speakers, or `CABLE Input` if you're using the bridge).
- If you're using the bridge, make sure it is running and pointing at the right devices.
- Run `ToneToCable.exe --sec 5` to send a test tone into CABLE Input. If you hear the tone, the bridge/cable path is working and the problem is in Guitar Rig's output settings.

### Sound is crackling, popping, or garbled

- This is usually a **sample rate mismatch**. Make sure CABLE Input and CABLE Output are using the same sample rate (48 kHz is a good default).
- Increase the buffer size. For the bridge, try `--buffer-ms 100`.
- Make sure Guitar Rig and your audio devices are using the same sample rate where possible.

### Other apps lose sound when Guitar Rig is running

- Guitar Rig is probably using an exclusive audio mode.
- Switch Guitar Rig to **WASAPI (Shared Mode)** instead of an exclusive ASIO setup.
- If you use ASIO4ALL, it may take exclusive control of devices.

### VB-CABLE changes don't seem to apply

- Restart the VB-CABLE device and Windows audio service (admin PowerShell):

```powershell
.\Restart-VBCableDevice.ps1
```

- A full reboot is not usually required, but it can help if Windows keeps the old device state.

## What's in this repo

- `GR6CableBridge/` - small WASAPI bridge that copies audio from CABLE Output to a playback device
- `GR6AudioBridge/` - tool for listing Windows audio sessions/devices
- `ToneToCable.cpp` - simple test tone generator for CABLE Input
- `Restart-VBCableDevice.ps1` - restarts the VB-CABLE device without rebooting
- `Launch-GR6-ASIO4ALL.ps1` - helper script for launching Guitar Rig with ASIO4ALL
- `Evidence.MD` - notes from troubleshooting and testing

## Notes

- This project is not affiliated with Native Instruments, Ubisoft, VB-Audio, or ASIO4ALL.
- Product names belong to their respective owners.

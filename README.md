# Rocksmith to Guitar Rig Bridge

Use your **Rocksmith Real Tone Cable** with **Guitar Rig 6** on Windows and hear it through your normal speakers, while keeping other apps able to play sound.

## How it works

Audio is routed like this:

**Rocksmith Real Tone Cable -> Guitar Rig 6 -> CABLE Input (VB-CABLE) -> CABLE Output -> GR6CableBridge -> your speakers**

- Guitar Rig 6 processes your guitar in real time (real Guitar Rig 6 standalone).
- VB-CABLE carries the processed audio.
- `GR6CableBridge` sends the audio from CABLE Output to your speakers.

## What you need

- Windows 10 or 11
- Rocksmith Real Tone Cable (plugged in)
- Native Instruments Guitar Rig 6 (standalone)
- VB-Audio VB-CABLE
- KoordASIO (used by Guitar Rig 6 as its ASIO driver)
- Visual Studio Build Tools (C++) and CMake (only needed to build the bridge)

## Setup

1. **Install VB-CABLE** and confirm these devices exist in Windows Sound:
   - Playback: `CABLE Input (VB-Audio Virtual Cable)`
   - Recording: `CABLE Output (VB-Audio Virtual Cable)`

2. **Install KoordASIO** and configure it (`C:\Users\<you>\.KoordASIO.toml`):

   ```toml
   backend = "Windows WASAPI"
   bufferSizeSamples = 480

   [input]
   device = "Microphone (Rocksmith USB Guitar Adapter)"
   suggestedLatencySeconds = 0.0
   wasapiExclusiveMode = false

   [output]
   device = "CABLE Input (VB-Audio Virtual Cable)"
   suggestedLatencySeconds = 0.0
   wasapiExclusiveMode = false
   ```

3. **Set Guitar Rig 6 audio**:
   - Driver: `ASIO KoordASIO`
   - Input: Rocksmith USB Guitar Adapter
   - Output: CABLE Input (VB-Audio Virtual Cable)

4. **Build and run the bridge** (sends CABLE Output to your speakers):

   ```powershell
   cmake -S .\GR6CableBridge -B .\GR6CableBridge\build
   cmake --build .\GR6CableBridge\build --config Release
   .\GR6CableBridge.exe --capture "CABLE Output (VB-Audio Virtual Cable)" --render "Realtek USB Audio" --buffer-ms 100
   ```

   Use the exact capture name `CABLE Output (VB-Audio Virtual Cable)` (not `CABLE Output (2- ...)`), and replace `Realtek USB Audio` with part of your speaker/headphone device name if needed.

5. Play your guitar in Guitar Rig 6.

## Recording in Audacity

Record from `CABLE Output (VB-Audio Virtual Cable)` (48 kHz, stereo) using Host `MME` or `Windows WASAPI`. This captures Guitar Rig's processed sound directly — you don't need to record from your speakers.

## Bridge options

- `--capture "<name>"` - device to capture from (default: `CABLE Output`)
- `--render "<name>"` - device to play to (default: `Realtek USB Audio`)
- `--buffer-ms <n>` - buffer size in ms (100 is a safe starting point)

## Troubleshooting

### No sound, but Guitar Rig's meter is moving

- Make sure the bridge is running.
- Make sure Guitar Rig output is set to `CABLE Input (VB-Audio Virtual Cable)`.
- Make sure Guitar Rig input is set to the Rocksmith USB Guitar Adapter.
- Confirm KoordASIO is the selected driver in Guitar Rig 6.

### Crackling, popping, or garbled sound

- **Sample rate mismatch is the most common cause.** Make sure VB-CABLE's internal sample rate and both CABLE endpoints are `48000 Hz`. If an extra `CABLE Output (2- ...)` device appears at 44.1 kHz, don't use it — select `CABLE Output (VB-Audio Virtual Cable)`.
- Raise the KoordASIO buffer size (for example `480`).
- Raise the bridge buffer: `--buffer-ms 100`.

### VB-CABLE settings don't take effect

Restart the VB-CABLE device and Windows audio (admin PowerShell):

```powershell
.\Restart-VBCableDevice.ps1
```

### Guitar Rig doesn't use KoordASIO after restart

- Confirm `C:\Users\<you>\.KoordASIO.toml` is correct.
- In Guitar Rig 6, reselect `ASIO KoordASIO` and confirm the input/output channels.

## What's in this repo

- `GR6CableBridge/` - small bridge that sends audio from CABLE Output to your speakers
- `GR6AudioBridge/` - lists Windows audio sessions/devices
- `Restart-VBCableDevice.ps1` - restarts VB-CABLE without rebooting

## Notes

- This project is not affiliated with Native Instruments, Ubisoft, VB-Audio, or KoordASIO.
- Product names belong to their respective owners.

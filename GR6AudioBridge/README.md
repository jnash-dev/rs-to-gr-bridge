# GR6AudioBridge

Fixes the Guitar Rig 6 problem where opening the app silences every other
audio source, and repairs the input-side channel mapping that breaks when
switching away from ASIO4ALL.

## Diagnosis

Two separate problems were found on this machine:

1. **Exclusive output.** Guitar Rig was set to `ASIO ASIO4ALL v2`. ASIO4ALL
   uses WDM Kernel Streaming and takes the endpoint exclusively — its own
   manual states "Cannot play sound from another application when ASIO4ALL is
   active. This is by design." Switching to `WASAPI (Shared Mode)` lets Windows
   mix Guitar Rig together with browsers, games and music players.

2. **Stale input/output channel map.** The shared-mode entry had
   `I0 0,I1 1,I2 2,I3 3,O0 4,O1 5,` — four inputs and outputs on channels 4/5.
   The live shared-mode endpoint is 2 channels in / 2 channels out at 48 kHz.
   Those stale indices make Guitar Rig open the stream with invalid channels,
   which is why the guitar input went silent after leaving ASIO.

Endpoint layout discovered:

```
[OUT] Speakers (Realtek USB Audio)         2 ch  <- default render
[IN ] Microphone (Rocksmith USB Guitar Adapter) 2 ch  <- default capture (guitar)
```

## What the tool does

* pins Guitar Rig to `WASAPI (Shared Mode) <default render endpoint>`
* rewrites `AB2 AudioIO [...]` to `I0 0,I1 1,O0 0,O1 1,` and sets
  `AB2 AudioSampleRate` / `AB2 AudioBlockSize` to the endpoint's real format
* backs up every value it changes (`.GR6AudioBridgeBackup`) for a clean undo
* can relaunch Guitar Rig or keep watching/re-applying the setting

No DLL injection is used. The fix is applied at the driver-selection layer,
which is where the problem actually lives.

## Usage

```
GR6AudioBridge.exe status              current device + shared/exclusive mode
GR6AudioBridge.exe devices             live endpoints, channels, sample rates
GR6AudioBridge.exe sessions            which apps use which endpoint right now
GR6AudioBridge.exe apply               shared mode + input/rate fix (default)
GR6AudioBridge.exe fixinput            re-apply just the input/rate fix
GR6AudioBridge.exe restore             undo every change
GR6AudioBridge.exe launch              patch, start Guitar Rig, wait for exit
GR6AudioBridge.exe watch [seconds]     re-apply if GR6 reverts (default 3s)
GR6AudioBridge.exe help                help
```

Restart Guitar Rig 6 after running `apply` so it picks up the new settings.

## Verification already done

`GR6AudioBridge.exe sessions` with Guitar Rig running showed it sharing
`Speakers (Realtek USB Audio)` alongside Steam and a game — so the output bug
is fixed. The input mapping has now been corrected as well; please test with
the guitar plugged in.

## If the guitar input is still silent

Guitar Rig's WASAPI driver uses one device for input and output. Your guitar
is on a *different physical capture device* (Rocksmith USB Guitar Adapter)
than the speakers, so a single shared-mode endpoint cannot always span both.
In that case the remaining options are:

* plug the guitar into an input on the Realtek USB Audio interface, or
* install a virtual audio cable and route Rocksmith -> cable -> Guitar Rig, or
* use an ASIO driver that supports shared access (ASIO4ALL does not).

Ask and I can build the virtual-cable router EXE for whichever option you pick.

## Build

```
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
cmake --build build --config Release
```

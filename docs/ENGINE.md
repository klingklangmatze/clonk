# The audio engine `percsynth3~`

## How it works

```
MIDI -> note router -> PERC.psyn in a Cortex-M7 emulator -> pan and sends -> delay, reverb -> output
```

- **`PERC.psyn`** is the drum synth of the Polyend Tracker: compiled ARM code in a plug-in file. The engine loads the unmodified file and runs it in the Unicorn emulator.
- **Host, mixer, delay and reverb** are the C++ sources of the Tracker CE firmware, compiled natively.
- **One engine thread** calculates all instances ahead of time into ring buffers. The audio callback of Live only copies finished samples and never waits.
- **The note router** maps notes to drums and applies velocity, note and macro modulation inside the block of the note. No Max script is involved in the timing.
- **Common block grid:** all instances line up their 128-sample blocks with Live's transport (`plugsync~`), so the same note starts at the same time in every instance.

The engine runs at 44.1 kHz internally and resamples to the rate of the set.

## Changes to third-party code

### Tracker CE

| File | Change |
|---|---|
| `core/libs/Audio/effect_shortDelay.cpp/.h` | filter changes no longer clear the filter state, coefficients glide, 14-bit instead of 10-bit resolution, output limited to 16 bit; removes clicks |
| `core/source/Ptr32.h`, `mtStructs.h`, `synth/source/SynthImpl.cpp`, `PsynEmu.h`, `PsynLoader.cpp`, `tiny/optional.h` | adaptations for 64-bit computers, see `engine/source/patches/firmware_changes_desktop_port.diff` |

### Unicorn 2.1.1

| Patch | Change |
|---|---|
| `0001-jit-sim` | test aid that simulates Apple's memory protection on Linux; inactive in the delivered external |
| `0002-apple-jit-state-fix` | fixes a crash on Apple Silicon, see below |
| `0003-cross-build-sprr` | lets the macOS build run on Linux |
| `0004-windows-commit-buffer` | reserves the code buffer at once instead of installing an exception handler for the whole process |

**The Apple Silicon crash.** On Apple Silicon, memory for generated code is either writable or executable, separately for each thread. Unicorn 2.1.1 remembers this state once per engine. With nested calls, which happen when a preset is loaded, the remembered state and the real one drift apart, and the processor runs code from memory that is only writable. Patch 0002 compares against the real state of the thread. In the simulation, the original Unicorn fails on the first preset change; the patched version passes all tests.

## Limits

- 16 instances per Live process
- All instances share one processor core. In the test (a virtual Linux machine) one instance needed about 12 % of a core while playing densely.
- Loading a preset usually takes 1 to 2 ms, a few presets need up to about 18 ms. With very fast preset changes short gaps are possible; they are faded, so they do not click.

## What was tested

| Test | System | Result |
|---|---|---|
| Engine tests | Linux | 57 of 57 passed |
| Engine tests and random tests with simulated Apple memory protection | Linux | no memory protection errors |
| Same notes in 10 instances | Linux | offset 0.000 ms at 44.1 kHz, 0.021 ms at 48 kHz |
| Up to 16 instances | Windows build with Wine | no dropouts, clean exit |
| Device scripts with simulated Max environment | Linux | all passed |
| Use in Ableton Live | macOS, Apple Silicon | during development |

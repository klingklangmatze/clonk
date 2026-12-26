# Clonk

**A seven-voice drum synthesizer for Max for Live, by kkm.**

> **Built on PERC**, the drum synth engine from the Polyend Tracker. Clonk is an independent project and is not made, endorsed or supported by Polyend.

Kick, Snare, Perc, Tom, Closed Hat, Open Hat and Cymbal in one device, every sound synthesized. Clonk brings PERC into Ableton Live and adds its own interface, presets, macros and modulation. It is free.

## Download

Get [`Clonk 1.0.amxd`](device/Clonk%201.0.amxd) and drag it onto a MIDI track. One file covers macOS and Windows; there is no installer.

If macOS blocks the audio engine, follow [macOS security](docs/MACOS-SECURITY.md). It takes about a minute.

| | macOS | Windows |
|---|---|---|
| System | macOS 11 or later, Apple Silicon | Windows 10 or 11, 64 bit |
| Host | Ableton Live with Max for Live | Ableton Live with Max for Live |
| Status | developed and played in Live | audio engine tested with Wine; reports from Live on Windows are welcome |

Intel Macs are not supported. The device was saved with Max 9.2.2.

## Features

- 100 presets: Init, 52 factory presets and 47 new ones marked `[kkm]`
- Voice mode (every key plays the selected drum) and Kit mode (all seven drums on one track)
- Eight macros in Kit mode
- Two velocity slots and one note slot for modulation per drum
- Mixer with drive, 3-band EQ, tempo-synced delay and reverb
- Random Voice and Random All in three strengths, with undo
- Up to 16 instances, lined up with each other to the sample block

The [manual](docs/MANUAL.md) explains the controls.

## What is in this repository

| Folder | Contents |
|---|---|
| [`device/`](device) | the finished device, its patch and scripts as readable source, a tool to unpack and repack it |
| [`engine/`](engine) | complete source of the Max external `percsynth3~`, build scripts, tests, finished binaries |
| [`docs/`](docs) | [manual](docs/MANUAL.md), [macOS security](docs/MACOS-SECURITY.md), [building](docs/BUILDING.md), [engine](docs/ENGINE.md), [messages](docs/PROTOCOL.md) |
| [`LICENSES/`](LICENSES) | all license texts |

`SHA256SUMS.txt` lists the checksums of the finished files.

## Thanks

- **[Polyend](https://polyend.com)**, for creating PERC, opening the Tracker firmware as the [Community Edition](https://github.com/polyend/tracker-ce) and allowing PERC to be used in non-commercial projects. Clonk would not exist without it.
- **The Tracker CE contributors**, for the synth host and the effects.
- **Emilie Gillet** (Mutable Instruments) and **Wojciech Jakóbczyk**, for the reverb.
- **The Unicorn and QEMU developers**, for the emulator that runs PERC on your computer.

## License

| Part | License |
|---|---|
| Clonk's own code (patch, scripts, `[kkm]` presets, engine wrapper, tools) | MIT |
| `percsynth3~` as a built external | GNU GPL version 2, because it contains the Unicorn Engine |
| `PERC.psyn`, the synth engine itself | Polyend, proprietary; free redistribution in unmodified form for non-commercial projects |

**You may** use Clonk for your music, including music you sell, and pass Clonk on free of charge.
**You may not** sell Clonk or put it in a paid pack, because of `PERC.psyn`.

[`LICENSE.md`](LICENSE.md) names the license section behind each of these statements. [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md) lists every component.

"Polyend" and "Polyend Tracker" are names of Polyend Sp. z o.o. and are used here only to state the origin of the engine.

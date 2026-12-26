# Manual

## Quick start

1. Drag `Clonk 1.0.amxd` onto a MIDI track.
2. Choose a preset and a drum, then play.
3. Use the switch below the scope to choose the mode.

| Mode | What the keys do |
|---|---|
| Voice | every key plays the selected drum |
| Kit | all seven drums on one track |

## Notes in Kit mode

| MIDI note | Drum |
|---|---|
| 36 | Kick |
| 38 | Snare |
| 39 | Perc |
| 41, 43, 45, 47, 48, 50 | Tom, low to high |
| 42 | Closed Hat |
| 46 | Open Hat |
| 49 | Cymbal |

## Sound

- **Presets:** Init comes first, then 52 factory presets, then 47 marked `[kkm]`. Changing the preset stops ringing notes.
- **Modulation:** each drum has two velocity slots and one note slot. Each slot sends to one target with its own amount.
- **Macros (Kit mode):** eight dials that change several drums at once. Factory presets use the macros of the PERC engine; `[kkm]` presets have their own assignments. Macros 7 and 8 raise the delay and reverb sends. The small button resets all macros.
- **M on the Perc icon:** a macro is currently changing the Perc type. The heading above "Model" names the type you hear.
- **Random Voice** changes the selected drum, **Random All** all seven, in three strengths: Subtle, Medium, Wild. Models, mix and effects stay as they are. Undo brings the old sound back.
- **Reset** returns the selected drum to the preset.
- **Delay:** Time works in Free mode, Rate in Sync mode.
- **Audition:** click the waveform to hear the selected drum.

## Names

The device renames itself and its track after the drum and preset. The track name starts with the track number, for example `5 Kit - Crunchy`.

## Performance and latency

- Up to 16 Clonks can run at the same time. They share one processor core.
- The engine calculates ahead. At 44.1 kHz with a 128-sample buffer the latency is 704 samples (16 ms). The device reports it to Live, which compensates for it on playback.

## Changing the layout

Open the device in Max and use "Edit Layout". It spreads all pages below the device view, so you can move elements without overlaps. Switch it off again before saving.

## Troubleshooting

| Problem | What to do |
|---|---|
| No sound on macOS, Max window says `percsynth3~: No such object` | [macOS security](MACOS-SECURITY.md) |
| No sound, Kit mode | check that the clip uses the notes listed above |
| Crackling with many Clonks | freeze tracks or use fewer instances; they share one core |
| Something else | open an issue with your system, Live version and the text from the Max window |

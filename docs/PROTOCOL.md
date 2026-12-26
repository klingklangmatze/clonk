# Messages of `percsynth3~`

For developers who want to use the external in their own patches.

```
[percsynth3~ @resources <folder> @user <folder>]
```

| Attribute | Default | Meaning |
|---|---|---|
| `@resources` | inside the external | folder with `Synths/PERC.psyn` and `Patches/PERC/*.patch` |
| `@user` | `~/Music/percsynth/Patches` | folder for `savepatch` and `userpatch` |

All messages go to the left inlet. Outlets: left signal, right signal, messages. After loading, the object sends `ready <slot 1-16> <version>`. Errors are sent as `error <command> <text>` and appear in the Max window. A 17th object in the same process reports an error.

## MIDI

| Message | Effect |
|---|---|
| integers from `[midiin]` | raw MIDI bytes; the channel is ignored |
| `raw <status> <d1> <d2>` | one complete message through the note router |
| `note <pitch> <velocity>`, or a list of the two | note on, or note off with velocity 0 |
| `midievent <status> <d1> <d2>` | one MIDI message |
| `cc <number> <value>` | control change |
| `bend <-8192 to 8191>` | pitch bend |
| `panic`, `allnotesoff` | all notes off |

Events get a time stamp when they arrive and sound after the reported latency, on a grid of 128 samples at 44.1 kHz.

## Note router

Drums: 0 Kick, 1 Snare, 2 Perc, 3 Tom, 4 Closed Hat, 5 Open Hat, 6 Cymbal.

| Message | Effect |
|---|---|
| `route_mode <0 or 1>` | 0 = voice mode, 1 = kit mode |
| `route_voice <drum>` | drum for voice mode |
| `route_clear` | release all routed notes |
| `hitbegin <drum>`, `hit ...`, `hitend <drum>` | list of parameters that are set for every hit of this drum |
| `hitclear` | delete all lists |

`hit <drum> <parameter> <base> <min> <max> <integer> <send> <mods> {<kind> <amount> <note>} <ops> {<type> <amount> <position>}`

The engine calculates the values inside the block of the note. `hitend` replaces the complete list at once.

## Timing between instances

| Message | Effect |
|---|---|
| `hostsync <samples>` | sample counter of the host, from `plugsync~` (eighth outlet, through `prepend hostsync`); lines up the blocks of all instances |
| `syncinfo` | shows the state |
| `tempo <bpm>` | tempo for the synced delay; taken from the transport automatically |

## Presets and parameters

| Message | Reply or effect |
|---|---|
| `patches` | names of the factory and user patches |
| `patch <name>`, `patchindex <n>` | load a factory patch |
| `init` | default values of the engine |
| `savepatch <name>`, `userpatch <name>` | save or load a patch in the `@user` folder |
| `params` | one line per parameter: `param <id> <name> <min> <max> <default> <value> <isEnum>` |
| `param <id or name> [<value>]` | set or read a parameter |
| `param_norm <id or name> <0 to 1>` | set through the parameter's curve, like a dial |
| `macro <1 to 6> <0 to 100>` | Perc Type, Movement, Experiment, Timbre, EQ, Shape |
| `macromap` | macro assignments of the current patch |

## Output and effects

| Message | Range | Default |
|---|---|---|
| `volume <dB>` | -96 to 12 | -9 |
| `pan` | -100 to 100 | 0 |
| `reverb_send`, `delay_send` | 0 to 100 | 0 |
| `reverb_size`, `reverb_damp`, `reverb_predelay` | 0 to 1 | 0.5 |
| `reverb_diffusion` | 0 to 0.85 | 0.68 |
| `reverb_volume`, `delay_volume` | 0 to 100 | 86 |
| `delay_time <ms>` | 1 to 3500 | 500 |
| `delay_feedback` | 0 to 99 | 50 |
| `delay_filter <Hz>` | 100 to 20000 | 20000 |
| `delay_pingpong`, `delay_sync` | 0 or 1 | 0 |
| `delay_rate` | 0 to 18, index of the note length | 0 |

A drum reaches an effect only if the send of the part and the send of the drum are both above 0.

## Diagnosis

| Message | Reply |
|---|---|
| `version`, `info`, `state` | version, slot and patch, all output and effect values |
| `getlatency` | `latency <samples> <sample rate>` |
| `audio_reserve <1 to 16>` | reserve in engine blocks, default 4; less means lower latency and a higher risk of gaps |
| `stats` | counters for gaps and processing time |

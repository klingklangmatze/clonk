# License

Clonk consists of parts under different licenses. This page says which license applies to which part, and which section each permission is based on. The full texts are in [`LICENSES/`](LICENSES).

## 1. Clonk's own code: MIT

Copyright (c) 2026 kkm

This covers the device patch and scripts (`device/`), the `[kkm]` presets, the engine wrapper, the Max object and the emulator bridge (`engine/source/`), the tools, tests and documentation. The text is in [`LICENSES/Clonk-MIT.txt`](LICENSES/Clonk-MIT.txt).

## 2. The external `percsynth3~`: GNU GPL version 2

The built external (`percsynth3~.mxo`, `percsynth3~.mxe64`) is statically linked with the Unicorn Engine, which is licensed under GPL version 2. The external as a whole is therefore distributed under GPL version 2.

| GPLv2 | What it asks for | Where Clonk provides it |
|---|---|---|
| §1 | license text and notices travel with the program | `LICENSES/`, and inside the device |
| §2(a) | changed files are marked | patches 0001 to 0004 in `engine/third_party/unicorn_build/patches`, described in `docs/ENGINE.md` |
| §2(b) | the work as a whole is licensed under GPLv2 | this section |
| §3(a) | complete corresponding source accompanies the binary | `engine/`, including the Unicorn 2.1.1 source archive and all build scripts |

## 3. The synth engine `PERC.psyn`: Polyend, proprietary

Copyright (c) 2023-2026 Polyend Sp. z o.o. All rights reserved. Text: [`LICENSES/PERC.psyn-LICENSE-PROPRIETARY.txt`](LICENSES/PERC.psyn-LICENSE-PROPRIETARY.txt)

| Section | What it says | How Clonk follows it |
|---|---|---|
| §1 | worldwide, royalty-free license to use and redistribute the unmodified file | the file is included unmodified (checksum below) |
| §1(b) | this applies to personal, educational, research, hobbyist or open-source DIY non-commercial software projects, as long as no fee is charged | Clonk is an open-source, non-commercial software project and is free of charge |
| §2(a), (b) | no paid products, no fee for distributions that contain the file | Clonk is not sold and may not be sold |
| §2(c) | no decompiling or reverse engineering | the file runs as it is in a processor emulator |

`PERC.psyn` SHA-256: `265de81d6044251a462ac30d6d36b5008bd80cd382d3edbb9cd0edab3727a26e`

`PERC.psyn` is a work of its own. The external reads it as a data file when it starts and runs it in the emulator; its code is not linked with the code of the external. In the macOS bundle it is a separate file, in the single Windows file an unchanged block of data. It is delivered together with the external as a separate work (GPLv2 §2, last paragraph) and keeps its own license.

## 4. Code and presets from the Polyend Tracker Community Edition

Copyright (c) 2020-2026 Polyend Sp. z o.o. and Polyend Tracker Community Edition Contributors. Text: [`LICENSES/TrackerCE-LICENSE.txt`](LICENSES/TrackerCE-LICENSE.txt), source: <https://github.com/polyend/tracker-ce>

| Section | What it says | How it applies |
|---|---|---|
| Part 1 | source code, synth host and DSP modules are under the MIT License | the synth host, mixer, delay and reverb in `engine/firmware/` |
| Part 2 §1(c) | individual components and DSP may be reused in your own software, plugins named expressly | this is what Clonk does |
| Part 2 §2(a) to (c) | no commercial clones of the complete firmware | Clonk contains no sequencer, sampler, user interface or firmware image, and is not sold |
| Part 2 §2(d) | no rights to the names "Polyend" and "Polyend Tracker" | the product is called Clonk; the names only state the origin |

The 52 factory presets come from the same repository. Its SD card note (`engine/firmware/sd-card/System/info.txt`) names the MIT License, and CC BY-NC 4.0 for demo projects and samples. Clonk contains no demo projects or samples; the presets are passed on with attribution and free of charge.

## What this means for you

| You want to | | Based on |
|---|---|---|
| make, release and sell music with Clonk | yes | the licenses above cover the software, not the sound you record; Tracker CE Part 2 §1(a) also expressly permits commercial music made with the firmware |
| pass Clonk on free of charge | yes | PERC §1(b), GPLv2 §1 and §3; keep the license texts and the source or the link to it |
| change Clonk and publish your version free of charge | yes | MIT, GPLv2 §2; leave `PERC.psyn` unmodified and publish your changes to the external |
| sell Clonk or include it in a paid pack | no | PERC §2(a), (b) |
| change or decompile `PERC.psyn` | no | PERC §1 and §2(c) |
| use Clonk's own MIT code in another project, paid or free | yes | MIT; leave out `PERC.psyn`, the external and the factory presets |

All parts come without any warranty.

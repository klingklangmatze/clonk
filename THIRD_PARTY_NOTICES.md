# Third-party notices

Every component that is part of Clonk 1.0. The sections behind each permission are in [`LICENSE.md`](LICENSE.md).

| Component | Copyright | License | Text in `LICENSES/` | Used for |
|---|---|---|---|---|
| PERC.psyn | 2023-2026 Polyend Sp. z o.o. | proprietary, free non-commercial redistribution (§1(b)) | `PERC.psyn-LICENSE-PROPRIETARY.txt` | the drum synthesis; unmodified |
| Polyend Tracker CE: synth host, mixer, amplifier, delay, reverb wrapper, EQ formula | 2020-2026 Polyend Sp. z o.o. and contributors | MIT (Part 1) with a restriction on commercial clones (Part 2) | `TrackerCE-LICENSE.txt`, `TrackerCE-NOTICE.txt` | signal path and effects; `effect_shortDelay` modified |
| 52 factory presets | Polyend Sp. z o.o. and contributors | as published in the Tracker CE repository | `TrackerCE-LICENSE.txt` | presets 2 to 53 |
| Polyverb reverb core | 2014 Emilie Gillet (Mutable Instruments), adapted by Wojciech Jakóbczyk | MIT | `MutableInstruments-LICENSE.txt` | reverb |
| Teensy core and audio library | PJRC.COM, LLC; Paul Stoffregen | MIT-style, notices in the source files | `engine/firmware/core/libs/Audio/` | audio stream, mixer |
| Unicorn Engine 2.1.1 | Nguyen Anh Quynh, Dang Hoang Vu and contributors | GPL version 2 | `Unicorn-COPYING-GPLv2.txt`, `Unicorn-CREDITS.txt` | processor emulation; modified, patches 0001 to 0004 |
| QEMU (inside Unicorn) | Fabrice Bellard and QEMU contributors | GPL version 2, parts LGPL | `Unicorn-QEMU-LICENSE.txt`, `Unicorn-QEMU-COPYING.LIB.txt` | processor emulation |
| nanopb | 2011 Petteri Aimonen | zlib | `nanopb-LICENSE.txt` | reading preset files |
| fmt | 2012 to present Victor Zverovich | MIT | `fmt-LICENSE.rst.txt` | text formatting |
| Boost, tiny::optional | the respective authors | Boost Software License 1.0 | `Boost-LICENSE_1_0.txt`, `tiny-LICENSE.txt` | C++ headers |
| LLVM libc++, libc++abi | LLVM contributors | Apache License 2.0 with LLVM exceptions | `LLVM-libcxx-LICENSE.txt` | C++ library, macOS build |
| GCC runtime libraries | Free Software Foundation | GPL version 3 with GCC Runtime Library Exception 3.1 | <https://www.gnu.org/licenses/gcc-exception-3.1.html> | Windows build; the exception permits distribution in compiled programs under any license |
| mingw-w64 runtime | mingw-w64 contributors | permissive (public domain, MIT, BSD, ZPL) | <https://www.mingw-w64.org> | Windows build |
| Max SDK | 2021 Cycling '74 | MIT-style | `MaxSDK-LICENSE.md` | interface to Max |

`TrackerCE-NOTICE.txt` is the notice file of the Tracker CE firmware. It also lists components that are not part of Clonk, for example hardware drivers and fonts.

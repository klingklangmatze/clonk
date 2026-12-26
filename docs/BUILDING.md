# Building

## The device

`device/source/` holds the patch (`Clonk.json`) and the scripts. Change them there and pack a new device:

```sh
python3 device/tools/amxd.py pack "device/Clonk 1.0.amxd" device/source "My Clonk.amxd"
```

The audio engine and the license texts are taken from the first file. With unchanged sources the result is identical to the original, byte for byte. `amxd.py list` shows the contents of a device, `amxd.py unpack` writes them to a folder.

You can also open the device in Max, edit and save it there.

Max finds scripts by file name. If two versions of Clonk are open and a script differs, give the changed script a new name, in the patch as well.

## The external

You need the [Max SDK base](https://github.com/Cycling74/max-sdk-base). Run all commands in `engine/`.

| Target | Command | Needs |
|---|---|---|
| macOS, on a Mac | `./build_mac.command /path/to/max-sdk-base` | Apple Silicon, Xcode Command Line Tools |
| macOS, on Linux | `tools/cross_build_mxo.sh /path/to/max-sdk-base` | Zig 0.13 (`pip install ziglang==0.13.0`), LLVM 18 `ld64.lld`, `rcodesign` |
| Windows, on Linux | `tools/build_windows.sh /path/to/max-sdk-base` | `g++-mingw-w64-x86-64-posix` |

The binaries in `engine/externals/` were made with the two Linux scripts. `build_mac.command` has not been run for this release.

### Unicorn

The static Unicorn libraries are in `engine/third_party/unicorn/lib`. To build them from the included source archive:

```sh
third_party/unicorn_build/build_unicorn.sh           # macOS arm64 and Linux
third_party/unicorn_build/build_unicorn_windows.sh   # Windows
```

### Put a new external into the device

1. Copy the new `percsynth3~.mxo` or `percsynth3~.mxe64` to a folder in Max's search path.
2. Open Clonk in Max, unfreeze it and check in the Max window that the new version loads.
3. Freeze the device and save it.

Freezing on one system embeds the external for that system. Keep the original device if you need both in one file.

### Tests

```sh
tests/run_all_tests.sh host-gcc
```

This runs on 64-bit Linux without Max. It tests the engine, simulates the memory protection of Apple Silicon and runs a stress test. Add the path to the Max SDK as the second argument to test the Max object as well.

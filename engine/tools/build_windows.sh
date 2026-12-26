#!/usr/bin/env bash
# Cross-build of externals/percsynth3~.mxe64 (Windows x64, one file, resources inside) on Linux with mingw-w64.
#   apt install g++-mingw-w64-x86-64-posix cmake;  tools/build_windows.sh /path/to/max-sdk-base
# Unicorn: third_party/unicorn/lib/libunicorn-windows-x86_64.a, built from the 2.1.1 tarball with
# third_party/unicorn_build/build_unicorn_windows.sh (patches 0001-0004).
set -euo pipefail
cd "$(dirname "$0")/.."
SDK="${1:?path to max-sdk-base}"; CXX=x86_64-w64-mingw32-g++-posix
python3 tools/build.py win
mkdir -p build/win-ext externals
$CXX $(cat build/win/engine_flags.txt) -DWIN_VERSION -DMAXAPI_USE_MSCRT -DNOMINMAX \
    -I"$SDK/c74support" -I"$SDK/c74support/max-includes" -I"$SDK/c74support/msp-includes" -w \
    -c source/max/percsynth_max.cpp -o build/win-ext/max.o
$CXX -shared -static -s -o "externals/percsynth3~.mxe64" build/win-ext/max.o \
    -Wl,--whole-archive build/win/libpercsynth.a -Wl,--no-whole-archive \
    third_party/unicorn/lib/libunicorn-windows-x86_64.a \
    "$SDK/c74support/max-includes/x64/MaxAPI.lib" "$SDK/c74support/msp-includes/x64/MaxAudio.lib" \
    -lwinmm -lavrt -lws2_32 -Wl,--exclude-all-symbols
ls -la externals/percsynth3~.mxe64

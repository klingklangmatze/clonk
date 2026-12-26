#!/usr/bin/env bash
# Native build of percsynth3~.mxo on an Apple-Silicon Mac (Xcode Command Line Tools, Max SDK).
#   ./build_mac.command /path/to/max-sdk-base
# Uses Apple clang (tools/build.py mac-native) and signs ad hoc with codesign. Nothing in macOS security
# settings is changed. Unicorn: third_party/unicorn/lib/libunicorn-macos-arm64.a (or rebuild it with
# third_party/unicorn_build/build_unicorn.sh using a native toolchain file).
set -euo pipefail
cd "$(dirname "$0")"
SDK="${1:?path to max-sdk-base}"
B=build/mac-native
python3 tools/build.py mac-native
MAXINC="-I$SDK/c74support -I$SDK/c74support/max-includes -I$SDK/c74support/msp-includes"
mkdir -p build/native
clang++ -arch arm64 -mmacosx-version-min=11.0 $(cat $B/engine_flags.txt) $MAXINC -fvisibility=hidden -w \
    -c source/max/percsynth_max.cpp -o build/native/percsynth_max.o
UFLAGS=$(tr -d "'\"" < "$SDK/script/max-linker-flags.txt")
clang++ -arch arm64 -mmacosx-version-min=11.0 -bundle -o build/native/percsynth3~ build/native/percsynth_max.o \
    -Wl,-force_load,$B/libpercsynth.a third_party/unicorn/lib/libunicorn-macos-arm64.a \
    -F"$SDK/c74support/msp-includes" -framework MaxAudioAPI $UFLAGS -Wl,-exported_symbol,_ext_main -Wl,-dead_strip
MXO="externals/percsynth3~.mxo"; VERSION=$(cat VERSION)
rm -rf "$MXO"; mkdir -p "$MXO/Contents/MacOS" "$MXO/Contents/Resources"
cp build/native/percsynth3~ "$MXO/Contents/MacOS/percsynth3~"
printf 'iLaX????' > "$MXO/Contents/PkgInfo"
sed -e "s/@VERSION@/$VERSION/g" -e "s/@SHORTVERSION@/${VERSION%%-*}/g" tools/Info.plist.in > "$MXO/Contents/Info.plist"
cp -R resources/Synths resources/Patches "$MXO/Contents/Resources/"
mkdir -p "$MXO/Contents/Resources/LICENSES"; cp -R LICENSES/. "$MXO/Contents/Resources/LICENSES/"
codesign --force --sign - "$MXO"
codesign --verify --verbose "$MXO"
echo "built $MXO"

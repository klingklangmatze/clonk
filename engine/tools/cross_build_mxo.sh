#!/usr/bin/env bash
# Cross-build of externals/percsynth3~.mxo for macOS arm64 on Linux (how the delivered binary was made).
#   Compiler: Zig 0.13 (clang 18 + Apple-target libc headers + libc++; pip install ziglang==0.13.0)
#             via tools/xbin/mac-cc, mac-c++ (-target aarch64-macos.11.0)
#   Linker:   LLVM ld64.lld 18 (Mach-O MH_BUNDLE)
#   Signing:  rcodesign (apple-codesign), ad-hoc, Info.plist + resources sealed
#   Unicorn:  third_party/unicorn/lib/libunicorn-macos-arm64.a (Unicorn 2.1.1, ARM target only)
# On a Mac use build_mac.command instead (Apple clang + codesign).
#   tools/cross_build_mxo.sh /path/to/max-sdk-base
set -euo pipefail
cd "$(dirname "$0")/.."
SDK="${1:?path to max-sdk-base}"
LD="${LD64:-ld64.lld-18}"
ZIG="${ZIG:-python3 -m ziglang}"
B=build/mac
OUT=build/cross; rm -rf "$OUT"; mkdir -p "$OUT"
LOG=test-results/cross_build_mxo.log; mkdir -p test-results; : > "$LOG"
say() { echo "$@" | tee -a "$LOG"; }

say "== 1. engine for aarch64-macos (tools/build.py mac)"
python3 tools/build.py mac 2>&1 | tee -a "$LOG" | tail -4

say "== 2. Max wrapper source/max/percsynth_max.cpp"
MAXINC="-I$SDK/c74support -I$SDK/c74support/max-includes -I$SDK/c74support/msp-includes"
tools/xbin/mac-c++ $(cat $B/engine_flags.txt) $MAXINC -fvisibility=hidden -w \
    -c source/max/percsynth_max.cpp -o "$OUT/percsynth_max.o" 2>&1 | tee -a "$LOG"

say "== 3. link"
echo 'int perc_probe(){return 0;}' > "$OUT/probe.cpp"
LIBCXX=$($ZIG c++ -target aarch64-macos.11.0 -O2 -fPIC -shared -o "$OUT/probe.dylib" "$OUT/probe.cpp" -v 2>&1 |
         grep -oE '[^ "]*libc\+\+(abi)?\.a' | sort -u)
ZLIB="$($ZIG env | python3 -c 'import json,sys;print(json.load(sys.stdin)["lib_dir"])')"
UFLAGS=$(tr -d "'\"" < "$SDK/script/max-linker-flags.txt" | sed 's/-Wl,-U,/-U /g')
say "  libc++ (static, from Zig): $LIBCXX"
# -force_load: PolySynth registers its instrument types from static initialisers
$LD -arch arm64 -platform_version macos 11.0 11.0 -bundle -o "$OUT/percsynth3~" "$OUT/percsynth_max.o" \
    -force_load $B/libpercsynth.a third_party/unicorn/lib/libunicorn-macos-arm64.a \
    $LIBCXX "$ZLIB/libc/darwin/libSystem.tbd" -F"$SDK/c74support/msp-includes" -framework MaxAudioAPI $UFLAGS \
    -exported_symbol _ext_main -dead_strip 2>&1 | tee -a "$LOG"

say "== 4. bundle"
MXO="externals/percsynth3~.mxo"; VERSION=$(cat VERSION)
rm -rf "$MXO"; mkdir -p "$MXO/Contents/MacOS" "$MXO/Contents/Resources"
cp "$OUT/percsynth3~" "$MXO/Contents/MacOS/percsynth3~"
printf 'iLaX????' > "$MXO/Contents/PkgInfo"
sed -e "s/@VERSION@/$VERSION/g" -e "s/@SHORTVERSION@/${VERSION%%-*}/g" tools/Info.plist.in > "$MXO/Contents/Info.plist"
# PERC.psyn (unmodified) + the PERC factory patches
cp -R resources/Synths resources/Patches "$MXO/Contents/Resources/"
mkdir -p "$MXO/Contents/Resources/LICENSES"; cp -R LICENSES/. "$MXO/Contents/Resources/LICENSES/"

say "== 5. sign + verify"
if command -v rcodesign >/dev/null; then
  rcodesign sign "$MXO" 2>&1 | tail -3 | tee -a "$LOG"   # no key given = ad-hoc signature
else
  say "  rcodesign not found: binary keeps the ad-hoc linker signature only (Info.plist/resources unsealed)"
fi
python3 tools/check_codesig.py "$MXO" 2>&1 | tee -a "$LOG"
file "$MXO/Contents/MacOS/percsynth3~" | tee -a "$LOG"
say "== 6. Mach-O checks (dylibs, exports, every import resolved)"
python3 tools/inspect_mxo.py "$MXO" "$SDK" 2>&1 | tee -a "$LOG"

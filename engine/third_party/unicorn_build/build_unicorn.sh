#!/usr/bin/env bash
# Rebuilds the static Unicorn 2.1.1 libraries in third_party/unicorn/lib from the source tarball, with the
# percsynth~ patches (ARM target only, Release, no tests/logging/tracer):
#   patches/0001-jit-sim.diff              test instrumentation, inactive unless UC_JIT_SIM is defined
#   patches/0002-apple-jit-state-fix.diff  Apple-Silicon JIT state fix (see docs/ENGINE.md)
#   patches/0003-cross-build-sprr.diff     cross build: qemu/configure cannot run its SPRR probe on the build
#                                          machine; UC_ASSUME_SPRR=1 enables the Apple-Silicon JIT switching
# Outputs:
#   libunicorn-macos-arm64.a        Zig 0.13 cross toolchain (tools/xbin)   -> the external
#   libunicorn-linux-x86_64.a       host compiler                           -> Linux tests
#   libunicorn-linux-x86_64-jitsim.a  host compiler, -DUC_JIT_SIM           -> Linux tests with the emulated
#                                     per-thread JIT write protection of Apple Silicon
set -euo pipefail
cd "$(dirname "$0")/../.."
W=build/unicorn; rm -rf "$W"; mkdir -p "$W"
tar xzf third_party/unicorn/unicorn-2.1.1.tar.gz -C "$W"
( cd "$W" && mkdir -p a && mv unicorn-2.1.1 a/ && cp -r a b && cd b &&
  patch -p1 < ../../../third_party/unicorn_build/patches/0001-jit-sim.diff &&
  patch -p1 < ../../../third_party/unicorn_build/patches/0002-apple-jit-state-fix.diff &&
  patch -p1 < ../../../third_party/unicorn_build/patches/0003-cross-build-sprr.diff )
SRC="$W/b/unicorn-2.1.1/src"
# the sdist keeps bundle_static.cmake next to CMakeLists.txt, CMakeLists.txt expects it in cmake/
mkdir -p "$SRC/cmake" && cp "$SRC/bundle_static.cmake" "$SRC/cmake/"
OPTS="-DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=OFF -DUNICORN_ARCH=arm -DUNICORN_BUILD_TESTS=OFF -DUNICORN_LOGGING=OFF -DUNICORN_TRACER=OFF"
J=$(nproc)
# tools/xbin/libtool: "libtool -static" replacement for the bundling step of the CMake build
( export UC_ASSUME_SPRR=1 PATH="$PWD/tools/xbin:$PATH"
  cmake -S "$SRC" -B "$W/mac" $OPTS -DCMAKE_TOOLCHAIN_FILE="$PWD/third_party/unicorn_build/mac.cmake" && cmake --build "$W/mac" -j"$J" )
grep -q "define HAVE_SPRR 1" "$W/mac/config-host.h" || { echo "HAVE_SPRR missing: the JIT switching would be compiled out"; exit 1; }
cmake -S "$SRC" -B "$W/linux" $OPTS && cmake --build "$W/linux" -j"$J"
cmake -S "$SRC" -B "$W/linux-jitsim" $OPTS -DCMAKE_C_FLAGS="-DUC_JIT_SIM" && cmake --build "$W/linux-jitsim" -j"$J"
# the CMake build of Unicorn 2.1.1 writes the complete static library as libunicorn.a
cp "$W/mac/libunicorn.a" third_party/unicorn/lib/libunicorn-macos-arm64.a
cp "$W/linux/libunicorn.a" third_party/unicorn/lib/libunicorn-linux-x86_64.a
cp "$W/linux-jitsim/libunicorn.a" third_party/unicorn/lib/libunicorn-linux-x86_64-jitsim.a

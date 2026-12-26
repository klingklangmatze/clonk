#!/usr/bin/env bash
# Rebuilds third_party/unicorn/lib/libunicorn-windows-x86_64.a from the source tarball with mingw-w64.
#   apt install g++-mingw-w64-x86-64-posix cmake;  third_party/unicorn_build/build_unicorn_windows.sh
# Applies patches 0001-0004. Patch 0004 replaces Unicorn's process-wide exception handler on Windows.
set -euo pipefail
cd "$(dirname "$0")/../.."
W="$PWD/build/unicorn-win"; P="$PWD/third_party/unicorn_build"; rm -rf "$W"; mkdir -p "$W/b"
tar xzf third_party/unicorn/unicorn-2.1.1.tar.gz -C "$W/b"
( cd "$W/b" && for d in "$P"/patches/000[1-4]-*.diff; do patch -p1 < "$d"; done )
SRC="$W/b/unicorn-2.1.1/src"
mkdir -p "$SRC/cmake" && cp "$SRC/bundle_static.cmake" "$SRC/cmake/"
cmake -S "$SRC" -B "$W/out" -DCMAKE_TOOLCHAIN_FILE="$P/win.cmake" -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_SHARED_LIBS=OFF -DUNICORN_ARCH=arm -DUNICORN_BUILD_TESTS=OFF -DUNICORN_LOGGING=OFF -DUNICORN_TRACER=OFF
cmake --build "$W/out" -j"$(nproc)"
cp "$W/out/libunicorn.a" third_party/unicorn/lib/libunicorn-windows-x86_64.a

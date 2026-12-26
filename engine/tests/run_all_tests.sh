#!/usr/bin/env bash
# Builds the engine for the Linux host and runs all tests.
#   tests/run_all_tests.sh [host-gcc|host-clang] [max-sdk-base] [quick]
# test_engine        engine: PERC, patches, part output stage, reverb, delay, slots, resampling, threads
#                    (twice: normal Unicorn and Unicorn with the emulated Apple-Silicon JIT protection)
# test_fuzz          random patches/params/notes/FX/vector sizes (deterministic seeds), JIT simulation on
# test_stress        clicks, faded dropouts, latency, >= 1000 patch changes during real-time playback with
#                    parallel instances, 44.1/48/96 kHz, vectors 64..1024, create/delete; JIT simulation on
# test_max_wrapper   the unchanged Max wrapper source/max/percsynth_max.cpp on the fake Max kernel
#                    (only when the Max SDK path is given or MAX_SDK is set)
# With the JIT simulation every execution of generated code while the thread is writable (an Instruction
# Abort on Apple Silicon) aborts the test (JIT_SIM_ABORT=1).
set -euo pipefail
cd "$(dirname "$0")/.."
P="${1:-host-gcc}"; S="${2:-${MAX_SDK:-}}"; Q="${3:-}"
CXX=g++; [ "$P" = host-clang ] && CXX=clang++
python3 tools/build.py "$P" | tail -2
B=build/$P; F=$(cat $B/engine_flags.txt)
UC=third_party/unicorn/lib/libunicorn-linux-x86_64.a
UCSIM=third_party/unicorn/lib/libunicorn-linux-x86_64-jitsim.a
SIM=tests/jitsim/jit_sim_fault.cpp
LIBS="$B/libpercsynth.a"
SYS="-lpthread -lm -ldl"
mkdir -p test-results/wav
$CXX $F -O2 tests/test_engine.cpp $LIBS $UC $SYS -o $B/test_engine
$CXX $F -O2 tests/test_engine.cpp $SIM $LIBS $UCSIM $SYS -o $B/test_engine_jitsim
$CXX $F -O2 tests/test_fuzz.cpp $SIM $LIBS $UCSIM $SYS -o $B/test_fuzz
$CXX $F -O2 tests/test_stress.cpp $SIM $LIBS $UCSIM $SYS -o $B/test_stress
export JIT_SIM_ABORT=1
$B/test_engine resources test-results/wav | tee test-results/test_engine_$P.txt
$B/test_engine_jitsim resources | tee test-results/test_engine_jitsim_$P.txt
for seed in 1 2 3; do $B/test_fuzz resources 200 $seed; done | tee test-results/test_fuzz_$P.txt
$B/test_stress resources $Q | tee test-results/test_stress_$P.txt
if [ -n "$S" ]; then
  C=$S/c74support
  $CXX $F -Itests/fake_max -Itests/fake_max/macstubs -I$C -I$C/max-includes -I$C/msp-includes -w \
      tests/test_max_wrapper.cpp tests/fake_max/fake_max.cpp source/max/percsynth_max.cpp $LIBS $UC $SYS -rdynamic \
      -o $B/test_max_wrapper
  $B/test_max_wrapper resources | tee test-results/test_max_wrapper_$P.txt
fi
grep -h "passed\|^PASS fuzz\|^FAIL" test-results/*_$P.txt

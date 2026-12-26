#!/usr/bin/env python3
"""Builds the percsynth~ engine into one static library.

  tools/build.py host-gcc     g++ / gcc                                  -> build/host-gcc/libpercsynth.a
  tools/build.py host-clang   clang++ / clang                            -> build/host-clang/
  tools/build.py mac          zig c++ -target aarch64-macos.11.0 (tools/xbin) -> build/mac/
  tools/build.py win          mingw-w64 g++ (posix threads)              -> build/win/
  tools/build.py mac-native   Apple clang on a Mac (-arch arm64)         -> build/mac-native/

Only these sources are compiled (all MIT, see LICENSES/), nothing else of the Tracker CE firmware:
  synth/ (PolySynth host), util/ (AudioCS, nanopb, fmt),
  core/libs/Audio: AudioStream, synth_PolySynth, amplifier, mixer, dspApplyGain,
                   effect_polyverb (+ Polyverb/), effect_shortDelay
  source/: percsynth~ engine, PsynEmu (Cortex-M7 emulation, Unicorn), resampler

Environment: CXX, CC, AR, JOBS, FW (Tracker CE source tree, default ./firmware), UNICORN_INC.
"""
import json, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent
FW = Path(os.environ.get("FW", HERE / "firmware")).resolve()
SRC = HERE / "source"
profile = sys.argv[1] if len(sys.argv) > 1 else "host-gcc"
XB = HERE / "tools" / "xbin"
defaults = {
    "host-gcc": ("g++", "gcc", "ar"),
    "host-clang": ("clang++", "clang", "ar"),
    "mac": (str(XB / "mac-c++"), str(XB / "mac-cc"), str(XB / "mac-ar")),
    "win": ("x86_64-w64-mingw32-g++-posix", "x86_64-w64-mingw32-gcc-posix", "x86_64-w64-mingw32-ar"),
    "mac-native": ("clang++ -arch arm64 -mmacosx-version-min=11.0", "clang -arch arm64 -mmacosx-version-min=11.0", "ar"),
}[profile]
CXX = os.environ.get("CXX", defaults[0]).split()
CC = os.environ.get("CC", defaults[1]).split()
AR = os.environ.get("AR", defaults[2]).split()
OUT = HERE / "build" / profile
UNICORN_INC = os.environ.get("UNICORN_INC", str(HERE / "third_party/unicorn/include"))
OUT.mkdir(parents=True, exist_ok=True)
is_clang = profile not in ("host-gcc", "win")
VERSION = (HERE / "VERSION").read_text().strip()

# Tracker CE core flags (firmware compile.py) for the core/libs/Audio sources and our engine
cflags = ["-std=gnu++20", "-DPLATFORM_IMX", "-DTRACKER_MINI", "-DFEATURE_SYNTH", "-DAUDIO_NULL_IS_SILENCE=1",
          "-include", "cassert", "-fwrapv", "-funsigned-char", "-O2", "-fno-fast-math", "-ffunction-sections",
          "-fdata-sections", "-fPIC", "-ffp-contract=off"]
if is_clang:
    cflags += ["-Wno-ignored-optimization-argument"]
cinc = ["-I", str(SRC / "perc" / "shim")]  # shims first (Synth.h, Tracker.h, Platform.h, mtSequencer.h, ...)
cinc += sum((["-I", str(FW / d)] for d in [
    "desktop/platform/config_shim", "desktop/platform/shim", "core/config", "core/include", "core/libs",
    "core/libs/Audio", "core/libs/Audio/utility", "core/libs/Audio/Polyverb", "core/libs/ElapsedMillis",
    "core/source", "core/AudioEngine/ConstantValues", "synth/include", "util/include", "util/3rdparty",
    "util/3rdparty/fmt/include"]), [])
# PolySynth flags (firmware synth/makefile, as built for the Tracker CE)
sflags = ["-std=c++20", "-include", "cstdint", "-DPRODUCT_TRACKER_PLUS", "-DNDEBUG", "-O2", "-fsingle-precision-constant",
          "-funsigned-char", "-ffunction-sections", "-fdata-sections", "-fPIC", "-ffp-contract=off", "-w"]
if is_clang:
    sflags += ["-Wno-ignored-optimization-argument", "-Wno-c++11-narrowing"]
sinc = [f"-I{FW}/synth/{d}" for d in ["include", "config", "source", ""]] + \
    [f"-I{FW}/synth-plugin-sdk/include", f"-I{FW}/util/3rdparty/nanopb", f"-I{FW}/util/3rdparty", f"-I{FW}/util/include"]

if profile == "win":  # the trimmed boost has no platform/win32.hpp; time_t etc. as in mingw-w64
    for fl in (cflags, sflags):
        fl[:] = [x for x in fl if x not in ("-fPIC", "-fdata-sections")] + ["-DBOOST_NO_PLATFORM_CONFIG", "-D_WIN32_WINNT=0x0A00", "-DUNICORN_STATIC"]

synth = sorted((FW / "synth/source").rglob("*.c")) + sorted((FW / "util/3rdparty/nanopb").glob("pb_*.c")) + \
    [FW / "util/3rdparty/fmt/format.cc"] + sorted((FW / "synth/source").rglob("*.cpp")) + \
    sorted((FW / "synth/config").rglob("*.cpp")) + [FW / "util/source/AudioCS.cpp"]
audio = [FW / "core/libs/Audio" / f for f in ["AudioStream.cpp", "synth_PolySynth.cpp", "amplifier.cpp", "mixer.cpp",
                                              "dspApplyGain.cpp", "effect_shortDelay.cpp"]]
ours = [SRC / "perc/PercEngine.cpp", SRC / "perc/PolyverbSlots.cpp", SRC / "psyn/PsynEmu.cpp", SRC / "util/Resampler.cpp"]
if profile == "win":  # one-file external: resources inside the binary
    subprocess.run([sys.executable, str(HERE / "tools/embed.py"), str(HERE / "resources"), str(OUT / "Embedded.cpp")], check=True)
    ours.append(OUT / "Embedded.cpp")
else:
    ours.append(SRC / "perc/EmbeddedNone.cpp")
slots = [(SRC / "perc/PolyverbSlot.cpp", k) for k in range(16)]
ourinc = ["-I", str(SRC / "perc"), "-I", str(SRC / "util"), "-I", UNICORN_INC, "-I", str(FW / "synth/source/synths")]


def obj(kind, p, tag=""):
    try:
        rel = str(p.relative_to(HERE))
    except ValueError:
        rel = "fw/" + str(p.relative_to(FW))
    return OUT / kind / (rel.replace("/", "__") + tag + ".o")


def up_to_date(o, cmdline):
    d, c = o.with_suffix(".d"), o.with_suffix(".cmd")
    if not o.exists() or not d.exists() or not c.exists() or c.read_text() != cmdline:
        return False
    t = o.stat().st_mtime
    deps = d.read_text().replace("\\\n", " ").split(":", 1)[-1].split()
    try:
        return all(Path(x).stat().st_mtime <= t for x in deps)
    except FileNotFoundError:
        return False


def one(job):
    kind, p, slot = job
    o = obj(kind, p, "" if slot is None else f".slot{slot}")
    o.parent.mkdir(parents=True, exist_ok=True)
    dep = ["-MMD", "-MF", str(o.with_suffix(".d"))]
    if kind == "synth":
        if p.suffix == ".c":
            cmd = CC + ["-std=gnu11"] + [f for f in sflags if not f.startswith("-std=") and f not in ("cstdint", "-include")] + sinc
        else:
            cmd = CXX + sflags + sinc
    elif kind == "audio":
        cmd = CXX + cflags + ["-w"] + cinc
        if p.name == "effect_shortDelay.cpp":
            # the umbrella Audio.h of the Tracker library would pull in every audio object; the shim
            # defines its include guard first and gives the same two interrupt macros
            cmd += ["-include", str(SRC / "perc/shim/Audio.h")]
    else:
        cmd = CXX + cflags + ["-Wall", "-Wno-unused-function", f'-DPERCSYNTH_VERSION="{VERSION}"'] + ourinc + cinc
        if slot is not None:
            cmd += [f"-DPERC_SLOT={slot}"]
    cmd += dep + ["-c", str(p), "-o", str(o)]
    cmdline = " ".join(cmd)
    if up_to_date(o, cmdline):
        return {"kind": kind, "o": str(o), "file": str(p), "ok": True, "cached": True, "stderr": ""}
    r = subprocess.run(cmd, text=True, capture_output=True)
    if r.returncode == 0:
        o.with_suffix(".cmd").write_text(cmdline)
    warn = [l for l in r.stderr.splitlines() if "warning" in l] if kind == "perc" else []
    return {"kind": kind, "o": str(o), "file": str(p), "ok": r.returncode == 0, "cached": False,
            "stderr": r.stderr[-4000:] if r.returncode else "", "warnings": warn}


jobs = [("synth", p, None) for p in synth] + [("audio", p, None) for p in audio] + \
    [("perc", p, None) for p in ours] + [("perc", p, k) for p, k in slots]
with ThreadPoolExecutor(int(os.environ.get("JOBS", str(os.cpu_count() or 2)))) as ex:
    res = list(ex.map(one, jobs))
lib = OUT / "libpercsynth.a"
lib.unlink(missing_ok=True)
subprocess.run(AR + ["rcs", str(lib)] + [r["o"] for r in res if r["ok"]], check=True)
summary = {"version": VERSION, "profile": profile,
           "objects": {k: {"total": sum(r["kind"] == k for r in res), "ok": sum(r["kind"] == k and r["ok"] for r in res),
                           "rebuilt": sum(r["kind"] == k and not r["cached"] for r in res)} for k in ("synth", "audio", "perc")},
           "failed": [r["file"] for r in res if not r["ok"]],
           "warnings_in_own_code": sum(len(r.get("warnings", [])) for r in res)}
(OUT / "build_summary.json").write_text(json.dumps(summary, indent=1))
(OUT / "engine_flags.txt").write_text(" ".join(cflags + ourinc + cinc))
print(json.dumps(summary["objects"]), "failed:", len(summary["failed"]))
for r in res:
    if not r["ok"]:
        print("FAIL", r["file"])
        print(r["stderr"])
    for w in r.get("warnings", []):
        print("WARN", w)
sys.exit(1 if summary["failed"] else 0)

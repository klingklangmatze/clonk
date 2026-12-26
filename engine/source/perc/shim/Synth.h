// percsynth~ shim for the original core/libs/Audio/synth_PolySynth.cpp (compiled unchanged).
// Provides the members of the Tracker's Synth class that PolySynth::update() reads: the three
// synth parts and the polysynth::Synth that renders them. percsynth~ uses part 0 of each slot,
// parts 1 and 2 stay at 0 voices (PolySynth::update() skips them, as in the Tracker).
#pragma once
#include "PolySynth/Instrument.h"
#include "PolySynth/Patch.h"
#include "PolySynth/Synth.h"
#include "config.h"
#include <array>
#include <atomic>
#include <memory>

class Synth
{
  public:
    struct Part
    {
        std::atomic<bool> loading{ false };
        std::shared_ptr<polysynth::Instrument> instrument;
        std::shared_ptr<polysynth::Patch> patch;
    };
    std::array<Part, kSynthParts> parts;
    std::shared_ptr<polysynth::Synth> synth;
};

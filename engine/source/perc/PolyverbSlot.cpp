// Compiled kMaxSlots times (-DPERC_SLOT=0..7). See PolyverbSlot.hpp.
#ifndef PERC_SLOT
#error "PERC_SLOT required"
#endif
#define PERC_CAT2(a, b) a##b
#define PERC_CAT(a, b) PERC_CAT2(a, b)
#define AudioEffectPolyverb PERC_CAT(AudioEffectPolyverb_slot, PERC_SLOT)
#define externalRamReverbBuff PERC_CAT(percExternalRamReverbBuff_slot, PERC_SLOT)
#include "effect_polyverb.cpp" // original Tracker CE source, unchanged
#include "PolyverbSlot.hpp"
#include "mtStructs.h"

uint16_t externalRamReverbBuff[REVERB_MEMORY_SIZE / 2]{};

namespace percsynth
{
namespace
{
struct Impl final : PolyverbSlot
{
    AudioEffectPolyverb fx;
    AudioStream* stream() override { return &fx; }
    void update() override { fx.update(); }
    void reset() override { fx.reset(); }
    void unblockUpdate() override { fx.unblockUpdate(); }
    void setAmount(float v) override { fx.setAmount(v); }
    void setTime(float v) override { fx.setTime(v); }
    void setDamp(float v) override { fx.setDamp(v); }
    void SetDiffusion(float v) override { fx.SetDiffusion(v); }
    void SetPredelayLength(float v) override { fx.SetPredelayLength(v); }
    bool isActive() override { return fx.isActive(); }
};
} // namespace
PolyverbSlot* PERC_CAT(makePolyverbSlot, PERC_SLOT)()
{
    static Impl* impl = new Impl; // never destroyed: the AudioStream list of the firmware keeps it
    return impl;
}
} // namespace percsynth

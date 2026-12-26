// One Tracker master reverb (AudioEffectPolyverb, original source) per percsynth~ slot.
// effect_polyverb.cpp keeps its delay memory in a file-static array and one global array, so one
// translation unit holds exactly one reverb. PolyverbSlot.cpp includes the original
// effect_polyverb.cpp unchanged and is compiled once per slot with -DPERC_SLOT=n.
#pragma once
class AudioStream;

namespace percsynth
{
class PolyverbSlot
{
  public:
    virtual AudioStream* stream() = 0;
    virtual void update() = 0;
    virtual void reset() = 0;
    virtual void unblockUpdate() = 0;
    virtual void setAmount(float v) = 0;
    virtual void setTime(float v) = 0;
    virtual void setDamp(float v) = 0;
    virtual void SetDiffusion(float v) = 0;
    virtual void SetPredelayLength(float v) = 0;
    virtual bool isActive() = 0;
  protected:
    ~PolyverbSlot() = default;
};
PolyverbSlot* polyverbSlot(int slot); // created on first use, lives for the process
constexpr int kMaxSlots = 16;
} // namespace percsynth

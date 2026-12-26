// percsynth~ shim: replaces the Tracker sequencer header for AudioEffectShortDelay.
// The delay only reads the current tempo (tempo-synced delay times). The value comes from the host.
#pragma once
class PercTempoSource
{
  public:
    float getCurrentTempo() const;
};
extern PercTempoSource sequencer;

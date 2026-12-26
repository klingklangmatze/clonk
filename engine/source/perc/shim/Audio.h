// percsynth~ shim for core/libs/Audio/Audio.h: effect_shortDelay.cpp uses only the two interrupt
// macros of the umbrella header (same definitions as the original), not the whole Tracker audio library.
#ifndef Audio_h_
#define Audio_h_
#include "AudioStream.h"
#include "interruptsControl.h"
#include <math.h> // provided transitively by the original umbrella header
#define AudioNoInterrupts() DISABLE_AUDIO_INTERRUPTS()
#define AudioInterrupts()   ENABLE_AUDIO_INTERRUPTS()
#endif

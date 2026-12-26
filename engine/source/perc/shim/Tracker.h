// percsynth~ shim: there is no Tracker firmware object in percsynth~.
#pragma once
#include "Platform.h" // original core/include/Platform.h (interfaces only)
class Tracker
{
  public:
    static Tracker* getInstance() { return nullptr; }
    Platform* getPlatform() { return nullptr; }
};

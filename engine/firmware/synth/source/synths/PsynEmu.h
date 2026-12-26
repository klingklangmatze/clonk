// Desktop port: execution of the unmodified Cortex-M7 .psyn factory plugins in a CPU emulator.
//
// On the Tracker the loader copies a .psyn image into external SDRAM, relocates it and calls into
// the Thumb-2 code directly. On a desktop CPU that code cannot run natively. The desktop loader
// does exactly the same loading/relocation into the same memory pool, but relocates for the
// 32-bit guest address the pool has inside an ARMv7E-M (Cortex-M7, FPv5) emulator, and calls the
// plugin through host-side thunks. The plugin binaries are neither modified nor decompiled; they
// are executed instruction by instruction, as on the hardware.
//
// The implementation (source/psyn/PsynEmu.cpp) uses the Unicorn engine. Interface only here, so
// the synth library does not depend on Unicorn headers.
#pragma once
#include "PolySynth/psyn_plugin.h"
#include <cstddef>
#include <cstdint>

namespace psynemu
{
// True when the emulator is linked in and could be initialised.
bool available();

// Called once by the loader when its memory pool is known. `poolBase/poolSize` must cover every
// memory a plugin can see (arena with images, slot allocations, synth sample pool).
bool init(const PsynHostApi* hostApi, void* poolBase, size_t poolSize);

// Guest (32-bit) address of a host pointer inside the pool, 0 if outside.
uint32_t guestAddress(const void* hostPtr);

// Notify that code in the pool changed (new image loaded / unloaded): every emulator context
// drops its translated code before the next call.
void invalidateCode();

// Run psyn_plugin_entry and the .init_array constructors of a freshly relocated image.
// Returns a host-callable PsynPluginApi (thunks into the emulator) or nullptr.
const PsynPluginApi* startPlugin(int pluginIndex,
                                 uint32_t guestEntry,
                                 const uint32_t* guestInitArray,
                                 uint32_t initCount,
                                 uint16_t headerFlags,
                                 const char* codeName);

// Statistics for diagnostics.
struct Stats
{
    uint64_t guestCalls = 0;
    uint64_t hostCallbacks = 0;
    uint64_t faults = 0;
    int contexts = 0;
};
Stats stats();
const char* lastError();
} // namespace psynemu

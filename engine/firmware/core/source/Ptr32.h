// Desktop (64-bit host) only: a pointer stored in 32 bits, so that firmware structs that are written
// to the SD card byte for byte keep the Cortex-M7 layout (pointer = 4 bytes, struct align 4).
//
// strInstrument::strSampleBankSlot::address is the only pointer inside a disk-format struct
// (project.mt, patterns, configs are pointer-free; checked with clang -fdump-record-layouts for
// thumbv7em vs x86_64/arm64). On a 64-bit host the raw pointer made strInstrument 392 bytes
// (align 8) instead of 372, so .pti files written on the desktop did not match the hardware format
// and hardware .pti files failed instrumentFileValidation.
//
// Value: byte offset to a fixed anchor (the firmware's sample memory array) + 1, 0 = nullptr, so
// zero-initialised / memset structs still hold nullptr. Every sample address the firmware assigns
// points into externalRamSampleMemory (sample pool, sample-editor buffers), which lies in this
// image; any address within +-2 GiB of it round-trips exactly.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

extern int16_t externalRamSampleMemory[];

namespace ce
{
template <typename T> struct Ptr32
{
    int32_t v; // trivially copyable, no default member initialiser (aggregate/zero init stays valid)

    Ptr32() = default;
    constexpr Ptr32(std::nullptr_t) : v(0) {}
    Ptr32(T* p) { set(p); }
    Ptr32& operator=(T* p)
    {
        set(p);
        return *this;
    }
    Ptr32& operator=(std::nullptr_t)
    {
        v = 0;
        return *this;
    }
    operator T*() const { return get(); }
    // C-style casts in the firmware, e.g. (uint8_t*)instrument.sample.address
    template <typename U> explicit operator U*() const { return reinterpret_cast<U*>(get()); }
    T* operator->() const { return get(); }
    Ptr32& operator+=(std::ptrdiff_t n)
    {
        set(get() + n);
        return *this;
    }
    Ptr32& operator-=(std::ptrdiff_t n)
    {
        set(get() - n);
        return *this;
    }
    T* get() const
    {
        return v == 0 ? nullptr
                      : reinterpret_cast<T*>(reinterpret_cast<char*>(externalRamSampleMemory) + (std::ptrdiff_t)(v - 1));
    }

  private:
    void set(T* p)
    {
        if (!p)
        {
            v = 0;
            return;
        }
        const std::ptrdiff_t d = reinterpret_cast<const char*>(p) - reinterpret_cast<const char*>(externalRamSampleMemory);
        if (d < (std::ptrdiff_t)INT32_MIN + 1 || d > (std::ptrdiff_t)INT32_MAX - 1)
        {
            std::fprintf(stderr, "Ptr32: address %p outside +-2 GiB of the sample memory\n", (const void*)p);
            std::abort();
        }
        v = (int32_t)(d + 1);
    }
};
static_assert(sizeof(Ptr32<int16_t>) == 4 && alignof(Ptr32<int16_t>) == 4, "Ptr32 must have the 32-bit pointer layout");
} // namespace ce

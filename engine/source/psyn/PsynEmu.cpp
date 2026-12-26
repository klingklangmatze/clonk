// Cortex-M7 execution of unmodified .psyn plugins (see original_firmware/synth/source/synths/PsynEmu.h).
//
// Guest address space (identical in every emulator context):
//   0x10000000..  opaque handles for host objects (Patch*, meta builder) - never dereferenced by plugins
//   0x20000000    host-API table (PsynHostApi, 32-bit layout) + SVC thunks + return trap   (shared)
//   0x20100000    scratch for marshalled arguments (per context, 1 MiB)
//   0x20200000    stack (per context, 256 KiB, full-descending)
//   0x60000000    the psyn RAM pool (size from ce_desktop_psyn_pool: arena with images, slot
//                 allocations, synth sample pool) - mapped zero-copy from host memory, shared by all contexts
// 0x2xxxxxxx and 0x6xxxxxxx are executable regions of the ARMv7-M default memory map (no MPU).
//
// Calling convention: AAPCS-VFP (hard float) as used by the plugins (-mfloat-abi=hard).
// Host callbacks: each PsynHostApi entry points to a thunk "svc #n ; bx lr"; the SVC is caught by an
// interrupt hook that runs the host function with translated arguments and writes r0 back.
#include "PsynEmu.h"

#include <unicorn/unicorn.h>

#include <array>
#include <thread>
#include <chrono>
#include <cstdarg>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <utility>

namespace psynemu
{
namespace
{
constexpr uint32_t kApiBase = 0x20000000u;
constexpr uint32_t kApiSize = 0x1000u;
constexpr uint32_t kThunkBase = kApiBase + 0x800u;  // 2 halfwords per thunk
constexpr uint32_t kRetTrap = kApiBase + 0xF00u;    // until-address for guest calls
constexpr uint32_t kScratchBase = 0x20100000u;
constexpr uint32_t kScratchSize = 0x100000u;
constexpr uint32_t kStackBase = 0x20200000u;
constexpr uint32_t kStackSize = 0x40000u;
constexpr uint32_t kPoolGuest = 0x60000000u;
constexpr uint32_t kHandleBase = 0x10000000u;
constexpr uint32_t kMetaHandle = 0x1F000000u;
constexpr int kMaxContexts = 4;
constexpr uint64_t kCallTimeoutUs = 2000000; // watchdog per guest call (2 s)
constexpr int kMaxPlugins = 32;
constexpr int kHandleSlots = 4096;
constexpr size_t kTcgBuffer = 32u << 20;

enum HostFn
{
    kSlotAlloc,
    kSlotFree,
    kPatchGetParam,
    kPatchGetParamFinal,
    kPatchSetParam,
    kPatchGetSample,
    kMetaSetInfo,
    kMetaSetParamCount,
    kMetaSetParam,
    kMetaAddSampleSlot,
    kMetaAddFlatSection,
    kMetaAdd33Section,
    kMetaAdd33Subsection,
    kMetaSetDefaultMacro,
    kReadFile,
    kWriteFile,
    kLoadWav,
    kFreeWav,
    kHostFnCount
};

enum PluginFn
{
    kCreateMetadata,
    kFormatParam,
    kCreateVoice,
    kDestroyVoice,
    kVoiceSetPatch,
    kVoiceOnMidi,
    kVoiceOnParam,
    kVoiceRender,
    kVoiceRenderPost,
    kVoiceRenderGraph,
    kVoiceIsActive,
    kVoiceHandlesNote,
    kVoiceHandlesAny,
    kVoiceLastNote,
    kVoiceVelocity,
    kVoiceClearPrev,
    kVoiceReset,
    kVoiceTickIdle,
    kRandomizePatch,
    kPluginFnCount
};

const PsynHostApi* g_host = nullptr;
uint8_t* g_pool = nullptr;
size_t g_poolSize = 0;
alignas(4096) uint8_t g_apiPage[kApiSize];
std::atomic<uint32_t> g_codeGen{ 1 };
std::atomic<uint64_t> g_calls{ 0 }, g_callbacks{ 0 }, g_faults{ 0 };
char g_lastError[256] = "";
std::mutex g_setupMutex;
bool g_ready = false;

#if defined(__GNUC__)
__attribute__((format(printf, 1, 2)))
#endif
void setError(const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(g_lastError, sizeof g_lastError, fmt, ap);
    va_end(ap);
    std::fprintf(stderr, "[psynemu] %s\n", g_lastError);
}

// ---- opaque handles for host pointers ------------------------------------------------------
std::array<std::atomic<const void*>, kHandleSlots> g_handles{};
std::mutex g_handleMutex;

uint32_t handleFor(const void* p)
{
    if (p == nullptr)
        return 0;
    const uintptr_t h = (reinterpret_cast<uintptr_t>(p) >> 4) * 2654435761u;
    for (int i = 0; i < kHandleSlots; i++)
    {
        const int slot = (int)((h + i) % kHandleSlots);
        const void* cur = g_handles[slot].load(std::memory_order_acquire);
        if (cur == p)
            return kHandleBase + (uint32_t)slot * 16u;
        if (cur == nullptr)
        {
            std::lock_guard<std::mutex> l(g_handleMutex);
            cur = g_handles[slot].load(std::memory_order_acquire);
            if (cur == nullptr)
            {
                g_handles[slot].store(p, std::memory_order_release);
                return kHandleBase + (uint32_t)slot * 16u;
            }
            if (cur == p)
                return kHandleBase + (uint32_t)slot * 16u;
        }
    }
    setError("handle table full");
    return 0;
}

const void* fromHandle(uint32_t h)
{
    if (h < kHandleBase || h >= kHandleBase + kHandleSlots * 16u)
        return nullptr;
    return g_handles[(h - kHandleBase) / 16u].load(std::memory_order_acquire);
}

// ---- emulator contexts -------------------------------------------------------------------
struct Ctx
{
    uc_engine* uc = nullptr;
    uc_hook intrHook{}, faultHook{};
    alignas(16) uint8_t scratch[kScratchSize];
    alignas(16) uint8_t stack[kStackSize];
    uint32_t scratchTop = 0;
    uint32_t codeGen = 0;
    int depth = 0;
    static constexpr int kMaxDepth = 8;
    uc_context* saved[kMaxDepth]{}; // CPU state of interrupted outer calls (nested host->guest calls)
    void* metaBuilder = nullptr;
    std::atomic<bool> taken{ false };
    int index = 0;
    std::atomic<int64_t> callStartUs{ 0 }; // outermost guest call in progress (0: none), for the watchdog
};
Ctx* g_ctx[kMaxContexts]{};

int64_t nowUs()
{
    return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch())
      .count();
}

// Watchdog: a guest call that runs longer than kCallTimeoutUs is stopped with uc_emu_stop (thread-safe in
// Unicorn), so a plugin caught in a loop cannot freeze the host thread. The call then fails like a fault.
void watchdogLoop()
{
    for (;;)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        const int64_t t = nowUs();
        for (int i = 0; i < kMaxContexts; i++)
        {
            Ctx* c = g_ctx[i];
            if (!c)
                continue;
            const int64_t start = c->callStartUs.load(std::memory_order_acquire);
            if (start != 0 && t - start > (int64_t)kCallTimeoutUs)
            {
                uc_emu_stop(c->uc);
                c->callStartUs.store(0, std::memory_order_release);
            }
        }
    }
}

void* g2h(Ctx& c, uint32_t g, uint32_t len = 1)
{
    if (g == 0)
        return nullptr;
    if (g >= kPoolGuest && (uint64_t)g + len <= kPoolGuest + g_poolSize)
        return g_pool + (g - kPoolGuest);
    if (g >= kScratchBase && (uint64_t)g + len <= kScratchBase + kScratchSize)
        return c.scratch + (g - kScratchBase);
    if (g >= kStackBase && (uint64_t)g + len <= kStackBase + kStackSize)
        return c.stack + (g - kStackBase);
    if (g >= kApiBase && (uint64_t)g + len <= kApiBase + kApiSize)
        return g_apiPage + (g - kApiBase);
    return nullptr;
}

const char* g2str(Ctx& c, uint32_t g)
{
    return static_cast<const char*>(g2h(c, g));
}

uint32_t h2g(const void* p)
{
    if (p == nullptr)
        return 0;
    const uint8_t* b = static_cast<const uint8_t*>(p);
    if (b >= g_pool && b < g_pool + g_poolSize)
        return kPoolGuest + (uint32_t)(b - g_pool);
    return 0;
}

uint32_t reg(Ctx& c, int r)
{
    uint32_t v = 0;
    uc_reg_read(c.uc, r, &v);
    return v;
}
void setReg(Ctx& c, int r, uint32_t v) { uc_reg_write(c.uc, r, &v); }
float fregS0(Ctx& c)
{
    float f = 0;
    uc_reg_read(c.uc, UC_ARM_REG_S0, &f);
    return f;
}
uint32_t stackArg(Ctx& c, int i) // i-th stacked argument (0 = 5th argument)
{
    uint32_t v = 0;
    if (auto* p = g2h(c, reg(c, UC_ARM_REG_SP) + 4u * i, 4))
        std::memcpy(&v, p, 4);
    return v;
}
template <class T> T rd(const void* p, size_t off)
{
    T v;
    std::memcpy(&v, static_cast<const uint8_t*>(p) + off, sizeof(T));
    return v;
}
template <class T> void wr(void* p, size_t off, T v) { std::memcpy(static_cast<uint8_t*>(p) + off, &v, sizeof(T)); }

// ---- host callbacks (guest -> host) --------------------------------------------------------
void onSvc(uc_engine* uc, uint32_t intno, void* user)
{
    Ctx& c = *static_cast<Ctx*>(user);
    (void)uc;
    if (intno != 2) // EXCP_SWI
    {
        g_faults++;
        setError("unexpected CPU exception %u", intno);
        uc_emu_stop(c.uc);
        return;
    }
    g_callbacks++;
    const uint32_t pc = reg(c, UC_ARM_REG_PC);
    uint16_t insn = 0;
    if (auto* p = g2h(c, pc - 2, 2))
        std::memcpy(&insn, p, 2);
    const int fn = insn & 0xFF;
    const uint32_t r0 = reg(c, UC_ARM_REG_R0), r1 = reg(c, UC_ARM_REG_R1), r2 = reg(c, UC_ARM_REG_R2),
                   r3 = reg(c, UC_ARM_REG_R3);
    auto patchArg = [&](uint32_t h) { return const_cast<void*>(fromHandle(h)); };
    auto meta = [&](uint32_t h) { return h == kMetaHandle + (uint32_t)c.index ? c.metaBuilder : nullptr; };
    uint32_t ret = 0;
    switch (fn)
    {
        case kSlotAlloc: ret = h2g(g_host->slot_alloc(r0, r1)); break;
        case kSlotFree:
            if (void* p = g2h(c, r0))
                g_host->slot_free(p);
            break;
        case kPatchGetParam:
        case kPatchGetParamFinal:
        {
            float v = 0;
            void* out = g2h(c, r2, 4);
            auto f = fn == kPatchGetParam ? g_host->patch_get_param_value : g_host->patch_get_param_final_value;
            bool ok = out != nullptr && f(patchArg(r0), (int)r1, &v);
            if (ok)
                std::memcpy(out, &v, 4);
            ret = ok;
            break;
        }
        case kPatchSetParam: g_host->patch_set_param_value(patchArg(r0), (int)r1, (r2 & 0xFF) != 0, fregS0(c), (int)r3); break;
        case kPatchGetSample:
        {
            PsynSampleData sd{};
            void* out = g2h(c, r2, 16);
            bool ok = out != nullptr && g_host->patch_get_sample(patchArg(r0), (int)r1, &sd);
            if (ok)
            {
                const uint32_t gdata = h2g(sd.data);
                if (sd.data != nullptr && gdata == 0)
                {
                    setError("sample data outside the psyn pool");
                    ok = false;
                }
                else
                {
                    wr<uint32_t>(out, 0, gdata);
                    wr<uint32_t>(out, 4, sd.size);
                    wr<uint8_t>(out, 8, sd.channels);
                    wr<uint8_t>(out, 9, sd.ready);
                    wr<uint16_t>(out, 10, sd.wave_size);
                    wr<uint32_t>(out, 12, sd.sample_rate);
                }
            }
            ret = ok;
            break;
        }
        case kMetaSetInfo: g_host->meta_set_info(meta(r0), (int)r1, (r2 & 0xFF) != 0, (r3 & 0xFF) != 0, (int)stackArg(c, 0)); break;
        case kMetaSetParamCount: g_host->meta_set_param_count(meta(r0), (int)r1); break;
        case kMetaSetParam:
            if (const void* d = g2h(c, r2, 24))
            {
                PsynParamDesc pd{};
                pd.display_name = g2str(c, rd<uint32_t>(d, 0));
                pd.default_value = rd<float>(d, 4);
                pd.min_value = rd<float>(d, 8);
                pd.max_value = rd<float>(d, 12);
                pd.has_default = rd<uint8_t>(d, 16);
                pd.curve = rd<uint8_t>(d, 17);
                pd.macro_op = rd<uint8_t>(d, 18);
                pd.is_enum = rd<uint8_t>(d, 19);
                pd.midi_cc = rd<uint8_t>(d, 20);
                pd.invalidates_metadata = rd<uint8_t>(d, 21);
                g_host->meta_set_param(meta(r0), (int)r1, &pd);
            }
            break;
        case kMetaAddSampleSlot:
            if (const void* d = g2h(c, r1, 12))
            {
                PsynSampleSlotDesc sd{};
                sd.display_name = g2str(c, rd<uint32_t>(d, 0));
                sd.default_sample_path = g2str(c, rd<uint32_t>(d, 4));
                sd.type = rd<uint8_t>(d, 8);
                sd.section = rd<uint8_t>(d, 9);
                sd.subsection = rd<uint8_t>(d, 10);
                g_host->meta_add_sample_slot(meta(r0), &sd);
            }
            break;
        case kMetaAddFlatSection:
        {
            const int n = (int)stackArg(c, 0);
            g_host->meta_add_flat_section(meta(r0), g2str(c, r1), g2str(c, r2),
                                          static_cast<const PsynLayoutElement*>(g2h(c, r3, 4u * (n > 0 ? n : 1))), n);
            break;
        }
        case kMetaAdd33Section:
        {
            const int n = (int)stackArg(c, 0);
            ret = (uint32_t)g_host->meta_add_33_section(meta(r0), g2str(c, r1), g2str(c, r2),
                                                       static_cast<const PsynLayoutElement*>(g2h(c, r3, 4u * (n > 0 ? n : 1))), n);
            break;
        }
        case kMetaAdd33Subsection:
        {
            const int n = (int)stackArg(c, 0);
            g_host->meta_add_33_subsection(meta(r0), (int)r1, g2str(c, r2),
                                           static_cast<const PsynLayoutElement*>(g2h(c, r3, 4u * (n > 0 ? n : 1))), n);
            break;
        }
        case kMetaSetDefaultMacro:
            if (const void* d = g2h(c, r2, 72))
            {
                PsynMacroDesc md{};
                md.display_name = g2str(c, rd<uint32_t>(d, 0));
                md.bipolar = rd<uint8_t>(d, 4);
                md.modifier_count = rd<uint8_t>(d, 5);
                for (int i = 0; i < 8; i++)
                {
                    md.modifiers[i].param_id = rd<int16_t>(d, 8 + 8 * i);
                    md.modifiers[i].amount = rd<float>(d, 12 + 8 * i);
                }
                g_host->meta_set_default_macro(meta(r0), (int)r1, &md);
            }
            break;
        case kReadFile:
        {
            void* buf = g2h(c, r1, r2);
            ret = (uint32_t)(buf ? g_host->read_file(g2str(c, r0), buf, r2) : -1);
            break;
        }
        case kWriteFile:
        {
            const void* buf = g2h(c, r1, r2 ? r2 : 1);
            ret = (uint32_t)((buf || r2 == 0) ? g_host->write_file(g2str(c, r0), buf, r2) : -1);
            break;
        }
        case kLoadWav:
        {
            int16_t* pcm = nullptr;
            uint32_t count = 0, rate = 0;
            uint8_t ch = 0;
            bool ok = g_host->load_wav_file(g2str(c, r0), &pcm, &count, &ch, &rate);
            if (ok)
            {
                const uint32_t gp = h2g(pcm);
                if (void* o = g2h(c, r1, 4)) wr<uint32_t>(o, 0, gp);
                if (void* o = g2h(c, r2, 4)) wr<uint32_t>(o, 0, count);
                if (void* o = g2h(c, r3, 1)) wr<uint8_t>(o, 0, ch);
                if (void* o = g2h(c, stackArg(c, 0), 4)) wr<uint32_t>(o, 0, rate);
                ok = gp != 0;
            }
            ret = ok;
            break;
        }
        case kFreeWav:
            if (void* p = g2h(c, r0))
                g_host->free_wav_file(static_cast<int16_t*>(p));
            break;
        default:
            g_faults++;
            setError("unknown host call %d", fn);
            break;
    }
    setReg(c, UC_ARM_REG_R0, ret);
}

void onFault(uc_engine* uc, uc_mem_type type, uint64_t address, int size, int64_t value, void* user)
{
    (void)type;
    (void)size;
    (void)value;
    (void)user;
    g_faults++;
    uint32_t pc = 0;
    uc_reg_read(uc, UC_ARM_REG_PC, &pc);
    setError("memory fault at 0x%08x (pc 0x%08x)", (unsigned)address, pc);
}

bool mapCommon(Ctx& c)
{
    uc_err e;
    if ((e = uc_mem_map_ptr(c.uc, kApiBase, kApiSize, UC_PROT_READ | UC_PROT_EXEC, g_apiPage)) ||
        (e = uc_mem_map_ptr(c.uc, kScratchBase, kScratchSize, UC_PROT_READ | UC_PROT_WRITE, c.scratch)) ||
        (e = uc_mem_map_ptr(c.uc, kStackBase, kStackSize, UC_PROT_READ | UC_PROT_WRITE, c.stack)) ||
        (e = uc_mem_map_ptr(c.uc, kPoolGuest, (g_poolSize + 0xFFF) & ~size_t(0xFFF), UC_PROT_ALL, g_pool)))
    {
        setError("uc_mem_map_ptr: %s", uc_strerror(e));
        return false;
    }
    return true;
}

Ctx* createContext(int index)
{
    auto* c = new Ctx();
    c->index = index;
    uc_err e = uc_open(UC_ARCH_ARM, (uc_mode)(UC_MODE_THUMB | UC_MODE_MCLASS), &c->uc);
    if (e)
    {
        setError("uc_open: %s", uc_strerror(e));
        delete c;
        return nullptr;
    }
    uc_ctl_set_cpu_model(c->uc, UC_CPU_ARM_CORTEX_M7);
    uc_ctl_set_tcg_buffer_size(c->uc, kTcgBuffer);
    if (!mapCommon(*c))
    {
        uc_close(c->uc);
        delete c;
        return nullptr;
    }
    for (auto& sv : c->saved)
        uc_context_alloc(c->uc, &sv);
    uc_hook_add(c->uc, &c->intrHook, UC_HOOK_INTR, (void*)onSvc, c, 1, 0);
    uc_hook_add(c->uc, &c->faultHook, UC_HOOK_MEM_INVALID, (void*)onFault, c, 1, 0);
    uint32_t fpscr = 0; // FPDSCR reset value: round to nearest, IEEE (no flush-to-zero)
    uc_reg_write(c->uc, UC_ARM_REG_FPSCR, &fpscr);
    c->codeGen = g_codeGen.load();
    return c;
}

thread_local struct ThreadCtx
{
    Ctx* c = nullptr;
    ~ThreadCtx()
    {
        if (c)
            c->taken.store(false);
    }
} t_ctx;

Ctx* currentContext()
{
    if (t_ctx.c)
        return t_ctx.c;
    for (int i = 0; i < kMaxContexts; i++)
    {
        if (g_ctx[i] && !g_ctx[i]->taken.exchange(true))
        {
            t_ctx.c = g_ctx[i];
            return t_ctx.c;
        }
    }
    setError("no free emulator context (more than %d threads)", kMaxContexts);
    return nullptr;
}

// ---- guest calls (host -> guest) -----------------------------------------------------------
struct Call
{
    Ctx& c;
    uint32_t ir[8]{};
    float fr[4]{};
    int ni = 0, nf = 0;
    uint32_t saveTop;
    explicit Call(Ctx& cx) : c(cx), saveTop(cx.scratchTop) {}
    ~Call() { c.scratchTop = saveTop; }
    Call& i(uint32_t v) { ir[ni++] = v; return *this; }
    Call& f(float v) { fr[nf++] = v; return *this; }
    uint32_t alloc(uint32_t bytes) // scratch memory for this call
    {
        uint32_t a = (c.scratchTop + 15u) & ~15u;
        if (a + bytes > kScratchSize)
            return 0;
        c.scratchTop = a + bytes;
        return kScratchBase + a;
    }
    uint32_t put(const void* src, uint32_t bytes)
    {
        uint32_t g = alloc(bytes);
        if (g && src)
            std::memcpy(g2h(c, g, bytes), src, bytes);
        return g;
    }
    uint32_t run(uint32_t fn)
    {
        if (fn == 0)
            return 0;
        // A host callback may call back into the plugin (e.g. patch_set_param_value -> the voice's
        // on_param_change), exactly like a nested function call on the hardware. The interrupted
        // CPU state is saved, the nested call runs on the stack below the current SP.
        const int depth = c.depth;
        if (depth >= Ctx::kMaxDepth)
        {
            setError("guest call nesting too deep");
            return 0;
        }
        uint32_t sp = kStackBase + kStackSize - 64;
        if (depth > 0)
        {
            uc_context_save(c.uc, c.saved[depth]);
            sp = (reg(c, UC_ARM_REG_SP) - 256u) & ~7u;
            if (sp < kStackBase + 4096u)
            {
                setError("guest stack exhausted");
                return 0;
            }
        }
        else
        {
            const uint32_t gen = g_codeGen.load(std::memory_order_acquire);
            if (gen != c.codeGen)
            {
                uc_ctl_flush_tb(c.uc);
                c.codeGen = gen;
            }
        }
        static const int kR[4] = { UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3 };
        static const int kS[4] = { UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2, UC_ARM_REG_S3 };
        const int stacked = ni > 4 ? ni - 4 : 0;
        sp -= 4u * stacked;
        sp &= ~7u; // AAPCS: 8-byte aligned at public interfaces
        for (int k = 0; k < stacked; k++)
            wr<uint32_t>(g2h(c, sp + 4u * k, 4), 0, ir[4 + k]);
        for (int k = 0; k < 4 && k < ni; k++)
            setReg(c, kR[k], ir[k]);
        for (int k = 0; k < nf; k++)
            uc_reg_write(c.uc, kS[k], &fr[k]);
        setReg(c, UC_ARM_REG_SP, sp);
        setReg(c, UC_ARM_REG_LR, kRetTrap | 1u);
        c.depth++;
        g_calls++;
        if (depth == 0)
            c.callStartUs.store(nowUs(), std::memory_order_release);
        uc_err e = uc_emu_start(c.uc, fn | 1u, kRetTrap, 0, 0);
        if (depth == 0)
            c.callStartUs.store(0, std::memory_order_release);
        c.depth--;
        uint32_t result = 0;
        if (e == UC_ERR_OK && (reg(c, UC_ARM_REG_PC) & ~1u) != (kRetTrap & ~1u))
        {
            // the watchdog stopped a guest call that did not return (a plugin stuck in a loop must
            // not freeze the host); the call fails like a fault
            g_faults++;
            setError("guest call 0x%08x did not return within %u ms (pc 0x%08x lr 0x%08x)", fn,
                     (unsigned)(kCallTimeoutUs / 1000), reg(c, UC_ARM_REG_PC), reg(c, UC_ARM_REG_LR));
            if (std::getenv("PSYNEMU_TRACE"))
                std::fprintf(stderr, "psynemu: %s\n", lastError());
        }
        else if (e != UC_ERR_OK)
        {
            g_faults++;
            setError("guest call 0x%08x failed at pc 0x%08x: %s", fn, reg(c, UC_ARM_REG_PC), uc_strerror(e));
        }
        else
        {
            result = reg(c, UC_ARM_REG_R0);
        }
        if (depth > 0)
            uc_context_restore(c.uc, c.saved[depth]);
        return result;
    }
};

// ---- per-plugin host-side PsynPluginApi thunks ----------------------------------------------
uint32_t g_guestApi[kMaxPlugins][kPluginFnCount]{};
PsynPluginApi g_hostApiTables[kMaxPlugins]{};
constexpr int kBuf = 128; // polysynth::kAudioBufferSize

uint32_t vg(void* v) { return (uint32_t)reinterpret_cast<uintptr_t>(v); }

template <int P> struct Thunks
{
    static uint32_t fn(int k) { return g_guestApi[P][k]; }
    static void createMetadata(const void* patch, void* metaBuilder)
    {
        Ctx* c = currentContext();
        if (!c) return;
        void* prev = c->metaBuilder;
        c->metaBuilder = metaBuilder;
        Call(*c).i(handleFor(patch)).i(metaBuilder ? kMetaHandle + (uint32_t)c->index : 0).run(fn(kCreateMetadata));
        c->metaBuilder = prev;
    }
    static int formatParam(const void* patch, int id, float value, char* out, int len)
    {
        Ctx* c = currentContext();
        if (!c || len <= 0) return 0;
        Call call(*c);
        uint32_t g = call.alloc((uint32_t)len);
        int r = (int)call.i(handleFor(patch)).i((uint32_t)id).i(g).i((uint32_t)len).f(value).run(fn(kFormatParam));
        std::memcpy(out, g2h(*c, g, (uint32_t)len), (size_t)len);
        out[len - 1] = 0;
        return r;
    }
    static void* createVoice(int idx)
    {
        Ctx* c = currentContext();
        if (!c) return nullptr;
        return reinterpret_cast<void*>((uintptr_t)Call(*c).i((uint32_t)idx).run(fn(kCreateVoice)));
    }
    static void destroyVoice(void* v)
    {
        if (Ctx* c = currentContext()) Call(*c).i(vg(v)).run(fn(kDestroyVoice));
    }
    static void setPatch(void* v, void* patch)
    {
        if (Ctx* c = currentContext()) Call(*c).i(vg(v)).i(handleFor(patch)).run(fn(kVoiceSetPatch));
    }
    static void onMidi(void* v, const PsynVoiceContext* ctx, const PsynMidiEvent* ev)
    {
        Ctx* c = currentContext();
        if (!c) return;
        Call call(*c);
        uint32_t gc = call.put(ctx, sizeof *ctx), ge = call.put(ev, sizeof *ev);
        call.i(vg(v)).i(gc).i(ge).run(fn(kVoiceOnMidi));
    }
    static void onParam(void* v, int id, bool has, float value)
    {
        if (Ctx* c = currentContext()) Call(*c).i(vg(v)).i((uint32_t)id).i(has ? 1u : 0u).f(value).run(fn(kVoiceOnParam));
    }
    static void render(void* v, const PsynVoiceContext* ctx, float* l, float* r, float* const* aux, int auxCount)
    {
        Ctx* c = currentContext();
        if (!c) return;
        Call call(*c);
        const uint32_t bytes = kBuf * sizeof(float);
        uint32_t gc = call.put(ctx, sizeof *ctx), gl = call.put(l, bytes), gr = call.put(r, bytes);
        uint32_t ga[2]{}, gaux = 0;
        const int n = auxCount < 0 ? 0 : (auxCount > 2 ? 2 : auxCount);
        for (int k = 0; k < n; k++)
            ga[k] = aux && aux[k] ? call.put(aux[k], bytes) : 0;
        if (aux)
            gaux = call.put(ga, sizeof ga);
        call.i(vg(v)).i(gc).i(gl).i(gr).i(gaux).i((uint32_t)n).run(fn(kVoiceRender));
        std::memcpy(l, g2h(*c, gl, bytes), bytes);
        std::memcpy(r, g2h(*c, gr, bytes), bytes);
        for (int k = 0; k < n; k++)
            if (ga[k]) std::memcpy(aux[k], g2h(*c, ga[k], bytes), bytes);
    }
    static void renderPost(void* v, const PsynVoiceContext* ctx, float* l, float* r)
    {
        Ctx* c = currentContext();
        if (!c) return;
        Call call(*c);
        const uint32_t bytes = kBuf * sizeof(float);
        uint32_t gc = call.put(ctx, sizeof *ctx), gl = call.put(l, bytes), gr = call.put(r, bytes);
        call.i(vg(v)).i(gc).i(gl).i(gr).run(fn(kVoiceRenderPost));
        std::memcpy(l, g2h(*c, gl, bytes), bytes);
        std::memcpy(r, g2h(*c, gr, bytes), bytes);
    }
    static void renderGraph(void* v, float* pts, int count)
    {
        Ctx* c = currentContext();
        if (!c || count <= 0) return;
        Call call(*c);
        uint32_t g = call.put(pts, (uint32_t)count * 4u);
        call.i(vg(v)).i(g).i((uint32_t)count).run(fn(kVoiceRenderGraph));
        std::memcpy(pts, g2h(*c, g, (uint32_t)count * 4u), (size_t)count * 4u);
    }
    static bool isActive(void* v)
    {
        Ctx* c = currentContext();
        return c && (Call(*c).i(vg(v)).run(fn(kVoiceIsActive)) & 0xFF) != 0;
    }
    static bool handlesNote(void* v, uint8_t note)
    {
        Ctx* c = currentContext();
        return c && (Call(*c).i(vg(v)).i(note).run(fn(kVoiceHandlesNote)) & 0xFF) != 0;
    }
    static bool handlesAny(void* v)
    {
        Ctx* c = currentContext();
        return c && (Call(*c).i(vg(v)).run(fn(kVoiceHandlesAny)) & 0xFF) != 0;
    }
    static int lastNote(void* v)
    {
        Ctx* c = currentContext();
        return c ? (int)Call(*c).i(vg(v)).run(fn(kVoiceLastNote)) : -1;
    }
    static bool velocity(void* v, float* out)
    {
        Ctx* c = currentContext();
        if (!c) return false;
        Call call(*c);
        uint32_t g = call.alloc(4);
        bool ok = (call.i(vg(v)).i(g).run(fn(kVoiceVelocity)) & 0xFF) != 0;
        if (ok && out) std::memcpy(out, g2h(*c, g, 4), 4);
        return ok;
    }
    static void clearPrev(void* v)
    {
        if (Ctx* c = currentContext()) Call(*c).i(vg(v)).run(fn(kVoiceClearPrev));
    }
    static void reset(void* v)
    {
        if (Ctx* c = currentContext()) Call(*c).i(vg(v)).run(fn(kVoiceReset));
    }
    static void tickIdle(void* v, const PsynVoiceContext* ctx)
    {
        Ctx* c = currentContext();
        if (!c) return;
        Call call(*c);
        uint32_t gc = call.put(ctx, sizeof *ctx);
        call.i(vg(v)).i(gc).run(fn(kVoiceTickIdle));
    }
    static void randomize(void* patch, uint32_t seed)
    {
        if (Ctx* c = currentContext()) Call(*c).i(handleFor(patch)).i(seed).run(fn(kRandomizePatch));
    }
    static void build()
    {
        PsynPluginApi& a = g_hostApiTables[P];
        auto sel = [](int k, auto f) { return g_guestApi[P][k] ? f : nullptr; };
        a.create_metadata = sel(kCreateMetadata, &createMetadata);
        a.format_param = sel(kFormatParam, &formatParam);
        a.create_voice = sel(kCreateVoice, &createVoice);
        a.destroy_voice = sel(kDestroyVoice, &destroyVoice);
        a.voice_set_patch = sel(kVoiceSetPatch, &setPatch);
        a.voice_on_midi_event = sel(kVoiceOnMidi, &onMidi);
        a.voice_on_param_change = sel(kVoiceOnParam, &onParam);
        a.voice_render_audio = sel(kVoiceRender, &render);
        a.voice_render_post_process = sel(kVoiceRenderPost, &renderPost);
        a.voice_render_graph = sel(kVoiceRenderGraph, &renderGraph);
        a.voice_is_active = sel(kVoiceIsActive, &isActive);
        a.voice_handles_note = sel(kVoiceHandlesNote, &handlesNote);
        a.voice_handles_any_note = sel(kVoiceHandlesAny, &handlesAny);
        a.voice_get_last_note = sel(kVoiceLastNote, &lastNote);
        a.voice_get_current_velocity = sel(kVoiceVelocity, &velocity);
        a.voice_clear_previous_notes = sel(kVoiceClearPrev, &clearPrev);
        a.voice_reset = sel(kVoiceReset, &reset);
        a.voice_tick_idle = sel(kVoiceTickIdle, &tickIdle);
        a.randomize_patch = sel(kRandomizePatch, &randomize);
    }
};

template <size_t... I> void buildAll(int p, std::index_sequence<I...>)
{
    ((p == (int)I ? Thunks<(int)I>::build() : void()), ...);
}

void writeApiPage()
{
    std::memset(g_apiPage, 0, sizeof g_apiPage);
    // PsynHostApi, 32-bit layout: api_version, sample_rate, block_size, 18 function pointers
    wr<uint32_t>(g_apiPage, 0, g_host->api_version);
    wr<float>(g_apiPage, 4, g_host->sample_rate);
    wr<uint32_t>(g_apiPage, 8, g_host->block_size);
    for (int k = 0; k < kHostFnCount; k++)
    {
        const uint32_t thunk = kThunkBase + 4u * (uint32_t)k;
        wr<uint32_t>(g_apiPage, 12 + 4u * (uint32_t)k, thunk | 1u);
        wr<uint16_t>(g_apiPage, thunk - kApiBase, (uint16_t)(0xDF00u | (uint16_t)k)); // svc #k
        wr<uint16_t>(g_apiPage, thunk - kApiBase + 2, 0x4770u);                     // bx lr
    }
    wr<uint16_t>(g_apiPage, kRetTrap - kApiBase, 0xBF00u); // nop (emulation stops here)
}
} // namespace

bool available() { return true; }

bool init(const PsynHostApi* hostApi, void* poolBase, size_t poolSize)
{
    std::lock_guard<std::mutex> l(g_setupMutex);
    if (g_ready)
        return g_pool == poolBase;
    if (!hostApi || !poolBase || poolSize == 0)
        return false;
    g_host = hostApi;
    g_pool = static_cast<uint8_t*>(poolBase);
    g_poolSize = poolSize;
    writeApiPage();
    for (int i = 0; i < kMaxContexts; i++)
        if (!(g_ctx[i] = createContext(i)))
            return false;
    g_ready = true;
    std::thread(watchdogLoop).detach();
    return true;
}

uint32_t guestAddress(const void* hostPtr) { return h2g(hostPtr); }

void invalidateCode() { g_codeGen.fetch_add(1, std::memory_order_acq_rel); }

const PsynPluginApi* startPlugin(int pluginIndex, uint32_t guestEntry, const uint32_t* guestInitArray, uint32_t initCount,
                                 uint16_t headerFlags, const char* codeName)
{
    if (!g_ready || pluginIndex < 0 || pluginIndex >= kMaxPlugins)
        return nullptr;
    Ctx* c = currentContext();
    if (!c)
        return nullptr;
    invalidateCode();
    // psyn_plugin_entry(&hostApi): r0 = guest address of the PsynHostApi table
    const uint32_t gApi = Call(*c).i(kApiBase).run(guestEntry);
    const void* api = g2h(*c, gApi, 4u * kPluginFnCount);
    if (gApi == 0 || api == nullptr)
    {
        setError("psyn_plugin_entry of %s returned no API (0x%08x)", codeName, gApi);
        return nullptr;
    }
    const int n = kVoiceTickIdle + ((headerFlags & PSYN_FLAG_HAS_VOICE_TICK_IDLE) ? 1 : 0);
    for (int k = 0; k < kPluginFnCount; k++)
        g_guestApi[pluginIndex][k] = 0;
    for (int k = 0; k < n; k++)
        g_guestApi[pluginIndex][k] = rd<uint32_t>(api, 4u * (uint32_t)k);
    if (headerFlags & PSYN_FLAG_HAS_RANDOMIZE_PATCH)
    {
        // randomize_patch follows voice_tick_idle; with the flag set both slots exist (ABI v1)
        g_guestApi[pluginIndex][kVoiceTickIdle] = rd<uint32_t>(api, 4u * kVoiceTickIdle);
        g_guestApi[pluginIndex][kRandomizePatch] = rd<uint32_t>(api, 4u * kRandomizePatch);
        if (!(headerFlags & PSYN_FLAG_HAS_VOICE_TICK_IDLE))
            g_guestApi[pluginIndex][kVoiceTickIdle] = 0;
    }
    // .init_array static constructors (after entry, as on hardware)
    for (uint32_t i = 0; guestInitArray && i < initCount; i++)
        if (guestInitArray[i])
            Call(*c).run(guestInitArray[i]);
    buildAll(pluginIndex, std::make_index_sequence<kMaxPlugins>{});
    return &g_hostApiTables[pluginIndex];
}

Stats stats()
{
    Stats s;
    s.guestCalls = g_calls.load();
    s.hostCallbacks = g_callbacks.load();
    s.faults = g_faults.load();
    for (auto* c : g_ctx)
        s.contexts += c ? 1 : 0;
    return s;
}

const char* lastError() { return g_lastError; }
} // namespace psynemu

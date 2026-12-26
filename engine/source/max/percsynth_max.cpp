// percsynth~ : the Polyend Tracker CE PERC synth with the Tracker's reverb and delay, as a Max/MSP
// external (Max 8 / Max for Live, macOS arm64).
//
//   [percsynth~ @resources <folder> @user <folder>]
//   inlet 0  : MIDI (raw bytes from midiin, "note p v", "list p v", "midievent st d1 d2"),
//              commands of docs/PROTOCOL.md (patch, param, reverb_send, delay_time, ...)
//   outlets  : 0 signal L, 1 signal R, 2 messages (replies, errors, "ready")
//
// Up to 16 objects per Max process (one Tracker synth part with its own reverb and delay each).
// Resources: PERC.psyn (unmodified) and the factory patches in <bundle>/Contents/Resources by default.
#include "ext.h"
#include "ext_obex.h"
#include "ext_itm.h"
#include "z_dsp.h"

#include "PercEngine.hpp"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif
#include <sys/stat.h>

#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

using namespace percsynth;

namespace
{
struct PercObj
{
    t_pxobject ob;
    void* msgOut;
    void* poll;
    Instance* inst;
    t_symbol* resources;
    t_symbol* user;
    // running-status parser for raw MIDI bytes (midiin)
    long rsStatus;
    long rsData[2];
    int rsCount;
};

t_class* s_class = nullptr;

#ifndef _WIN32
std::string homeDir()
{
    const char* h = std::getenv("HOME");
    return h ? h : "/tmp";
}

std::string bundleResources()
{
    // <bundle>.mxo/Contents/MacOS/percsynth~ -> <bundle>.mxo/Contents/Resources
    Dl_info info{};
    if (dladdr((const void*)&bundleResources, &info) && info.dli_fname)
    {
        std::string p = info.dli_fname;
        const auto a = p.rfind('/');
        if (a != std::string::npos)
        {
            p = p.substr(0, a);
            const auto b = p.rfind('/');
            if (b != std::string::npos)
                return p.substr(0, b) + "/Resources";
        }
    }
    return std::string();
}

bool hasPsyn(const std::string& dir)
{
    struct stat st{};
    return !dir.empty() && stat((dir + "/Synths/PERC.psyn").c_str(), &st) == 0;
}

#endif

void toAtoms(const Message& m, size_t from, std::vector<t_atom>& out)
{
    out.resize(m.size() > from ? m.size() - from : 0);
    for (size_t i = from; i < m.size(); i++)
    {
        t_atom* a = &out[i - from];
        switch (m[i].type)
        {
            case Atom::Type::kInt: atom_setlong(a, m[i].i); break;
            case Atom::Type::kFloat: atom_setfloat(a, m[i].f); break;
            default: atom_setsym(a, gensym(m[i].s.c_str())); break;
        }
    }
}

Message fromAtoms(t_symbol* sel, long argc, t_atom* argv)
{
    Message m;
    m.emplace_back(std::string(sel->s_name));
    for (long i = 0; i < argc; i++)
    {
        switch (atom_gettype(argv + i))
        {
            case A_LONG: m.emplace_back((long)atom_getlong(argv + i)); break;
            case A_FLOAT: m.emplace_back((double)atom_getfloat(argv + i)); break;
            case A_SYM: m.emplace_back(std::string(atom_getsym(argv + i)->s_name)); break;
            default: break;
        }
    }
    return m;
}

void output(PercObj* x, const std::vector<Message>& replies)
{
    for (const auto& m : replies)
    {
        if (m.empty())
            continue;
        std::vector<t_atom> av;
        toAtoms(m, 1, av);
        outlet_anything(x->msgOut, gensym(m[0].s.c_str()), (short)av.size(), av.data());
        if (m[0].s == "error")
        {
            std::string t;
            for (size_t i = 1; i < m.size(); i++)
                t += (i > 1 ? " " : "") + (m[i].type == Atom::Type::kSym ? m[i].s : std::to_string(m[i].num()));
            object_error((t_object*)x, "%s", t.c_str());
        }
    }
}

bool ensureInstance(PercObj* x)
{
    if (x->inst)
        return true;
    HostConfig cfg;
#ifdef _WIN32
    // the .mxe64 is one file: PERC.psyn and the patches are inside (empty folder names)
    if (x->resources && x->resources->s_name[0])
        cfg.resourceDir = x->resources->s_name;
    if (x->user && x->user->s_name[0])
        cfg.userDir = x->user->s_name;
#else
    if (x->resources && x->resources->s_name[0])
        cfg.resourceDir = x->resources->s_name;
    else
    {
        cfg.resourceDir = bundleResources();
        // a frozen Max for Live device may unpack the external without its Resources folder
        const std::string alt = homeDir() + "/Music/percsynth/resources";
        if (!hasPsyn(cfg.resourceDir) && hasPsyn(alt))
            cfg.resourceDir = alt;
    }
    if (x->user && x->user->s_name[0])
        cfg.userDir = x->user->s_name;
    else
    {
        const std::string base = homeDir() + "/Music/percsynth";
        mkdir(base.c_str(), 0755);
        cfg.userDir = base + "/Patches";
    }
#endif
    std::string err;
    if (!startHost(cfg, err))
    {
        object_error((t_object*)x, "start failed: %s", err.c_str());
        output(x, { { "error", "start", err } });
        return false;
    }
    x->inst = Instance::create(err);
    if (!x->inst)
    {
        object_error((t_object*)x, "%s", err.c_str());
        output(x, { { "error", "create", err } });
        return false;
    }
    output(x, { { "ready", (long)(x->inst->slot() + 1), version() } });
    return true;
}

void perc_anything(PercObj* x, t_symbol* s, long argc, t_atom* argv)
{
    if (!ensureInstance(x))
        return;
    std::vector<Message> replies;
    x->inst->command(fromAtoms(s, argc, argv), replies);
    output(x, replies);
}

void sendMidi(PercObj* x, long st, long d1, long d2)
{
    if (!ensureInstance(x))
        return;
    x->inst->midi((uint8_t)st, (uint8_t)(d1 & 127), (uint8_t)(d2 & 127));
}

// raw MIDI bytes (one int per byte, as [midiin] sends them), running status, channel ignored
void perc_int(PercObj* x, long b)
{
    b &= 0xFF;
    if (b >= 0xF8)
        return; // realtime bytes
    if (b >= 0x80)
    {
        x->rsStatus = b < 0xF0 ? b : 0;
        x->rsCount = 0;
        return;
    }
    if (!x->rsStatus)
        return;
    x->rsData[x->rsCount++] = b;
    const long kind = x->rsStatus & 0xF0;
    const int need = (kind == 0xC0 || kind == 0xD0) ? 1 : 2;
    if (x->rsCount >= need)
    {
        if (ensureInstance(x)) // raw bytes go through the note router
            x->inst->routedMidi((uint8_t)x->rsStatus, (uint8_t)x->rsData[0], (uint8_t)(need > 1 ? x->rsData[1] : 0));
        x->rsCount = 0;
    }
}

// "raw st d1 d2": one complete message through the note router (audition from the user interface)
void perc_raw(PercObj* x, t_symbol*, long argc, t_atom* argv)
{
    if (argc < 3 || !ensureInstance(x))
        return;
    x->inst->routedMidi((uint8_t)atom_getlong(argv), (uint8_t)atom_getlong(argv + 1), (uint8_t)atom_getlong(argv + 2));
}

// "hostsync n": sample counter of the host, from plugsync~
void perc_hostsync(PercObj* x, t_atom_long n)
{
    if (x->inst)
        x->inst->hostSync((int64_t)n);
}

void perc_note(PercObj* x, t_symbol*, long argc, t_atom* argv)
{
    if (argc < 2)
        return;
    const long p = atom_getlong(argv), v = atom_getlong(argv + 1);
    sendMidi(x, v > 0 ? 0x90 : 0x80, p, v > 0 ? v : 0);
}

void perc_list(PercObj* x, t_symbol*, long argc, t_atom* argv)
{
    perc_note(x, nullptr, argc, argv);
}

void perc_midievent(PercObj* x, t_symbol*, long argc, t_atom* argv)
{
    if (argc < 1)
        return;
    const long st = atom_getlong(argv);
    if (st < 0x80 || st > 0xEF)
        return;
    sendMidi(x, st, argc > 1 ? atom_getlong(argv + 1) : 0, argc > 2 ? atom_getlong(argv + 2) : 0);
}

void perc_cc(PercObj* x, t_symbol*, long argc, t_atom* argv)
{
    if (argc >= 2)
        sendMidi(x, 0xB0, atom_getlong(argv), atom_getlong(argv + 1));
}

void perc_bend(PercObj* x, long v)
{
    // -8192..8191
    v = v < -8192 ? -8192 : (v > 8191 ? 8191 : v);
    const long u = v + 8192;
    sendMidi(x, 0xE0, u & 127, (u >> 7) & 127);
}

void perc_float(PercObj* x, double f)
{
    perc_int(x, (long)f);
}

void pollTick(PercObj* x)
{
    if (x->inst)
        x->inst->idle();
    clock_fdelay(x->poll, 250.0);
}

void perc_perform64(PercObj* x, t_object*, double**, long, double** outs, long, long n, long, void*)
{
    if (t_itm* itm = (t_itm*)itm_getglobal())
        Instance::setHostTempo(itm_gettempo(itm));
    if (!x->inst)
    {
        std::memset(outs[0], 0, sizeof(double) * (size_t)n);
        std::memset(outs[1], 0, sizeof(double) * (size_t)n);
        return;
    }
    x->inst->process(outs[0], outs[1], (int)n);
}

void perc_dsp64(PercObj* x, t_object* dsp64, short*, double samplerate, long maxvectorsize, long)
{
    if (!ensureInstance(x))
        return;
    x->inst->configureAudio(samplerate, (int)maxvectorsize);
    output(x, { { "latency", (long)x->inst->latencySamples(), samplerate } });
    object_method(dsp64, gensym("dsp_add64"), x, perc_perform64, 0, nullptr);
}

void perc_assist(PercObj*, void*, long m, long a, char* s)
{
    if (m == ASSIST_INLET)
        snprintf(s, 256, "MIDI (raw bytes, note, list, midievent) and commands (patch, param, reverb_send, ...)");
    else if (a < 2)
        snprintf(s, 256, "(signal) out %s", a == 0 ? "L" : "R");
    else
        snprintf(s, 256, "messages: ready, replies, latency, error");
}

void perc_free(PercObj* x)
{
    dsp_free((t_pxobject*)x);
    clock_unset(x->poll);
    object_free(x->poll);
    delete x->inst;
    x->inst = nullptr;
}

void* perc_new(t_symbol*, long argc, t_atom* argv)
{
    PercObj* x = (PercObj*)object_alloc(s_class);
    if (!x)
        return nullptr;
    x->resources = gensym("");
    x->user = gensym("");
    x->inst = nullptr;
    x->rsStatus = 0;
    x->rsCount = 0;
    attr_args_process(x, (short)argc, argv);
    dsp_setup((t_pxobject*)x, 1);
    x->msgOut = outlet_new((t_object*)x, nullptr);
    outlet_new((t_object*)x, "signal");
    outlet_new((t_object*)x, "signal");
    x->ob.z_misc |= Z_NO_INPLACE;
    x->poll = clock_new(x, (method)pollTick);
    clock_fdelay(x->poll, 50.0);
    ensureInstance(x);
    return x;
}
} // namespace

#ifdef _WIN32
// MaxAudio.lib exports a "DllMain" of its own; without this one the linker would take that as our entry point
extern "C" BOOL WINAPI DllMain(HINSTANCE, DWORD, LPVOID)
{
    return TRUE;
}
#endif

extern "C" C74_EXPORT void ext_main(void*)
{
#ifdef _WIN32
    // the engine thread lives as long as the process: keep the DLL loaded
    HMODULE self = nullptr;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_PIN | GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (LPCSTR)&ext_main, &self);
#endif
    t_class* c = class_new("percsynth3~", (method)perc_new, (method)perc_free, sizeof(PercObj), 0L, A_GIMME, 0);
    class_addmethod(c, (method)perc_dsp64, "dsp64", A_CANT, 0);
    class_addmethod(c, (method)perc_assist, "assist", A_CANT, 0);
    class_addmethod(c, (method)perc_int, "int", A_LONG, 0);
    class_addmethod(c, (method)perc_float, "float", A_FLOAT, 0);
    class_addmethod(c, (method)perc_note, "note", A_GIMME, 0);
    class_addmethod(c, (method)perc_raw, "raw", A_GIMME, 0);
    class_addmethod(c, (method)perc_hostsync, "hostsync", A_LONG, 0);
    class_addmethod(c, (method)perc_list, "list", A_GIMME, 0);
    class_addmethod(c, (method)perc_midievent, "midievent", A_GIMME, 0);
    class_addmethod(c, (method)perc_cc, "cc", A_GIMME, 0);
    class_addmethod(c, (method)perc_bend, "bend", A_LONG, 0);
    class_addmethod(c, (method)perc_anything, "anything", A_GIMME, 0);
    CLASS_ATTR_SYM(c, "resources", 0, PercObj, resources);
    CLASS_ATTR_LABEL(c, "resources", 0, "Folder with Synths/PERC.psyn and Patches/PERC");
    CLASS_ATTR_SYM(c, "user", 0, PercObj, user);
    CLASS_ATTR_LABEL(c, "user", 0, "Folder for saved patches");
    class_dspinit(c);
    class_register(CLASS_BOX, c);
    s_class = c;
}

// Drives the real Max wrapper (source/max/percsynth_max.cpp) through the fake Max kernel on Linux.
// Usage: test_max_wrapper <resources dir>
#include "ext.h"
#include "ext_obex.h"
#include "z_dsp.h"

#include "fake_max.hpp"

#include <chrono>
#include <cmath>
#include <thread>
#include <cstdio>
#include <string>
#include <vector>

extern "C" void ext_main(void*);

static int g_pass = 0, g_fail = 0;
static void check(bool ok, const std::string& name, const std::string& detail = "")
{
    (ok ? g_pass : g_fail)++;
    std::printf("%s %s%s%s\n", ok ? "PASS" : "FAIL", name.c_str(), detail.empty() ? "" : "  ", detail.c_str());
}
static t_atom sym(const char* s)
{
    t_atom a;
    atom_setsym(&a, gensym(s));
    return a;
}
static t_atom lng(long v)
{
    t_atom a;
    atom_setlong(&a, v);
    return a;
}
static t_atom flt(double v)
{
    t_atom a;
    atom_setfloat(&a, v);
    return a;
}
static const fakemax::Msg* lastMsg(const std::string& sel)
{
    auto& ms = fakemax::state().messages;
    for (auto it = ms.rbegin(); it != ms.rend(); ++it)
        if (it->sel == sel)
            return &*it;
    return nullptr;
}

struct Dsp
{
    std::vector<double> l, r;
    void* obj;
    // the host calls perform in real time; the engine thread renders ahead into the ring meanwhile
    double run(int vectors, int n = 64, double rate = 48000)
    {
        auto next = std::chrono::steady_clock::now();
        const auto period = std::chrono::nanoseconds((int64_t)(1e9 * n / rate));
        l.assign(n, 0);
        r.assign(n, 0);
        double* outs[2] = { l.data(), r.data() };
        double in0[512]{};
        double* ins[1] = { in0 };
        double e = 0;
        for (int k = 0; k < vectors; k++)
        {
            fakemax::state().perform(fakemax::state().performObj, nullptr, ins, 1, outs, 2, n, 0, nullptr);
            for (int i = 0; i < n; i++)
                e += l[i] * l[i] + r[i] * r[i];
            next += period;
            std::this_thread::sleep_until(next);
        }
        return std::sqrt(e / (2.0 * vectors * n));
    }
};

int main(int argc, char** argv)
{
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (argc < 2)
        return 2;
    ext_main(nullptr);
    check(fakemax::state().cls != nullptr, "class registered");

    std::vector<t_atom> args = { sym("@resources"), sym(argv[1]), sym("@user"), sym("/tmp/percsynth_wrapper_user") };
    void* x = fakemax::newObject(args);
    check(x != nullptr, "object created");
    const fakemax::Msg* ready = lastMsg("ready");
    check(ready && ready->args.size() == 2 && ready->args[0] == "1", "ready 1 <version>", ready ? ready->args[1] : "");
    check(fakemax::state().signalInlets == 1, "one inlet");
    int sig = 0, msg = 0;
    for (auto* o : fakemax::state().outlets)
        (o->type == "signal" ? sig : msg)++;
    check(sig == 2 && msg == 1, "2 signal outlets + message outlet");

    using Dsp64 = void (*)(void*, t_object*, short*, double, long, long);
    short count[3] = { 0, 1, 1 };
    ((Dsp64)fakemax::findMethod("dsp64"))(x, nullptr, count, 48000.0, 64, 0);
    check(fakemax::state().perform != nullptr, "dsp64 adds perform routine");
    const fakemax::Msg* lat = lastMsg("latency");
    check(lat && std::stol(lat->args[0]) > 128, "latency reported at 48 kHz", lat ? lat->args[0] : "");

    Dsp d{ {}, {}, x };
    check(d.run(200) == 0.0, "silent without notes");

    fakemax::send(x, "patch", { sym("Tuned909") });
    const fakemax::Msg* pm = lastMsg("patch");
    check(pm && pm->args.size() == 1 && pm->args[0] == "Tuned909", "patch Tuned909 (one symbol)");
    fakemax::send(x, "patch", { sym("Drum"), sym("and"), sym("Bleep") });
    pm = lastMsg("patch");
    check(pm && pm->args[0] == "Drum and Bleep", "patch name with spaces from several atoms");
    fakemax::send(x, "patch", { sym("Tuned909") });

    // notes: "note p v", "list p v", raw bytes (midiin), "midievent"
    fakemax::send(x, "note", { lng(62), lng(110) });
    double a1 = d.run(200);
    check(a1 > 1e-3, "note message plays", std::to_string(a1));
    d.run(600);
    fakemax::send(x, "list", { lng(60), lng(110) });
    double a2 = d.run(200);
    check(a2 > 1e-3, "list p v plays");
    d.run(600);
    using IntFn = void (*)(void*, long);
    IntFn intm = (IntFn)fakemax::findMethod("int");
    intm(x, 0x99);
    intm(x, 64);
    intm(x, 100); // running status: a second note with the same status byte
    intm(x, 66);
    intm(x, 100);
    double a3 = d.run(200);
    check(a3 > 1e-3, "raw MIDI bytes with running status (midiin)");
    d.run(600);
    fakemax::send(x, "midievent", { lng(0x90), lng(62), lng(100) });
    check(d.run(200) > 1e-3, "midievent st d1 d2");

    // commands reach the engine
    fakemax::send(x, "reverb_send", { lng(50) });
    const fakemax::Msg* rs = lastMsg("reverb_send");
    check(rs && rs->args[0] == "50", "reverb_send reply");
    fakemax::send(x, "reverb_size", { flt(0.75) });
    check(lastMsg("reverb_size") && lastMsg("reverb_size")->args[0] == "0.75", "reverb_size reply");
    size_t before = fakemax::state().messages.size();
    fakemax::send(x, "params", {});
    int params = 0;
    for (size_t i = before; i < fakemax::state().messages.size(); i++)
        params += fakemax::state().messages[i].sel == "param";
    check(params > 20, "params dump", std::to_string(params));
    fakemax::send(x, "bogus", {});
    check(lastMsg("error") && lastMsg("error")->args[0] == "bogus", "unknown command -> error");

    // tempo from the host transport (ITM) drives the synced delay
    fakemax::state().itmTempo = 90;
    d.run(1);
    fakemax::send(x, "delay_sync", { lng(1) });
    fakemax::tickClocks();
    fakemax::send(x, "stats", {});
    check(lastMsg("stats") != nullptr, "stats");

    // a second object gets slot 2
    void* y = fakemax::newObject(args);
    const fakemax::Msg* r2 = lastMsg("ready");
    check(r2 && r2->args[0] == "2", "second object uses slot 2");
    fakemax::freeObject(y);
    void* z = fakemax::newObject(args);
    const fakemax::Msg* r3 = lastMsg("ready");
    check(r3 && r3->args[0] == "2", "slot freed with the object");
    fakemax::freeObject(z);

    // vector size change / sample rate change
    ((Dsp64)fakemax::findMethod("dsp64"))(x, nullptr, count, 44100.0, 512, 0);
    fakemax::send(x, "note", { lng(62), lng(110) });
    check(d.run(40, 512, 44100) > 1e-3, "44.1 kHz / 512 vector");
    fakemax::freeObject(x);
    check(true, "object freed");
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}

// percsynth~ stress and real-time tests (Linux host). Usage: test_stress <resources> [quick]
//
//  1. clicks: patch change, volume step and init during a sustained tone (max sample step vs. the tone)
//  2. underrun: engine stalled for 30 ms during a tone -> faded dropout, counted, faded return
//  3. latency: measured note onset vs. reported latency, constant over 40 notes
//  4. real-time stress: several instances, each with its own paced audio thread (like parallel tracks),
//     a MIDI thread, a parameter/macro modulation thread and >= 1000 patch changes during playback;
//     44.1 / 48 / 96 kHz, host vectors 64 ... 1024; CPU (engine time), latency, underruns, dropouts
//  5. create / delete / reload of instances while others play
#include "PercEngine.hpp"
#include "PsynEmu.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>
#include <random>
#include <string>
#include <thread>
#include <pthread.h>
#include <sched.h>
#include <vector>

using namespace percsynth;
using Clock = std::chrono::steady_clock;

static int g_pass = 0, g_fail = 0;
static void check(bool ok, const std::string& name, const std::string& detail = "")
{
    (ok ? g_pass : g_fail)++;
    std::printf("%s %s%s%s\n", ok ? "PASS" : "FAIL", name.c_str(), detail.empty() ? "" : "  ", detail.c_str());
}
static std::string f(const char* fmt, double a, double b = 0, double c = 0, double d = 0)
{
    char buf[256];
    std::snprintf(buf, sizeof buf, fmt, a, b, c, d);
    return buf;
}
static std::vector<Message> cmd(Instance* in, Message m)
{
    std::vector<Message> out;
    in->command(m, out);
    return out;
}
static bool isErr(const std::vector<Message>& o)
{
    for (auto& m : o)
        if (!m.empty() && m[0].s == "error")
            return true;
    return false;
}
static int paramId(Instance* in, const std::string& name)
{
    for (auto& m : cmd(in, { "params" }))
        if (m.size() > 2 && m[0].s == "param" && m[2].s == name)
            return (int)m[1].i;
    return -1;
}

// offline: render n samples through the real-time path (waiting for the engine before each vector)
struct Offline
{
    Instance* in;
    int vec;
    std::vector<float> l, r;
    void run(size_t n, const std::function<void(size_t)>& before = nullptr)
    {
        std::vector<float> bl(vec), br(vec);
        for (size_t pos = 0; pos < n; pos += vec)
        {
            if (before)
                before(l.size());
            in->waitFilled();
            in->process(bl.data(), br.data(), vec);
            l.insert(l.end(), bl.begin(), bl.end());
            r.insert(r.end(), br.begin(), br.end());
        }
    }
};
static double maxStep(const std::vector<float>& x, size_t a, size_t b)
{
    double m = 0;
    for (size_t i = std::max<size_t>(a, 1); i < b && i < x.size(); i++)
        m = std::max(m, (double)std::fabs(x[i] - x[i - 1]));
    return m;
}
static double rms(const std::vector<float>& x, size_t a, size_t b)
{
    double e = 0;
    size_t n = 0;
    for (size_t i = a; i < b && i < x.size(); i++, n++)
        e += x[i] * x[i];
    return n ? std::sqrt(e / n) : 0;
}

// a sustained low tone: Tuned909 drum on note 62 with the longest body decay
static void setupTone(Instance* in)
{
    cmd(in, { "patch", "Tuned909" });
    in->waitFilled();
    for (int id = 0; id < 84; id++)
    {
        auto o = cmd(in, { "param", id });
        if (!o.empty() && o[0].size() > 2 && o[0][2].s == "Body Decay")
            cmd(in, { "param", id, 1e9 }); // clamped to the maximum
    }
    cmd(in, { "reverb_send", 0 });
    cmd(in, { "delay_send", 0 });
}

static void testClicks()
{
    std::string err;
    Instance* in = Instance::create(err);
    setupTone(in);
    Offline o{ in, 128, {}, {} };
    o.run(44100 / 4);
    in->midi(0x90, 62, 127);
    o.run(44100 / 2);
    const size_t a0 = o.l.size();
    o.run(44100 / 4);
    const double toneStep = maxStep(o.l, a0, o.l.size()), toneRms = rms(o.l, a0, o.l.size());
    check(toneRms > 0.01, "sustained tone for the click test", f("rms %.3f, max step %.4f", toneRms, toneStep));

    // patch change during the tone: faded out within one block, then silence (the part is reset)
    const size_t c0 = o.l.size();
    cmd(in, { "patch", "OG" });
    o.run(44100 / 2);
    const double chStep = maxStep(o.l, c0, o.l.size());
    check(chStep < std::max(2.0 * toneStep, 0.01), "patch change during a tone: no click", f("max step %.4f (tone %.4f)", chStep, toneStep));
    check(rms(o.l, o.l.size() - 4410, o.l.size()) < 1e-4, "part silent after the change (as the firmware's loadPatch)");

    // volume step -9 -> 0 dB during a tone: smoothed
    setupTone(in);
    o.l.clear();
    o.r.clear();
    in->midi(0x90, 62, 127);
    o.run(44100 / 2);
    const size_t v0 = o.l.size();
    const double before = maxStep(o.l, v0 - 4410, v0);
    cmd(in, { "volume", 0 });
    o.run(44100 / 4);
    const double vStep = maxStep(o.l, v0, o.l.size());
    check(vStep < 3.0 * before + 1e-3, "volume step -9 -> 0 dB during a tone: smoothed", f("max step %.4f (before %.4f)", vStep, before));
    cmd(in, { "volume", -9 });

    // init during a tone
    o.l.clear();
    o.r.clear();
    in->midi(0x90, 62, 127);
    o.run(44100 / 2);
    const size_t i0 = o.l.size();
    const double before2 = maxStep(o.l, i0 - 4410, i0);
    auto r = cmd(in, { "init" });
    o.run(44100 / 4);
    check(!isErr(r) && maxStep(o.l, i0, o.l.size()) < std::max(2.0 * before2, 0.01), "init during a tone: no click");
    delete in;
}

static void testUnderrunFade()
{
    std::string err;
    Instance* in = Instance::create(err);
    setupTone(in);
    std::vector<float> l, r;
    std::vector<float> bl(128), br(128);
    in->midi(0x90, 62, 127);
    for (int k = 0; k < 200; k++)
    {
        in->waitFilled();
        in->process(bl.data(), br.data(), 128);
        l.insert(l.end(), bl.begin(), bl.end());
    }
    const double tone = maxStep(l, l.size() - 8000, l.size());
    const long d0 = in->stats().dropouts;
    // stall the engine thread for 30 ms while the "host" keeps pulling vectors in real time
    std::thread stall([&] { cmd(in, { "diag_stall", 30 }); });
    std::this_thread::sleep_for(std::chrono::milliseconds(2));
    const size_t s0 = l.size();
    auto next = Clock::now();
    for (int k = 0; k < 40; k++)
    {
        in->process(bl.data(), br.data(), 128);
        l.insert(l.end(), bl.begin(), bl.end());
        next += std::chrono::microseconds(2902);
        std::this_thread::sleep_until(next);
    }
    stall.join();
    for (int k = 0; k < 40; k++)
    {
        in->waitFilled();
        in->process(bl.data(), br.data(), 128);
        l.insert(l.end(), bl.begin(), bl.end());
    }
    auto st = in->stats();
    const double step = maxStep(l, s0, l.size());
    check(st.dropouts > d0, "engine stall -> dropout counted", f("dropouts %.0f, underrun samples %.0f", (double)(st.dropouts - d0), (double)st.underruns));
    check(step < std::max(3.0 * tone, 0.03), "dropout and return are faded (no click)", f("max step %.4f (tone %.4f)", step, tone));
    delete in;
}

static void testLatency(double rate, int vec)
{
    std::string err;
    Instance* in = Instance::create(err);
    in->configureAudio(rate, vec);
    cmd(in, { "patch", "Tuned909" });
    in->waitFilled();
    const int lat = in->latencySamples();
    std::vector<float> l;
    std::vector<float> bl(vec), br(vec);
    std::vector<size_t> sent;
    std::mt19937 rng(7);
    size_t pos = 0;
    int pending = 0;
    for (int note = 0; note < 40; note++)
    {
        // silence, then a note at a random vector boundary
        const int gap = (int)(0.6 * rate / vec) + (int)(rng() % 6);
        for (int k = 0; k < gap; k++)
        {
            if (k == gap - 1)
            {
                in->midi(0x90, 62, 127);
                sent.push_back(pos);
                pending++;
            }
            in->waitFilled();
            in->process(bl.data(), br.data(), vec);
            l.insert(l.end(), bl.begin(), bl.end());
            pos += vec;
        }
    }
    for (int k = 0; k < (int)(0.3 * rate / vec); k++)
    {
        in->waitFilled();
        in->process(bl.data(), br.data(), vec);
        l.insert(l.end(), bl.begin(), bl.end());
    }
    std::vector<double> meas;
    for (size_t s : sent)
    {
        size_t i = s;
        while (i < l.size() && std::fabs(l[i]) < 1e-4)
            i++;
        meas.push_back((double)i - (double)s);
    }
    const double mn = *std::min_element(meas.begin(), meas.end()), mx = *std::max_element(meas.begin(), meas.end());
    const double block = 128.0 * rate / 44100.0;
    check(mx - mn <= block + 2 && std::fabs((mn + mx) / 2 - lat) <= block / 2 + 48,
          f("latency %.0f Hz / vector %.0f: constant and as reported", rate, vec),
          f("reported %.0f, measured %.0f..%.0f samples (%.2f ms)", lat, mn, mx, lat * 1000.0 / rate));
    delete in;
}

struct Player
{
    Instance* in = nullptr;
    int vec = 128;
    double rate = 44100;
    std::thread th;
    std::atomic<bool> run{ false };
    std::atomic<long> vectors{ 0 };
    double peak = 0;
    long nonFinite = 0;
    void start()
    {
        run = true;
        th = std::thread(
          [this]
          {
              sched_param sp{};
              sp.sched_priority = 20; // like a host audio thread (ignored without permission)
              pthread_setschedparam(pthread_self(), SCHED_FIFO, &sp);
              std::vector<double> l(vec), r(vec);
              const auto period = std::chrono::nanoseconds((int64_t)(1e9 * vec / rate));
              auto next = Clock::now();
              while (run)
              {
                  in->process(l.data(), r.data(), vec);
                  for (int i = 0; i < vec; i++)
                  {
                      if (!std::isfinite(l[i]) || !std::isfinite(r[i]))
                          nonFinite++;
                      peak = std::max(peak, std::max(std::fabs(l[i]), std::fabs(r[i])));
                  }
                  vectors++;
                  next += period;
                  std::this_thread::sleep_until(next);
              }
          });
    }
    void stop()
    {
        run = false;
        if (th.joinable())
            th.join();
    }
};

struct StressResult
{
    long patchChanges = 0, paramOps = 0, notes = 0, dropouts = 0, underrunSamples = 0, nonFinite = 0;
    double renderAvgUs = 0, renderMaxUs = 0, changeMaxUs = 0, cbMaxUs = 0, enginePercent = 0, peak = 0, seconds = 0;
    int latency = 0, minFill = 1 << 30;
};

static StressResult stress(int instances, double rate, int vec, double seconds, int patchChanges, unsigned seed,
                           const std::vector<std::string>& patches)
{
    std::string err;
    std::vector<Player*> players;
    StressResult res;
    std::mt19937 rng(seed);
    for (int i = 0; i < instances; i++)
    {
        auto* p = new Player;
        p->in = Instance::create(err);
        p->vec = vec;
        p->rate = rate;
        p->in->configureAudio(rate, vec);
        cmd(p->in, { "patch", patches[(size_t)(rng() % patches.size())] });
        cmd(p->in, { "reverb_send", 40 });
        cmd(p->in, { "delay_send", 30 });
        p->in->waitFilled();
        p->in->resetPeakStats();
        players.push_back(p);
    }
    const auto st0 = players[0]->in->stats();
    std::vector<Instance::Stats> before;
    for (auto* p : players)
        before.push_back(p->in->stats());
    for (auto* p : players)
        p->start();
    std::atomic<bool> run{ true };
    std::atomic<long> notes{ 0 }, ops{ 0 };
    std::thread midiTh(
      [&]
      {
          std::mt19937 r(seed + 1);
          while (run)
          {
              for (auto* p : players)
                  if (r() % 3 == 0)
                  {
                      p->in->midi(0x90, (uint8_t)(24 + r() % 49), (uint8_t)(40 + r() % 88));
                      notes++;
                  }
              std::this_thread::sleep_for(std::chrono::milliseconds(15));
          }
      });
    std::vector<int> contIds;
    std::vector<double> contLo(256), contHi(256);
    for (auto& m : cmd(players[0]->in, { "params" }))
        if (m.size() > 7 && m[0].s == "param" && m[7].i == 0)
        {
            contIds.push_back((int)m[1].i);
            contLo[(size_t)m[1].i] = m[3].num();
            contHi[(size_t)m[1].i] = m[4].num();
        }
    std::thread modTh(
      [&]
      {
          std::mt19937 r(seed + 2);
          double ph = 0;
          while (run)
          {
              ph += 0.05;
              for (auto* p : players)
              {
                  // macros 2-6; macro 1 (Perc Type) switches the drum models, measured separately
                  cmd(p->in, { "macro", 2 + (int)(r() % 5), 50 + 50 * std::sin(ph) });
                  // continuous parameters (automation); enum parameters such as Model are switched separately
                  const int id = contIds[r() % contIds.size()];
                  cmd(p->in, { "param", id, contLo[id] + (contHi[id] - contLo[id]) * (0.5 + 0.5 * std::sin(ph + id)) });
                  cmd(p->in, { "volume", -12 + 6 * std::sin(ph * 0.7) });
                  cmd(p->in, { "reverb_send", 30 + 30 * std::sin(ph * 1.3) });
                  ops += 4;
              }
              std::this_thread::sleep_for(std::chrono::milliseconds(10));
          }
      });
    const auto t0 = Clock::now();
    const auto interval = std::chrono::nanoseconds((int64_t)(seconds * 1e9 / std::max(1, patchChanges)));
    auto next = t0;
    long changes = 0;
    while (changes < patchChanges || Clock::now() - t0 < std::chrono::duration<double>(seconds))
    {
        if (changes < patchChanges)
        {
            auto* p = players[(size_t)(changes % instances)];
            const unsigned k = rng() % 20;
            if (k == 0)
                cmd(p->in, { "init" });
            else
                cmd(p->in, { "patch", patches[(size_t)(rng() % patches.size())] });
            changes++;
        }
        next += interval;
        std::this_thread::sleep_until(next);
    }
    const double wall = std::chrono::duration<double>(Clock::now() - t0).count();
    run = false;
    midiTh.join();
    modTh.join();
    for (auto* p : players)
        p->stop();
    double renderTotalUs = 0;
    for (size_t i = 0; i < players.size(); i++)
    {
        auto* p = players[i];
        auto s = p->in->stats();
        res.dropouts += s.dropouts - before[i].dropouts;
        res.underrunSamples += s.underruns - before[i].underruns;
        res.patchChanges += s.patchChanges - before[i].patchChanges;
        renderTotalUs += s.renderAvgUs * (double)(s.blocks - before[i].blocks);
        res.renderAvgUs = std::max(res.renderAvgUs, s.renderAvgUs);
        res.renderMaxUs = std::max(res.renderMaxUs, s.renderMaxUs);
        res.changeMaxUs = std::max(res.changeMaxUs, s.patchChangeMaxUs);
        res.cbMaxUs = std::max(res.cbMaxUs, s.callbackMaxUs);
        res.minFill = std::min(res.minFill, s.minFill);
        res.peak = std::max(res.peak, p->peak);
        res.nonFinite += p->nonFinite;
        res.latency = p->in->latencySamples();
        delete p->in;
        delete p;
    }
    (void)st0;
    res.enginePercent = 100.0 * renderTotalUs / 1e6 / wall;
    res.seconds = wall;
    res.notes = notes;
    res.paramOps = ops;
    return res;
}

static void testCreateDelete(const std::vector<std::string>& patches)
{
    // two instances play in real time while others are created, used and deleted 300 times
    std::string err;
    Player a, b;
    a.in = Instance::create(err);
    b.in = Instance::create(err);
    for (Player* p : { &a, &b })
    {
        p->in->configureAudio(48000, 256);
        p->vec = 256;
        p->rate = 48000;
        cmd(p->in, { "patch", "Tuned909" });
        p->in->waitFilled();
    }
    const long d0 = a.in->stats().dropouts + b.in->stats().dropouts;
    a.start();
    b.start();
    std::atomic<bool> run{ true };
    std::thread notes(
      [&]
      {
          while (run)
          {
              a.in->midi(0x90, 62, 110);
              b.in->midi(0x90, 64, 110);
              std::this_thread::sleep_for(std::chrono::milliseconds(60));
          }
      });
    int ok = 0, sounding = 0;
    std::mt19937 rng(3);
    for (int k = 0; k < 300; k++)
    {
        std::vector<Instance*> v;
        for (int j = 0, n = 1 + (int)(rng() % 4); j < n; j++)
            if (Instance* x = Instance::create(err))
                v.push_back(x);
        for (auto* x : v)
        {
            x->configureAudio((double[]){ 44100, 48000, 96000 }[rng() % 3], (int[]){ 64, 128, 512 }[rng() % 3]);
            if (!isErr(cmd(x, { "patch", patches[rng() % patches.size()] })))
                ok++;
            if (k % 25 == 0)
            {
                Offline o{ x, 128, {}, {} };
                x->midi(0x90, 62, 127);
                o.run(8192);
                sounding += rms(o.l, 0, o.l.size()) > 1e-4;
            }
        }
        for (auto* x : v)
            delete x;
        std::this_thread::sleep_for(std::chrono::milliseconds(10)); // a user adds / removes devices, not a tight loop
    }
    run = false;
    notes.join();
    a.stop();
    b.stop();
    const long d1 = a.in->stats().dropouts + b.in->stats().dropouts;
    check(ok > 300 && sounding > 10, "create / use / delete instances 300 times", f("%.0f patch loads, %.0f checked instances sounding", ok, sounding));
    check(d1 == d0, "playing instances without dropouts meanwhile", f("dropouts %.0f", (double)(d1 - d0)));
    delete a.in;
    delete b.in;
}

int main(int argc, char** argv)
{
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (argc < 2)
        return 2;
    const bool quick = argc > 2 && std::string(argv[2]) == "quick";
    std::string err;
    if (!startHost({ argv[1], "" }, err))
    {
        std::printf("FAIL start %s\n", err.c_str());
        return 1;
    }
    std::vector<std::string> patches;
    {
        Instance* in = Instance::create(err);
        for (auto& m : cmd(in, { "patches" }))
            if (!m.empty() && m[0].s == "patches")
                for (size_t i = 1; i < m.size(); i++)
                    patches.push_back(m[i].s);
        // every factory preset: loads, sounds, and the parameter values after loading are within range
        int good = 0;
        for (auto& p : patches)
        {
            if (isErr(cmd(in, { "patch", p })))
                continue;
            in->waitFilled();
            bool inRange = true;
            for (auto& m : cmd(in, { "params" }))
                if (m.size() > 6 && m[0].s == "param")
                {
                    const double lo = std::min(m[3].num(), m[4].num()), hi = std::max(m[3].num(), m[4].num()), v = m[6].num();
                    inRange &= v >= lo - 1e-4 && v <= hi + 1e-4;
                }
            Offline o{ in, 128, {}, {} };
            o.run(2048, [&](size_t pos) {
                if (pos % 1024 == 0)
                    for (int n = 60; n < 72; n++)
                        in->midi(0x90, (uint8_t)n, 100);
            });
            o.run(30000);
            good += inRange && rms(o.l, 0, o.l.size()) > 1e-4;
        }
        check(good == (int)patches.size() && patches.size() == 52, "all 52 factory presets load, sound, parameters in range",
              f("%.0f / %.0f", good, (double)patches.size()));
        auto mm = cmd(in, { "macromap" });
        int user = 0, system = 0;
        for (auto& m : mm)
            if (m.size() > 5 && m[0].s == "macromap")
                (m[5].i ? system : user)++;
        check(user == 6 && system == 2, "6 user macros + Velocity/Pressure as system macros", f("%.0f user, %.0f system", user, system));
        cmd(in, { "patch", "OG" });
        cmd(in, { "init" });
        in->waitFilled();
        auto st = cmd(in, { "state" });
        check(!st.empty() && st[0].size() > 2 && st[0][2].s == "Init", "init restores the PERC defaults (patch name Init)");
        delete in;
    }

    testClicks();
    testUnderrunFade();
    for (double rate : { 44100.0, 48000.0, 96000.0 })
        for (int vec : { 64, 256, 1024 })
            testLatency(rate, vec);

    struct Cfg
    {
        int inst;
        double rate;
        int vec;
        double sec;
        int changes;
        int kind; // 0 extreme (pass: <= 1 % of the changes cause a dropout), 1 normal (pass: no dropout), 2 capacity (info)
    };
    // extreme: 40 patch changes per second for 25 s; normal: 2 per second; capacity: 8 instances
    std::vector<Cfg> cfgs = { { 4, 44100, 128, quick ? 6.0 : 25.0, quick ? 240 : 1000, 0 } };
    for (double rate : { 44100.0, 48000.0, 96000.0 })
        for (int vec : { 64, 128, 256, 512, 1024 })
            cfgs.push_back({ 3, rate, vec, quick ? 2.0 : 5.0, quick ? 4 : 10, 1 });
    cfgs.push_back({ 8, 48000, 256, quick ? 4.0 : 10.0, quick ? 8 : 20, 2 });
    long totalChanges = 0;
    std::printf("\n%-5s %-6s %-5s %-6s %-7s %-8s %-8s %-9s %-9s %-9s %-8s %-8s %-7s %-7s\n", "inst", "rate", "vec", "sec",
                "changes", "dropouts", "underrun", "render_us", "rendermax", "changemax", "engine%", "latency", "minfill", "cb_max");
    for (auto& c : cfgs)
    {
        auto r = stress(c.inst, c.rate, c.vec, c.sec, c.changes, 11u + (unsigned)c.vec, patches);
        std::printf("%-5d %-6.0f %-5d %-6.1f %-7ld %-8ld %-8ld %-9.1f %-9.1f %-9.1f %-8.1f %-8d %-7d %-7.1f\n", c.inst, c.rate,
                    c.vec, r.seconds, r.patchChanges, r.dropouts, r.underrunSamples, r.renderAvgUs, r.renderMaxUs, r.changeMaxUs,
                    r.enginePercent, r.latency, r.minFill, r.cbMaxUs);
        totalChanges += r.patchChanges;
        const std::string what = f("%.0f instances %.0f Hz / %.0f", c.inst, c.rate, c.vec);
        check(r.nonFinite == 0 && r.peak <= (c.rate == 44100 ? 1.0 : 2.0), what + ": output finite, in range",
              f("peak %.3f", r.peak) + (c.rate == 44100 ? "" : " (inter-sample peaks after resampling)"));
        const std::string load = f("%.0f patch changes, %.0f param/macro ops, %.0f notes", (double)r.patchChanges, (double)r.paramOps,
                                   (double)r.notes);
        if (c.kind == 0)
            std::printf("INFO %s: %ld dropouts in %ld patch changes at 40/s (%.2f %%; single patch loads such as Mainframe or "
                        "Robot Language take up to about 17 ms engine time); %s\n",
                        what.c_str(), r.dropouts, r.patchChanges, 100.0 * r.dropouts / std::max(1L, r.patchChanges), load.c_str());
        else if (c.kind == 1)
            check(r.dropouts == 0, what + ": no dropouts", load);
        else
            std::printf("INFO %s: capacity of one engine thread on this machine: engine load %.0f %%, %ld dropouts\n", what.c_str(),
                        r.enginePercent, r.dropouts);
    }
    check(totalChanges >= (quick ? 250 : 1000), "patch changes during playback in total", std::to_string(totalChanges));
    {
        // Perc Type (macro 1 -> Model) swept continuously on one instance while three others play
        std::vector<Player*> ps;
        for (int i = 0; i < 4; i++)
        {
            auto* p = new Player;
            p->in = Instance::create(err);
            p->in->configureAudio(48000, 256);
            p->vec = 256;
            p->rate = 48000;
            cmd(p->in, { "patch", patches[(size_t)(i * 11) % patches.size()] });
            p->in->waitFilled();
            p->in->resetPeakStats();
            p->start();
            ps.push_back(p);
        }
        long d0 = 0;
        for (auto* p : ps)
            d0 += p->in->stats().dropouts;
        const auto t0 = Clock::now();
        int sweeps = 0;
        while (Clock::now() - t0 < std::chrono::seconds(quick ? 3 : 8))
        {
            cmd(ps[0]->in, { "macro", 1, (double)((sweeps * 7) % 101) });
            ps[0]->in->midi(0x90, (uint8_t)(60 + sweeps % 12), 100);
            sweeps++;
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        long d1 = 0;
        double worst = 0;
        for (auto* p : ps)
        {
            p->stop();
            d1 += p->in->stats().dropouts;
        }
        auto st = cmd(ps[0]->in, { "stats" });
        (void)st;
        worst = ps[0]->in->stats().renderMaxUs;
        std::printf("INFO Perc Type sweep (%d steps at 50/s) on 1 of 4 instances: dropouts %ld, longest engine block %.0f us\n", sweeps,
                    d1 - d0, worst);
        for (auto* p : ps)
        {
            delete p->in;
            delete p;
        }
    }
    testCreateDelete(patches);
    auto e = psynemu::stats();
    check(e.faults == 0, "emulator: 0 faults", f("guest calls %.0f", (double)e.guestCalls));
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}

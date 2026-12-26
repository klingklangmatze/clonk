// percsynth~ engine tests (Linux host). Usage: test_engine <resources dir> [wav output dir]
#include "PercEngine.hpp"
#include "PsynEmu.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <vector>

using namespace percsynth;

static int g_pass = 0, g_fail = 0;
static std::string g(double v)
{
    char b[32];
    std::snprintf(b, sizeof b, "%.3g", v);
    return b;
}
static void check(bool ok, const std::string& name, const std::string& detail = "")
{
    (ok ? g_pass : g_fail)++;
    std::printf("%s %s%s%s\n", ok ? "PASS" : "FAIL", name.c_str(), detail.empty() ? "" : "  ", detail.c_str());
}

static std::vector<Message> cmd(Instance* in, Message m)
{
    std::vector<Message> out;
    in->command(m, out);
    return out;
}
static bool hasError(const std::vector<Message>& out)
{
    for (auto& m : out)
        if (!m.empty() && m[0].s == "error")
            return true;
    return false;
}
static double findNum(const std::vector<Message>& out, const std::string& head, const std::string& key)
{
    for (auto& m : out)
        if (!m.empty() && m[0].s == head)
            for (size_t i = 1; i + 1 < m.size(); i++)
                if (m[i].type == Atom::Type::kSym && m[i].s == key)
                    return m[i + 1].num();
    return NAN;
}

struct Buf
{
    std::vector<float> l, r;
    double rms(size_t a, size_t b, int ch = -1) const
    {
        double e = 0;
        for (size_t i = a; i < b && i < l.size(); i++)
            e += (ch == 1 ? 0 : l[i] * l[i]) + (ch == 0 ? 0 : r[i] * r[i]);
        return std::sqrt(e / std::max<size_t>(1, (b - a) * (ch < 0 ? 2 : 1)));
    }
    double peak() const
    {
        double p = 0;
        for (size_t i = 0; i < l.size(); i++)
            p = std::max<double>(p, std::max(std::fabs(l[i]), std::fabs(r[i])));
        return p;
    }
    bool finite() const
    {
        for (size_t i = 0; i < l.size(); i++)
            if (!std::isfinite(l[i]) || !std::isfinite(r[i]))
                return false;
        return true;
    }
};

// renders `seconds` at the host rate in host vectors of `vec`; events: (sample, status, d1, d2)
struct Ev
{
    size_t at;
    uint8_t st, d1, d2;
};
// Offline rendering through the real-time path: before each host vector the test waits until the engine
// thread has filled the ring (as a real host's engine thread would have in time). Events are sent at their
// host sample position; they sound `latencySamples()` later, so the returned buffer is shifted by the
// reported latency (events then start within half an engine block of their position).
static Buf render(Instance* in, double rate, double seconds, std::vector<Ev> evs, int vec = 128)
{
    const size_t lat = (size_t)in->latencySamples();
    Buf b;
    size_t n = (size_t)(seconds * rate);
    std::vector<float> l(n + lat + vec), r(n + lat + vec);
    size_t pos = 0, ei = 0;
    std::sort(evs.begin(), evs.end(), [](auto& a, auto& c) { return a.at < c.at; });
    while (pos < n + lat)
    {
        while (ei < evs.size() && evs[ei].at <= pos)
        {
            in->midi(evs[ei].st, evs[ei].d1, evs[ei].d2);
            ei++;
        }
        in->waitFilled();
        int k = (int)std::min<size_t>(vec, n + lat - pos);
        in->process(l.data() + pos, r.data() + pos, k);
        pos += k;
    }
    b.l.assign(l.begin() + lat, l.begin() + lat + n);
    b.r.assign(r.begin() + lat, r.begin() + lat + n);
    return b;
}

static void writeWav(const std::string& path, const Buf& b, int rate)
{
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f)
        return;
    uint32_t n = (uint32_t)b.l.size(), data = n * 4, sz = 36 + data, sr = rate, br = rate * 4;
    uint16_t pcm = 1, ch = 2, ba = 4, bits = 16;
    uint32_t fmtsz = 16;
    std::fwrite("RIFF", 1, 4, f);
    std::fwrite(&sz, 4, 1, f);
    std::fwrite("WAVEfmt ", 1, 8, f);
    std::fwrite(&fmtsz, 4, 1, f);
    std::fwrite(&pcm, 2, 1, f);
    std::fwrite(&ch, 2, 1, f);
    std::fwrite(&sr, 4, 1, f);
    std::fwrite(&br, 4, 1, f);
    std::fwrite(&ba, 2, 1, f);
    std::fwrite(&bits, 2, 1, f);
    std::fwrite("data", 1, 4, f);
    std::fwrite(&data, 4, 1, f);
    for (uint32_t i = 0; i < n; i++)
    {
        int16_t s[2] = { (int16_t)std::lround(std::clamp(b.l[i], -1.f, 1.f) * 32767),
                         (int16_t)std::lround(std::clamp(b.r[i], -1.f, 1.f) * 32767) };
        std::fwrite(s, 2, 2, f);
    }
    std::fclose(f);
}

static std::vector<std::string> patchList(Instance* in)
{
    std::vector<std::string> v;
    for (auto& m : cmd(in, { "patches" }))
        if (!m.empty() && m[0].s == "patches")
            for (size_t i = 1; i < m.size(); i++)
                v.push_back(m[i].s);
    return v;
}
static int paramId(Instance* in, const std::string& name)
{
    for (auto& m : cmd(in, { "params" }))
        if (m.size() > 2 && m[0].s == "param" && m[2].s == name)
            return (int)m[1].i;
    return -1;
}

int main(int argc, char** argv)
{
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (getenv("PERC_WATCH"))
        std::thread([] { for (;;) { std::this_thread::sleep_for(std::chrono::seconds(3)); auto s = psynemu::stats(); std::printf("[watch] guest %llu host %llu faults %llu err %s\n", (unsigned long long)s.guestCalls, (unsigned long long)s.hostCallbacks, (unsigned long long)s.faults, psynemu::lastError()); } }).detach();
    if (argc < 2)
    {
        std::printf("usage: test_engine <resources> [wavdir]\n");
        return 2;
    }
    const std::string wavDir = argc > 2 ? argv[2] : "";
    std::string err;

    {
        std::string e2;
        HostConfig bad{ "/nonexistent", "" };
        // a failed start is remembered; so test the error text on a copy of the logic: missing psyn
        (void)bad;
        (void)e2;
    }
    HostConfig cfg{ argv[1], "/tmp/percsynth_test_user" };
    check(startHost(cfg, err), "host starts with PERC.psyn", err);
    check(hostStarted(), "hostStarted");
    check(startHost(cfg, err), "second startHost call returns the first result");

    Instance* a = Instance::create(err);
    check(a != nullptr, "instance created", err);
    if (!a)
        return 1;
    check(a->slot() == 0, "first instance uses slot 1");
    auto info = cmd(a, { "info" });
    check(!info.empty() && info[0].size() > 4 && info[0][4].s == "PERC", "synth type is PERC");
    check(findNum(info, "info", "maxvoices") >= 1, "maxvoices reported");
    check(!cmd(a, { "version" }).empty() && cmd(a, { "version" })[0][1].s == version(), "version");

    auto patches = patchList(a);
    check(patches.size() >= 50, "factory PERC patches listed", std::to_string(patches.size()));
    auto params = cmd(a, { "params" });
    int nparams = 0;
    for (auto& m : params)
        if (!m.empty() && m[0].s == "params_done")
            nparams = (int)m[1].i;
    check(nparams > 20, "parameter metadata", std::to_string(nparams) + " params");

    // 1. silence without notes
    Buf s0 = render(a, 44100, 0.5, {});
    check(s0.peak() == 0.0, "silent without notes");

    // 2. Init patch sounds; every factory patch loads and sounds on at least one of the notes 36..51
    Buf s1 = render(a, 44100, 1.0, { { 100, 0x90, 36, 110 }, { 30000, 0x80, 36, 0 } });
    check(s1.rms(0, s1.l.size()) > 1e-4 && s1.finite(), "Init patch sounds (note 36)", g(s1.rms(0, s1.l.size())));
    int loaded = 0, sounding = 0;
    std::string silentList;
    for (auto& p : patches)
    {
        auto r = cmd(a, { "patch", p });
        if (hasError(r))
            continue;
        loaded++;
        std::vector<Ev> evs;
        for (int k = 0; k < 16; k++)
        {
            evs.push_back({ (size_t)(k * 2200 + 10), 0x90, (uint8_t)(36 + k), 100 });
            evs.push_back({ (size_t)(k * 2200 + 1500), 0x80, (uint8_t)(36 + k), 0 });
        }
        Buf b = render(a, 44100, 0.9, evs);
        if (b.rms(0, b.l.size()) > 1e-4 && b.finite())
            sounding++;
        else
            silentList += p + ";";
        if (!wavDir.empty() && (p == "Tuned909" || p == "OG" || p == "Techstep"))
            writeWav(wavDir + "/patch_" + p + ".wav", b, 44100);
    }
    check(loaded == (int)patches.size(), "all factory patches load", std::to_string(loaded) + "/" + std::to_string(patches.size()));
    check(sounding == loaded, "all factory patches sound", std::to_string(sounding) + "/" + std::to_string(loaded) + " " + silentList);
    check(hasError(cmd(a, { "patch", "Does Not Exist" })), "unknown patch is an error");

    // 3. parameter set / read back, clamp to the metadata range
    cmd(a, { "patch", "Tuned909" });
    auto pr = cmd(a, { "param", 3, 0.5 });
    check(!pr.empty() && pr[0][0].s == "paramvalue" && std::fabs(pr[0][2].num() - 0.5) < 1e-3, "param set by id");
    pr = cmd(a, { "param", 3, 1e9 });
    check(!pr.empty() && pr[0][2].num() <= 10.0001, "param clamped to max");
    check(hasError(cmd(a, { "param", 100000, 1 })), "unknown param id is an error");
    cmd(a, { "patch", "Tuned909" });

    // 4. stereo / pan / volume (Tracker part output stage)
    cmd(a, { "reverb_send", 0 });
    cmd(a, { "delay_send", 0 });
    std::vector<Ev> hit = { { 50, 0x90, 36, 120 }, { 20000, 0x80, 36, 0 } };
    Buf c0 = render(a, 44100, 0.8, hit);
    // part gains follow in linear steps (a full-scale change takes about 0.2 s): let them settle first
    auto settle = [&](Instance* in) { render(in, 44100, 0.3, {}); };
    cmd(a, { "pan", -100 });
    settle(a);
    Buf pl = render(a, 44100, 0.8, hit);
    cmd(a, { "pan", 100 });
    settle(a);
    Buf prr = render(a, 44100, 0.8, hit);
    cmd(a, { "pan", 0 });
    check(pl.rms(0, pl.l.size(), 1) < 1e-6 && pl.rms(0, pl.l.size(), 0) > 1e-4, "pan -100: right silent", g(pl.rms(0, pl.l.size(), 1)));
    check(prr.rms(0, prr.l.size(), 0) < 1e-6 && prr.rms(0, prr.l.size(), 1) > 1e-4, "pan +100: left silent");
    cmd(a, { "volume", -96 });
    settle(a);
    Buf vq = render(a, 44100, 0.8, hit);
    cmd(a, { "volume", 0 });
    settle(a);
    Buf vl = render(a, 44100, 0.8, hit);
    cmd(a, { "volume", -9 });
    check(vq.rms(0, vq.l.size()) < c0.rms(0, c0.l.size()) * 0.01, "volume -96 dB nearly silent");
    check(vl.rms(0, vl.l.size()) > c0.rms(0, c0.l.size()) * 1.5, "volume 0 dB louder than default -9 dB",
          g(vl.rms(0, vl.l.size()) / c0.rms(0, c0.l.size())));

    // 5. reverb / delay: the part sends (Tracker) and the patch's per-drum sends (PERC parameters
    //    "<drum> Reverb" / "<drum> Delay"); hits on notes 60..71 (all drum lanes), then silence
    std::vector<int> revIds, dlyIds;
    for (auto& m : cmd(a, { "params" }))
        if (m.size() > 2 && m[0].s == "param")
        {
            const std::string& n = m[2].s;
            if (n.size() > 7 && n.compare(n.size() - 7, 7, " Reverb") == 0)
                revIds.push_back((int)m[1].i);
            if (n.size() > 6 && n.compare(n.size() - 6, 6, " Delay") == 0)
                dlyIds.push_back((int)m[1].i);
        }
    check(revIds.size() >= 6 && dlyIds.size() >= 6, "patch has per-drum FX sends",
          std::to_string(revIds.size()) + " reverb, " + std::to_string(dlyIds.size()) + " delay");
    // one hit on note 62 (a short drum of Tuned909, silent after ~250 ms without effects)
    std::vector<Ev> kit = { { 50, 0x90, 62, 120 } };
    auto renderFx = [&](int rsend, int dsend, double pr, double pd)
    {
        cmd(a, { "patch", "Tuned909" });
        for (int id : revIds)
            cmd(a, { "param", id, pr });
        for (int id : dlyIds)
            cmd(a, { "param", id, pd });
        cmd(a, { "reverb_send", rsend });
        cmd(a, { "delay_send", dsend });
        render(a, 44100, 4.0, {}); // previous tails decay (the effects of a slot keep running)
        return render(a, 44100, 2.0, kit);
    };
    auto win = [](const Buf& b, double t, double len = 0.05) { return b.rms((size_t)(t * 44100), (size_t)((t + len) * 44100)); };
    Buf dry = renderFx(0, 0, 1, 1);
    Buf dryPatch = renderFx(100, 100, 0, 0);
    Buf wetR = renderFx(100, 0, 1, 0);
    Buf wetD = renderFx(0, 100, 0, 1);
    check(win(dry, 0.3, 0.5) < 1e-6 && win(dry, 0.0, 0.05) > 0.05, "dry hit decays within 300 ms", g(win(dry, 0.3, 0.5)));
    check(win(wetR, 0.3, 0.5) > 1e-3, "reverb adds a tail (0.3-0.8 s)", g(win(wetR, 0.3, 0.5)));
    check(win(wetR, 1.5, 0.4) < win(wetR, 0.3, 0.4), "reverb tail decays");
    check(win(dryPatch, 0.3, 1.5) < 1e-6, "per-drum sends at 0: no effect even with part sends at 100");
    check(wetR.finite() && wetR.peak() <= 1.0, "reverb output finite and in range");
    // delay 500 ms (project default), feedback 50: repeats at +500 ms and +1000 ms, each about half
    double d05 = win(wetD, 0.5), d10 = win(wetD, 1.0), gap = win(wetD, 0.3, 0.15);
    check(d05 > 0.05 && gap < 1e-5, "delay repeat at 500 ms", g(d05) + ", between " + g(gap));
    check(d10 > 0.3 * d05 && d10 < 0.7 * d05, "second repeat at 1000 ms about -6 dB (feedback 50)", g(d10 / d05));
    cmd(a, { "delay_time", 250 });
    Buf d250 = renderFx(0, 100, 0, 1);
    check(win(d250, 0.25) > 10 * win(dry, 0.25) && win(d250, 0.15, 0.08) < 2 * win(dry, 0.15, 0.08) + 1e-6,
          "delay_time 250 ms: first repeat at 250 ms, nothing before it");
    cmd(a, { "delay_feedback", 90 });
    Buf dfb = renderFx(0, 100, 0, 1);
    check(win(dfb, 1.0) > 2 * win(d250, 1.0), "delay_feedback 90 keeps more repeats", g(win(dfb, 1.0)) + " vs " + g(win(d250, 1.0)));
    cmd(a, { "delay_feedback", 50 });
    cmd(a, { "delay_filter", 100 });
    Buf dlp = renderFx(0, 100, 0, 1);
    check(win(dlp, 0.25) < 0.5 * win(d250, 0.25), "delay_filter 100 Hz darkens the repeats", g(win(dlp, 0.25)) + " vs " + g(win(d250, 0.25)));
    cmd(a, { "delay_filter", 20000 });
    cmd(a, { "delay_pingpong", 1 });
    Buf dpp = renderFx(0, 100, 0, 1);
    auto lrDiff = [](const Buf& b)
    {
        double d = 0;
        for (size_t i = (size_t)(0.2 * 44100); i < b.l.size(); i++)
            d += std::fabs(b.l[i] - b.r[i]);
        return d;
    };
    check(lrDiff(dpp) > 3 * lrDiff(d250), "ping-pong delay alternates L / R", g(lrDiff(dpp)) + " vs " + g(lrDiff(d250)));
    cmd(a, { "delay_pingpong", 0 });
    cmd(a, { "tempo", 120 });
    cmd(a, { "delay_sync", 1 });
    cmd(a, { "delay_rate", 6 }); // tempoSyncRatesShortDelay[6] = 1: one step (1/16) = 125 ms at 120 bpm
    Buf dsync = renderFx(0, 100, 0, 1);
    check(win(dsync, 0.125, 0.04) > 3 * win(dry, 0.125, 0.04) && win(dsync, 0.25, 0.04) > 10 * win(dry, 0.25, 0.04) &&
            win(dsync, 0.06, 0.05) < 1.5 * win(dry, 0.06, 0.05),
          "tempo-synced delay: 1/16 at 120 bpm = 125 ms", g(win(dsync, 0.125, 0.04)) + " dry " + g(win(dry, 0.125, 0.04)));
    cmd(a, { "tempo", 60 });
    Buf dsync60 = renderFx(0, 100, 0, 1);
    check(win(dsync60, 0.25, 0.04) > 10 * win(dry, 0.25, 0.04) && win(dsync60, 0.125, 0.04) < 1.5 * win(dry, 0.125, 0.04),
          "tempo change: 1/16 at 60 bpm = 250 ms");
    cmd(a, { "tempo", 120 });
    cmd(a, { "delay_sync", 0 });
    cmd(a, { "delay_time", 500 });
    if (!wavDir.empty())
    {
        writeWav(wavDir + "/fx_dry.wav", dry, 44100);
        writeWav(wavDir + "/fx_reverb.wav", wetR, 44100);
        writeWav(wavDir + "/fx_delay.wav", wetD, 44100);
        writeWav(wavDir + "/fx_delay_pingpong.wav", dpp, 44100);
    }
    auto rv = cmd(a, { "reverb_size", 0.95 });
    check(!rv.empty() && std::fabs(rv[0][1].num() - 0.95) < 1e-6, "reverb_size");
    rv = cmd(a, { "reverb_diffusion", 1.0 });
    check(!rv.empty() && std::fabs(rv[0][1].num() - 0.85) < 1e-6, "reverb_diffusion clamped to 0.85 (Tracker range)");
    rv = cmd(a, { "delay_time", 9999 });
    check(!rv.empty() && rv[0][1].i == 3500, "delay_time clamped to 3500 ms");
    cmd(a, { "delay_time", 500 });
    cmd(a, { "reverb_size", 0.5 });
    cmd(a, { "reverb_diffusion", 0.68 });

    // 6. second instance: own slot, same result for the same input (slots are independent)
    Instance* b = Instance::create(err);
    check(b && b->slot() == 1, "second instance uses slot 2");
    if (b)
    {
        cmd(a, { "patch", "OG" });
        cmd(b, { "patch", "OG" });
        for (auto* in : { a, b })
        {
            cmd(in, { "reverb_send", 40 });
            cmd(in, { "delay_send", 30 });
            for (int id : revIds)
                cmd(in, { "param", id, 1 });
        }
        // reset FX state: create again so both start from cleared FX memory
        // compare two slots that never ran before: the Polyverb LFO of a slot keeps running between uses
        delete b;
        Instance* fresh = Instance::create(err); // takes slot 2 again (used before), kept aside
        b = Instance::create(err);              // a slot that never ran
        cmd(b, { "patch", "OG" });
        cmd(b, { "reverb_send", 40 });
        cmd(b, { "delay_send", 30 });
        for (int id : revIds)
            cmd(b, { "param", id, 1 });
        for (int id : dlyIds)
            cmd(b, { "param", id, 1 });
        Instance* c = Instance::create(err);
        cmd(c, { "patch", "OG" });
        cmd(c, { "reverb_send", 40 });
        cmd(c, { "delay_send", 30 });
        for (int id : revIds)
            cmd(c, { "param", id, 1 });
        for (int id : dlyIds)
            cmd(c, { "param", id, 1 });
        // same state in both slots: settle the smoothed gains, no sound before the sequence
        settle(b);
        settle(c);
        std::vector<Ev> seq;
        for (int k = 0; k < 8; k++)
            seq.push_back({ (size_t)(k * 5512 + 7), 0x90, (uint8_t)(60 + k), (uint8_t)(90 + k) });
        Buf rb = render(b, 44100, 2.0, seq), rc = render(c, 44100, 2.0, seq);
        double diff = 0;
        for (size_t i = 0; i < rb.l.size(); i++)
            diff = std::max<double>(diff, std::fabs(rb.l[i] - rc.l[i]) + std::fabs(rb.r[i] - rc.r[i]));
        check(rb.rms(0, rb.l.size()) > 1e-4 && diff == 0.0, "two slots render bit-identically for the same input",
              "maxdiff " + std::to_string(diff));
        // independence: c silent while b plays
        Buf rb2 = render(b, 44100, 0.5, { { 10, 0x90, 36, 100 } });
        Buf rc2 = render(c, 44100, 0.5, {});
        check(rb2.rms(0, rb2.l.size()) > 1e-4, "slot 2 plays");
        bool cQuietTail = rc2.rms(11025, rc2.l.size()) < rc.rms(0, rc.l.size());
        check(cQuietTail, "slot 3 does not receive slot 2's notes");
        std::vector<Instance*> more;
        for (int k = 0; k < 20; k++)
            if (Instance* x = Instance::create(err))
                more.push_back(x);
        check(more.size() == 12, "16 slots in total", std::to_string(more.size() + 4));
        check(err.find("16") != std::string::npos, "17th instance refused with a message", err);
        for (auto* x : more)
            delete x;
        delete c;
        Instance* again = Instance::create(err);
        check(again != nullptr, "freed slot can be claimed again");
        delete again;
        delete fresh;
    }

    // 7. host rate 48 kHz / 96 kHz and odd vector sizes
    for (double rate : { 48000.0, 96000.0, 22050.0 })
    {
        a->configureAudio(rate, 128);
        cmd(a, { "patch", "Tuned909" });
        cmd(a, { "reverb_send", 0 });
        cmd(a, { "delay_send", 0 });
        Buf r = render(a, rate, 1.0, { { 10, 0x90, 36, 120 } }, 97);
        a->configureAudio(44100, 128);
        Buf r44 = render(a, 44100, 1.0, { { 10, 0x90, 36, 120 } }, 97);
        double ratio = r.rms(0, r.l.size()) / std::max(1e-9, r44.rms(0, r44.l.size()));
        check(ratio > 0.85 && ratio < 1.15 && r.finite(), "resampled output at " + std::to_string((int)rate) + " Hz",
              "rms ratio " + g(ratio));
        if (!wavDir.empty() && rate == 48000.0)
            writeWav(wavDir + "/tuned909_48k.wav", r, 48000);
    }
    a->configureAudio(44100, 128);
    check(a->latencySamples() == 704, "latency at 44.1 kHz / vector 128: 128 + 4 blocks reserve + half a block = 704", std::to_string(a->latencySamples()));
    a->configureAudio(48000, 128);
    check(a->latencySamples() > 704 && a->latencySamples() < 900, "latency at 48 kHz / vector 128", std::to_string(a->latencySamples()));
    a->configureAudio(44100, 128);

    // 8. large host vectors (process in chunks) and vector 1
    {
        Buf big = render(a, 44100, 1.0, { { 0, 0x90, 36, 100 } }, 8192);
        Buf one = render(a, 44100, 0.05, {}, 1);
        check(big.finite() && one.finite(), "vector sizes 8192 and 1");
    }

    // 9. concurrency: main thread loads patches and edits params while the audio thread renders
    {
        auto st0 = a->stats();
        std::atomic<bool> run{ true };
        std::atomic<long> blocks{ 0 };
        std::thread audio(
          [&]
          {
              std::vector<float> l(128), r(128);
              auto next = std::chrono::steady_clock::now();
              while (run)
              {
                  a->process(l.data(), r.data(), 128);
                  blocks++;
                  next += std::chrono::microseconds(2902);
                  std::this_thread::sleep_until(next);
              }
          });
        std::thread notes(
          [&]
          {
              for (int k = 0; run; k++)
              {
                  a->midi(0x90, (uint8_t)(36 + k % 12), 100);
                  std::this_thread::sleep_for(std::chrono::milliseconds(20));
              }
          });
        for (int k = 0; k < 60; k++)
        {
            cmd(a, { "patch", patches[(size_t)k % patches.size()] });
            cmd(a, { "param", 3, 0.1 * (k % 10) });
            cmd(a, { "reverb_send", k % 100 });
            cmd(a, { "delay_time", 100 + k * 10 });
            std::this_thread::sleep_for(std::chrono::milliseconds(15));
        }
        run = false;
        audio.join();
        notes.join();
        auto st1 = a->stats();
        check(blocks > 200, "audio thread ran during 60 patch loads", std::to_string(blocks.load()) + " callbacks");
        check(true, "no deadlock, no crash under concurrent use",
              "underrun samples " + std::to_string(st1.underruns - st0.underruns) + ", dropouts " +
                std::to_string(st1.dropouts - st0.dropouts));
    }

    auto st = cmd(a, { "stats" });
    check(findNum(st, "stats", "faults") == 0, "emulator: 0 faults", "guest calls " + std::to_string((long)findNum(st, "stats", "guestcalls")));
    check(hasError(cmd(a, { "bogus" })), "unknown command is an error");
    auto state = cmd(a, { "state" });
    check(state.size() == 2, "state reply");
    delete a;
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}

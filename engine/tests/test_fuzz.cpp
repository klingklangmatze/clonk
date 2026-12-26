// percsynth~ robustness test: random patches, parameter values (inside the metadata ranges), notes,
// FX settings and host vector sizes, deterministic seed. Reports emulator faults / watchdog stops.
// Usage: test_fuzz <resources> [seconds of audio, default 120] [seed]
#include "PercEngine.hpp"
#include "PsynEmu.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <string>
#include <vector>

using namespace percsynth;

int main(int argc, char** argv)
{
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (argc < 2)
        return 2;
    const double seconds = argc > 2 ? std::atof(argv[2]) : 120.0;
    std::mt19937 rng(argc > 3 ? (unsigned)std::atoi(argv[3]) : 12345u);
    std::string err;
    if (!startHost({ argv[1], "" }, err))
    {
        std::printf("FAIL start %s\n", err.c_str());
        return 1;
    }
    Instance* in = Instance::create(err);
    std::vector<Message> out;
    in->command({ "patches" }, out);
    std::vector<std::string> patches;
    for (size_t i = 1; i < out[0].size(); i++)
        patches.push_back(out[0][i].s);
    struct P
    {
        int id;
        double lo, hi;
        bool isEnum;
    };
    std::vector<P> params;
    out.clear();
    in->command({ "params" }, out);
    for (auto& m : out)
        if (m.size() > 7 && m[0].s == "param")
            params.push_back({ (int)m[1].i, m[3].num(), m[4].num(), m[7].i != 0 });

    auto uni = [&](double a, double b) { return std::uniform_real_distribution<double>(a, b)(rng); };
    auto pick = [&](int n) { return (int)(rng() % (unsigned)n); };
    std::vector<float> l(4096), r(4096);
    double rendered = 0, peak = 0;
    long nonFinite = 0, ops = 0;
    const auto t0 = std::chrono::steady_clock::now();
    while (rendered < seconds)
    {
        out.clear();
        switch (pick(10))
        {
            case 0: in->command({ "patch", patches[(size_t)pick((int)patches.size())] }, out); break;
            case 1:
            case 2:
            {
                const P& p = params[(size_t)pick((int)params.size())];
                double v = p.isEnum ? std::round(uni(p.lo, p.hi)) : uni(p.lo, p.hi);
                in->command({ "param", p.id, v }, out);
                break;
            }
            case 3: in->command({ "macro", 1 + pick(6), uni(0, 100) }, out); break;
            case 4: in->command({ pick(2) ? "reverb_send" : "delay_send", pick(101) }, out); break;
            case 5:
            {
                static const char* fx[] = { "reverb_size", "reverb_damp", "reverb_predelay", "reverb_diffusion" };
                in->command({ fx[pick(4)], uni(0, 1) }, out);
                break;
            }
            case 6:
            {
                static const char* fx[] = { "delay_feedback", "delay_time", "delay_pingpong", "delay_sync", "delay_rate", "delay_filter" };
                static const double hi[] = { 99, 3500, 1, 1, 18, 20000 };
                int k = pick(6);
                in->command({ fx[k], std::round(uni(0, hi[k])) }, out);
                break;
            }
            case 7: in->command({ "tempo", uni(40, 240) }, out); break;
            default: break;
        }
        ops++;
        for (int k = 0, n = 1 + pick(6); k < n; k++)
            in->midi((uint8_t)(pick(4) ? 0x90 : 0x80), (uint8_t)(24 + pick(73)), (uint8_t)(1 + pick(127)));
        if (pick(20) == 0)
            in->midi(0xE0, (uint8_t)pick(128), (uint8_t)pick(128));
        if (pick(20) == 0)
            in->midi(0xB0, (uint8_t)(1 + pick(100)), (uint8_t)pick(128));
        const int vec = (int[]){ 32, 64, 128, 256, 512, 1000, 4096 }[pick(7)];
        const int blocks = 1 + pick(40);
        for (int b = 0; b < blocks; b++)
        {
            in->process(l.data(), r.data(), vec);
            for (int i = 0; i < vec; i++)
            {
                if (!std::isfinite(l[i]) || !std::isfinite(r[i]))
                    nonFinite++;
                peak = std::max<double>(peak, std::max(std::fabs(l[i]), std::fabs(r[i])));
            }
            rendered += vec / 44100.0;
        }
    }
    const double wall = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    auto st = psynemu::stats();
    std::printf("%.0f s audio in %.1f s (%.1fx real time), %ld operations, peak %.3f, non-finite %ld, guest calls %llu, faults %llu%s%s\n",
                rendered, wall, rendered / wall, ops, peak, nonFinite, (unsigned long long)st.guestCalls,
                (unsigned long long)st.faults, st.faults ? ", last: " : "", st.faults ? psynemu::lastError() : "");
    const bool ok = nonFinite == 0 && st.faults == 0 && peak <= 1.0;
    std::printf("%s fuzz\n", ok ? "PASS" : "FAIL");
    delete in;
    return ok ? 0 : 1;
}

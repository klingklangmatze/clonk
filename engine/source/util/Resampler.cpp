// Band-limited windowed-sinc resampler (Kaiser beta 9, interpolated polyphase table).
// Same implementation as trackerfx~ (TrackerFX_M1_Handoff), measured flat to < 0.001 dB 20 Hz-18 kHz.
#include "Resampler.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <mutex>

namespace percsynth
{
namespace
{
double besselI0(double x)
{
    double sum = 1, term = 1;
    for (int k = 1; k < 50; k++)
    {
        term *= (x / (2 * k)) * (x / (2 * k));
        sum += term;
        if (term < 1e-12 * sum)
            break;
    }
    return sum;
}

} // namespace

// ------------------------------------------------------------------ Resampler
void Resampler::configure(double inRate, double outRate)
{
    step = inRate / outRate;
    const double ratio = std::min(1.0, outRate / inRate);
    const double cutoff = ratio * 0.97;                     // fraction of input Nyquist
    half = std::min(64, (int)std::ceil(24.0 / ratio));       // keep the transition band fixed
    static std::mutex m;                                     // tables are shared between instances
    static std::map<std::pair<long, long>, std::shared_ptr<const std::vector<float>>> cache;
    std::lock_guard<std::mutex> l(m);
    auto key = std::make_pair(std::lround(inRate * 100), std::lround(outRate * 100));
    auto it = cache.find(key);
    if (it != cache.end())
    {
        table = it->second;
        reset();
        return;
    }
    const double beta = 9.0;
    const double i0b = besselI0(beta);
    auto t = std::make_shared<std::vector<float>>((size_t)(kPhases + 1) * 2 * half, 0.0f);
    for (int p = 0; p <= kPhases; p++)
    {
        const double frac = (double)p / kPhases;
        double sum = 0;
        std::vector<double> h(2 * half);
        for (int jj = 0; jj < 2 * half; jj++)
        {
            const int j = jj - half + 1;
            const double tau = j - frac; // distance of tap j from the read position
            const double x = std::abs(tau) / half;
            const double w = x < 1.0 ? besselI0(beta * std::sqrt(1 - x * x)) / i0b : 0.0;
            const double a = M_PI * cutoff * tau;
            const double s = tau == 0 ? 1.0 : std::sin(a) / a;
            h[jj] = cutoff * s * w;
            sum += h[jj];
        }
        for (int jj = 0; jj < 2 * half; jj++) // unity DC gain for every phase
            (*t)[(size_t)p * 2 * half + jj] = (float)(h[jj] / sum);
    }
    table = t;
    cache[key] = t;
    reset();
}

void Resampler::reset()
{
    std::memset(hist, 0, sizeof hist);
    histPos = 0;
    // 2*kHalf zeros of history, read position kHalf samples behind the newest needed tap
    for (int i = 0; i < 2 * half; i++)
        push(0.0f);
    available = 2 * half;
    t = 0.0;
}

void Resampler::push(float x)
{
    hist[histPos] = x;
    hist[histPos + 4096] = x;
    histPos = (histPos + 1) & 4095;
    available++;
}

bool Resampler::canPull() const
{
    // taps needed: floor(t) .. floor(t) + 2*kHalf - 1, counted from the oldest retained sample
    return (long)std::floor(t) + 2 * half <= available;
}

float Resampler::pull()
{
    const long base = (long)std::floor(t);
    const double frac = t - base;
    const double pp = frac * kPhases;
    const int p = (int)pp;
    const float mix = (float)(pp - p);
    const float* h0 = &(*table)[(size_t)p * 2 * half];
    const float* h1 = h0 + 2 * half;
    // oldest retained sample sits at histPos - available
    const int start = (histPos - (int)available + (int)base) & 4095;
    const float* x = &hist[start];
    float acc = 0.0f;
    for (int jj = 0; jj < 2 * half; jj++)
        acc += x[jj] * (h0[jj] + mix * (h1[jj] - h0[jj]));
    t += step;
    // drop input that is no longer needed
    const long drop = (long)std::floor(t);
    if (drop > 0)
    {
        t -= drop;
        available -= drop;
    }
    return acc;
}

} // namespace percsynth

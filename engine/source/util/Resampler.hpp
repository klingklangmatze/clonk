#pragma once
#include <memory>
#include <vector>

namespace percsynth
{
class Resampler
{
  public:
    void configure(double inRate, double outRate); // main thread
    void reset();
    void push(float x);
    bool canPull() const;
    float pull();
    int halfTaps() const { return half; }

  private:
    static constexpr int kPhases = 512;
    std::shared_ptr<const std::vector<float>> table; // (kPhases + 1) * 2 * half, shared per rate pair
    int half = 24;
    float hist[2 * 4096]{};
    int histPos = 0;        // write position (ring of 4096, mirrored)
    double step = 1.0;      // input samples per output sample
    double t = 0.0;         // read time relative to the oldest needed input
    long available = 0;     // input samples pushed and not yet discarded
};

} // namespace percsynth

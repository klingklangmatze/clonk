// percsynth~ engine: the Polyend Tracker CE PERC synth (unmodified PERC.psyn, run by PsynEmu on
// Unicorn) inside the original PolySynth host, with the Tracker's per-part output stage and its
// two master effects (Polyverb reverb, short delay) from the original Tracker CE sources.
//
// No Max dependency: the Max wrapper (source/max/percsynth_max.cpp) and the Linux tests use it.
#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace percsynth
{
const char* version();

struct Atom
{
    enum class Type
    {
        kInt,
        kFloat,
        kSym
    } type = Type::kInt;
    long i = 0;
    double f = 0;
    std::string s;
    Atom() = default;
    Atom(int v) : type(Type::kInt), i(v), f(v) {}
    Atom(long v) : type(Type::kInt), i(v), f((double)v) {}
    Atom(double v) : type(Type::kFloat), i((long)v), f(v) {}
    Atom(const char* v) : type(Type::kSym), s(v) {}
    Atom(std::string v) : type(Type::kSym), s(std::move(v)) {}
    bool isNum() const { return type != Type::kSym; }
    double num() const { return type == Type::kInt ? (double)i : f; }
};
using Message = std::vector<Atom>;

struct HostConfig
{
    std::string resourceDir; // contains Synths/PERC.psyn and Patches/PERC/*.patch
    std::string userDir;     // Patches the user saves (created if missing); may be empty
};

// Process-wide start (main thread). Every percsynth~ object shares one PolySynth host (the psyn RAM
// pool and the emulator are process-wide, as on the Tracker). Repeated calls return the first result.
bool startHost(const HostConfig& config, std::string& error);
bool hostStarted();

class Instance
{
  public:
    static constexpr int kOuts = 2;
    static constexpr double kEngineRate = 44100.0;
    static constexpr int kBlock = 128;

    // Claims one of the kMaxSlots slots (one Tracker synth part with its own reverb and delay each).
    static Instance* create(std::string& error);
    ~Instance();
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;

    int slot() const;

    // main thread, while this object's DSP is not running (host rate, largest host vector)
    void configureAudio(double hostRate, int maxVector = 512);
    // total latency at the host rate: ring fill target + half an engine block + resampler delay
    int latencySamples() const;

    // audio thread: copies n samples from the instance's ring (no locks, no emulator work)
    void process(float* outL, float* outR, int n);
    void process(double* outL, double* outR, int n);

    // any non-audio thread (Max main or scheduler thread): stamped and applied by the engine thread
    // in the block that plays `latencySamples()` after the call (constant latency)
    void midi(uint8_t status, uint8_t data1, uint8_t data2);
    // same, but through the note router (key map, voice / kit mode, modulation: route_* and hit* commands)
    void routedMidi(uint8_t status, uint8_t data1, uint8_t data2);
    // the host's sample counter now (plugsync~); lines up the block grids of all objects
    void hostSync(int64_t samples);
    static void setHostTempo(double bpm); // audio or main thread (atomic)

    // main thread: commands of docs/PROTOCOL.md, run on the engine thread; replies go to `out`
    void command(const Message& msg, std::vector<Message>& out);
    void idle(); // kept for the Max clock; the engine thread does the periodic work

    struct Stats
    {
        long blocks = 0;
        long underruns = 0; // host samples output as (faded) silence because the ring was empty
        long dropouts = 0;  // number of such interruptions
        long eventsDropped = 0;
        long callbacks = 0;
        long patchChanges = 0;
        double callbackAvgUs = 0, callbackMaxUs = 0; // audio callback time
        double renderAvgUs = 0, renderMaxUs = 0;     // engine thread time per 128-sample block
        double patchChangeMaxUs = 0;                 // longest patch change (part of a block)
        int minFill = -1;                            // smallest ring fill seen by the audio callback
    };
    Stats stats() const;
    void resetPeakStats();
    // waits until the engine thread has filled the ring to its target (offline rendering, tests)
    bool waitFilled(int timeoutMs = 2000) const;

    struct Impl;

  private:
    Instance() = default;
    std::shared_ptr<Impl> sp; // jobs on the engine thread keep the state alive
    Impl* p = nullptr;
};

} // namespace percsynth

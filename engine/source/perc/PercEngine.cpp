// percsynth~ engine, see PercEngine.hpp and docs/PROTOCOL.md.
//
// Signal path per slot (identical to one synth part of the Tracker CE firmware,
// core/AudioEngine/mtAudioEngine.cpp connectSynthToMixer + core/AudioEngine/MixerAndFxs.cpp):
//
//   PolySynth (original synth_PolySynth.cpp, part 0 = PERC)
//     post-fader L/R --> panning amplifiers L/R ------------------------> out mixer L/R input 0 (dry)
//     send 1 --> pre-delay mixer (send gain) --> AudioEffectShortDelay --> out mixer L/R input 1
//     send 2 --> pre-reverb mixer (send gain) --> AudioEffectPolyverb ---> out mixer L/R input 2
//   out mixer L/R (unity gains, project default saturation kSoftClip) --> object outlets
//
// Gains follow mtAudioEngine.cpp (setSynthPanning, setSynthGain, setSynthDelaySend,
// setSynthReverbSend in the default post-fader send mode) and the project defaults of
// core/FileManager/fileManagerProject.cpp. The DSP classes are the original sources, unchanged.
#include "PercEngine.hpp"
#include "PolyverbSlot.hpp"
#include "PsynEmu.h"
#include "Resampler.hpp"

#include "AudioStream.h"
#include "Synth.h" // shim: the Tracker Synth members PolySynth reads
#include "amplifier.h"
#include "ampLogarythmicValues.h"
#include "effect_shortDelay.h"
#include "mixer.h"
#include "mtSequencer.h" // shim
#include "mtStructs.h"
#include "synth_PolySynth.h"

#include "PolySynth/FileSystem.h"
#include "PolySynth/Grid.h"
#include "PolySynth/GridMapper.h"
#include "PolySynth/GridMapperStore.h"
#include "PolySynth/MidiSink.h"
#include "PolySynth/Mixer.h"
#include "PolySynth/PatchPool.h"
#include "PolySynth/Sequencer.h"
#include "PolySynth/Instrument.h"
#include "PolySynth/MidiSource.h"
#include "PolySynth/Patch.h"
#include "PolySynth/PatchStore.h"
#include "PolySynth/SampleStore.h"
#include "PolySynth/Synth.h"
#include "PolySynth/sdk/SynthVoiceSDK.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cerrno>
#include <chrono>
#include <condition_variable>
#include <map>
#include <deque>
#include <functional>
#include <thread>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <dirent.h>
#include <memory>
#include <mutex>
#include <sys/stat.h>
#include <pthread.h>
#include <sched.h>
#ifdef __APPLE__
#include <mach/mach.h>
#include <mach/mach_time.h>
#include <mach/thread_policy.h>
#include <pthread/qos.h>
#endif
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <avrt.h>
#include <direct.h>
#include <timeapi.h>
#define PERC_MKDIR(path) _mkdir(path)
// Objects with process lifetime: at process exit Windows has already killed the engine thread, possibly
// while it held a lock; running destructors would then hang the host. They are never destroyed there.
#define PERC_IMMORTAL(type, name) type& name = *new type
#else
#define PERC_MKDIR(path) mkdir(path, 0755)
#define PERC_IMMORTAL(type, name) type name
#endif
#include "EmbeddedFiles.hpp"

#ifndef PERCSYNTH_VERSION
#define PERCSYNTH_VERSION "1.0.0"
#endif

// ---------------------------------------------------------------------------------------------
// Firmware platform hooks (process-wide, as on the Tracker)
// ---------------------------------------------------------------------------------------------
namespace
{
// DISABLE_AUDIO_INTERRUPTS / AudioCS. Only the engine thread (and the host start) run firmware code.
PERC_IMMORTAL(std::recursive_mutex, g_cs);

// psyn arena (guest RAM of the emulator): the Tracker's 6 MB would hold 8 PERC instruments next to the
// 4 MB sample pool; percsynth~ keeps 16 instruments
constexpr size_t kPsynPoolSize = 12u * 1024u * 1024u;
alignas(64) uint8_t g_psynPool[kPsynPoolSize];
size_t g_psynPoolOffset = 0;

std::atomic<float> g_tempo{ 120.0f };
} // namespace

void disableAudioInterrupt()
{
    g_cs.lock();
}
void enableAudioInterrupt()
{
    g_cs.unlock();
}

extern "C" bool ce_desktop_psyn_pool(void** base, size_t* size)
{
    *base = g_psynPool;
    *size = sizeof(g_psynPool);
    return true;
}

PercTempoSource sequencer;
float PercTempoSource::getCurrentTempo() const
{
    return g_tempo.load(std::memory_order_relaxed);
}

// effect_shortDelay.cpp names this buffer in begin(); percsynth~ never calls begin() (each slot
// gives its delay its own buffer with setBuffer()), so the symbol only has to exist.
int16_t externalRamDelayBuff[1];

namespace percsynth
{
const char* version()
{
    return PERCSYNTH_VERSION;
}

namespace
{
// ---------------------------------------------------------------------------------------------
// polysynth::FileSystem over POSIX files (the firmware's FileSystemAdapter, without the SD layer)
// ---------------------------------------------------------------------------------------------
class PosixFileSystem final : public polysynth::FileSystem
{
  public:
    explicit PosixFileSystem(std::string prefix) : prefix(std::move(prefix)) {}

    std::vector<std::string_view> listFiles(const std::string& path,
                                            std::function<bool(const std::string& name)> matcher,
                                            tiny_optional<int> maxFiles) override
    {
        names.clear();
        if (DIR* d = opendir((prefix + path).c_str()))
        {
            while (dirent* e = readdir(d))
            {
                std::string n = e->d_name;
                if (n.empty() || n[0] == '.')
                    continue;
                struct stat st{};
                if (stat((prefix + path + (path.empty() || path.back() == '/' ? "" : "/") + n).c_str(), &st) != 0 ||
                    !S_ISREG(st.st_mode))
                    continue;
                if (matcher && !matcher(n))
                    continue;
                names.push_back(std::move(n));
                if (names.size() >= (size_t)kMaxFilesListLength)
                    break;
            }
            closedir(d);
        }
        std::sort(names.begin(), names.end());
        if (maxFiles && (int)names.size() > *maxFiles)
            names.resize(*maxFiles);
        std::vector<std::string_view> out;
        for (auto& n : names)
            out.emplace_back(n);
        return out;
    }

    std::optional<FileHandle> open(const std::string& path, OpenOptions options) override
    {
        const bool write = (static_cast<int>(options) & static_cast<int>(OpenOptions::kWrite)) != 0;
        const char* mode = write ? "wb" : "rb";
        FILE* f = nullptr;
        if (!path.empty() && path[0] == '/')
            f = std::fopen(path.c_str(), mode);
        if (!f)
            f = std::fopen((prefix + path).c_str(), mode);
        if (!f)
            return std::nullopt;
        return std::optional<FileHandle>(f);
    }
    void close(FileHandle file) override { std::fclose((FILE*)file); }
    bool write(FileHandle file, std::span<const uint8_t> data) override
    {
        return std::fwrite(data.data(), 1, data.size(), (FILE*)file) == data.size();
    }
    int32_t read(FileHandle file, std::span<uint8_t> buf) override
    {
        return (int32_t)std::fread(buf.data(), 1, buf.size(), (FILE*)file);
    }
    bool seek(FileHandle file, int offset) override { return std::fseek((FILE*)file, offset, SEEK_CUR) == 0; }
    void createFolder(const std::string& path) override { PERC_MKDIR((prefix + path).c_str()); }

  private:
    std::string prefix;
    std::vector<std::string> names;
};

// ---------------------------------------------------------------------------------------------
// The same, read-only, over files built into the binary (Windows: an external is a single file there)
// ---------------------------------------------------------------------------------------------
class EmbeddedFileSystem final : public polysynth::FileSystem
{
  public:
    explicit EmbeddedFileSystem(std::string prefix) : prefix(std::move(prefix)) {}
    static bool available() { return embeddedFileCount() > 0; }

    std::vector<std::string_view> listFiles(const std::string& path,
                                            std::function<bool(const std::string& name)> matcher,
                                            tiny_optional<int> maxFiles) override
    {
        std::string dir = clean(prefix + path);
        if (!dir.empty() && dir.back() != '/')
            dir += '/';
        std::vector<std::string_view> out;
        for (size_t i = 0; i < embeddedFileCount(); i++) // sorted by name
        {
            const std::string_view n = embeddedFiles()[i].name;
            if (n.size() <= dir.size() || n.substr(0, dir.size()) != dir)
                continue;
            const auto rest = n.substr(dir.size());
            if (rest.find('/') != std::string_view::npos || (matcher && !matcher(std::string(rest))))
                continue;
            out.push_back(rest);
            if (out.size() >= (size_t)kMaxFilesListLength || (maxFiles && (int)out.size() >= *maxFiles))
                break;
        }
        return out;
    }
    std::optional<FileHandle> open(const std::string& path, OpenOptions options) override
    {
        if ((static_cast<int>(options) & static_cast<int>(OpenOptions::kWrite)) != 0)
            return std::nullopt;
        const std::string full = clean(prefix + path);
        for (size_t i = 0; i < embeddedFileCount(); i++)
            if (full == embeddedFiles()[i].name)
                return std::optional<FileHandle>(new Cursor{ &embeddedFiles()[i], 0 });
        return std::nullopt;
    }
    void close(FileHandle file) override { delete (Cursor*)file; }
    bool write(FileHandle, std::span<const uint8_t>) override { return false; }
    int32_t read(FileHandle file, std::span<uint8_t> buf) override
    {
        auto* c = (Cursor*)file;
        const size_t n = std::min(buf.size(), c->file->size - c->pos);
        std::memcpy(buf.data(), c->file->data + c->pos, n);
        c->pos += n;
        return (int32_t)n;
    }
    bool seek(FileHandle file, int offset) override
    {
        auto* c = (Cursor*)file;
        const int64_t to = (int64_t)c->pos + offset;
        if (to < 0 || to > (int64_t)c->file->size)
            return false;
        c->pos = (size_t)to;
        return true;
    }
    void createFolder(const std::string&) override {}

  private:
    struct Cursor
    {
        const EmbeddedFile* file;
        size_t pos;
    };
    static std::string clean(const std::string& p)
    {
        std::string o;
        for (char c : p)
        {
            c = c == '\\' ? '/' : c;
            if (c != '/' || (!o.empty() && o.back() != '/'))
                o += c;
        }
        return o;
    }
    std::string prefix;
};

// ---------------------------------------------------------------------------------------------
// MIDI source: the firmware's MidiAdapter without the Tracker MIDI interface. Events are
// dispatched on the audio thread, before the block is rendered, with the audio lock held.
// ---------------------------------------------------------------------------------------------
class PercMidi final : public polysynth::MidiSource
{
  public:
    PercMidi() : polysynth::MidiSource(Type::kInternalKeyboard) {}
    void subscribeMidiEvents(int, std::weak_ptr<MidiEventCallback> cb) override { callbacks.push_back(std::move(cb)); }
    void send(const polysynth::MidiEvent& ev)
    {
        for (auto& c : callbacks)
            if (auto f = c.lock())
                (*f)(ev, 0);
    }

  private:
    std::vector<std::weak_ptr<MidiEventCallback>> callbacks;
};

// The original PolySynth::update() renders "instrument partIdx" (0..2) of trackerSynth->synth. Each
// slot gets this view of the shared PolySynth host in which part 0 is the slot's own instrument.
class SlotSynthView final : public polysynth::Synth
{
  public:
    SlotSynthView(std::shared_ptr<polysynth::Synth> host, int instrumentId) : host(std::move(host)), id(instrumentId) {}
    std::unique_ptr<polysynth::PatchStore> createPatchStore(FileSystemId fs, bool f) override { return host->createPatchStore(fs, f); }
    std::unique_ptr<polysynth::PatchPool> createPatchPool(std::shared_ptr<polysynth::PatchStore> st, int n,
                                                          std::function<tiny::optional<int>(const std::string&)> m) override
    {
        return host->createPatchPool(std::move(st), n, std::move(m));
    }
    std::shared_ptr<polysynth::Instrument> createInstrument(int i) override { return host->createInstrument(i); }
    std::unique_ptr<polysynth::Mixer> createMixer(int c, int s) override { return host->createMixer(c, s); }
    std::unique_ptr<polysynth::Grid> createGrid() override { return host->createGrid(); }
    std::unique_ptr<polysynth::GridMapperStore> createGridMapperStore(FileSystemId fs) override { return host->createGridMapperStore(fs); }
    std::unique_ptr<polysynth::GridMapper> createGridMapper() override { return host->createGridMapper(); }
    std::unique_ptr<polysynth::SampleStore> createSampleStore(FileSystemId fs) override { return host->createSampleStore(fs); }
    std::shared_ptr<polysynth::Sequencer> createSequencer() override { return host->createSequencer(); }
    void addMidiSource(const std::string& n, std::shared_ptr<polysynth::MidiSource> s) override { host->addMidiSource(n, std::move(s)); }
    void addMidiSink(const std::string& n, std::unique_ptr<polysynth::MidiSink> s) override { host->addMidiSink(n, std::move(s)); }
    void addFileSystem(FileSystemId fs, std::unique_ptr<polysynth::FileSystem> f) override { host->addFileSystem(fs, std::move(f)); }
    void initSamplePool(size_t n, std::shared_ptr<polysynth::SampleStore> s) override { host->initSamplePool(n, std::move(s)); }
    std::string getInstrumentName(int t) override { return host->getInstrumentName(t); }
    std::vector<std::string_view> getInstrumentTypeNames() override { return host->getInstrumentTypeNames(); }
    std::vector<int> getInstrumentTypeIds() override { return host->getInstrumentTypeIds(); }
    PluginRescanResult rescanPlugins() override { return host->rescanPlugins(); }
    bool finishPluginReload(int t) override { return host->finishPluginReload(t); }
    bool supportsRandomizePatch(int t) override { return host->supportsRandomizePatch(t); }
    bool randomizePatch(int t, polysynth::Patch& p, uint32_t seed) override { return host->randomizePatch(t, p, seed); }
    void setup(std::span<std::shared_ptr<polysynth::Instrument>> i, std::span<std::shared_ptr<polysynth::Instrument>> e,
               std::shared_ptr<polysynth::Mixer> m, polysynth::TempoProvider t) override
    {
        host->setup(i, e, std::move(m), std::move(t));
    }
    void disconnectInstrument(int i) override { host->disconnectInstrument(map(i)); }
    void renderAudioBuffer(polysynth::AudioBufferStereoRef b) override { host->renderAudioBuffer(b); }
    void renderAudioBuffer(polysynth::AudioBufferStereoRef main, std::span<polysynth::AudioBufferRef> aux, int i) override
    {
        host->renderAudioBuffer(main, aux, map(i));
    }
    bool isInstrumentIdle(int i) const override { return host->isInstrumentIdle(map(i)); }
    bool prepareSilentInstrument(int i) override { return host->prepareSilentInstrument(map(i)); }
    void updateAudio() override { host->updateAudio(); }
    void updateMain() override { host->updateMain(); }

  private:
    // part 0 -> the slot's instrument; parts 1/2 have 0 voices and are never rendered
    int map(int part) const { return part == 0 ? id : -1; }
    std::shared_ptr<polysynth::Synth> host;
    int id;
};

// Collects the two out mixers (AudioStream inputs 0 = L, 1 = R) as float.
class Sink final : public AudioStream
{
  public:
    Sink() : AudioStream(2, queue) {}
    void update() override
    {
        for (int ch = 0; ch < 2; ch++)
        {
            audio_block_t* b = receiveReadOnly(ch);
            if (b)
            {
                for (int i = 0; i < AUDIO_BLOCK_SAMPLES; i++)
                    out[ch][i] = b->data[i] * (1.0f / 32768.0f);
                release(b);
            }
            else
                std::fill(std::begin(out[ch]), std::end(out[ch]), 0.0f);
        }
    }
    float out[2][AUDIO_BLOCK_SAMPLES]{};

  private:
    audio_block_t* queue[2];
};

constexpr int kPreFxInputs = 2 * 1 + 2 * 8 + kSynthParts; // MixerAndFxs<8>::kSendsInputsCount
constexpr int kPreFxSynthInput = 2 * 1 + 2 * 8;             // mtAudioEngine.cpp: 2 + 2 * kVoices + synthIdx
constexpr int kOutMixInputs = 1 + 1 + 2;                    // MixerAndFxs<8>::kTrackAndSendsMixerInputs
enum OutMixInput { kDryMixChannel, kDelayChannel, kReverbChannel };

// One Tracker synth part with its own copies of the two master effects.
struct Slot
{
    int index = 0;
    ::Synth part;              // shim: part 0 real, parts 1/2 idle (0 voices)
    PolySynth poly;            // original
    AudioAmplifier pan[2];     // original
    // original mixers with the firmware sizes (MixerAndFxs.h): pre-FX 21 inputs (synth part 0 at
    // input 18 = 2 + 2 * kVoices), tracks-and-sends 4 inputs (dry 0, delay 1, reverb 2, line in 3)
    AudioMixer<kPreFxInputs> preDelay;
    AudioMixer<kPreFxInputs> preReverb;
    AudioEffectShortDelay delay; // original
    PolyverbSlot* reverb = nullptr; // original (one translation unit per slot)
    AudioMixer<kOutMixInputs> outMix[2];
    Sink sink;
    std::vector<int16_t> delayMemory;
    std::vector<std::unique_ptr<AudioConnection>> connections;
};

struct Host
{
    bool started = false;
    std::string error;
    std::shared_ptr<polysynth::Synth> synth;
    std::unique_ptr<polysynth::PatchStore> patchStore;
    std::unique_ptr<polysynth::PatchStore> userStore;
    std::shared_ptr<polysynth::SampleStore> sampleStore;
    std::shared_ptr<PercMidi> midi;
    int typeId = -1;
    std::string typeName;
    std::array<std::shared_ptr<polysynth::Instrument>, kMaxSlots> instruments;
    std::shared_ptr<polysynth::Instrument> idleInstrument;
    std::array<Slot*, kMaxSlots> slots{};
    std::array<bool, kMaxSlots> used{};
    std::string userDir;
};
PERC_IMMORTAL(Host, g_host);
PERC_IMMORTAL(std::mutex, g_hostMutex); // main thread: start, slot claim / release

constexpr int kAudioBlocks = 96;
DMAMEM audio_block_t g_blocks[kAudioBlocks];

bool startHostLocked(const HostConfig& cfg, std::string& err)
{
    Host& h = g_host;
    std::string res = cfg.resourceDir;
    if (!res.empty() && res.back() != '/')
        res += '/';
    const bool embedded = cfg.resourceDir.empty() && EmbeddedFileSystem::available();
    if (embedded)
        res.clear();
    auto files = [&](const std::string& dir) -> std::unique_ptr<polysynth::FileSystem>
    {
        if (embedded)
            return std::make_unique<EmbeddedFileSystem>(dir);
        return std::make_unique<PosixFileSystem>(res + dir);
    };
    struct stat st{};
    if (!embedded && stat((res + "Synths/PERC.psyn").c_str(), &st) != 0)
    {
        err = "PERC.psyn not found in " + res + "Synths/";
        return false;
    }
    AudioStream::initialize_memory(g_blocks, kAudioBlocks);

    g_psynPoolOffset = 0;
    h.synth = polysynth::Synth::createSynth(
      [](size_t size) -> void*
      {
          // same arena as core/synth/Synth.cpp: the psyn plugins address this memory in the emulator
          std::size_t aligned = (size + 31u) & ~31u;
          if (g_psynPoolOffset + aligned > sizeof(g_psynPool))
              return nullptr;
          void* p = &g_psynPool[g_psynPoolOffset];
          g_psynPoolOffset += aligned;
          return p;
      });
    if (!h.synth)
    {
        err = "PolySynth host could not be created";
        return false;
    }
    h.userDir = cfg.userDir;
    if (!h.userDir.empty())
    {
        if (h.userDir.back() != '/')
            h.userDir += '/';
        PERC_MKDIR(h.userDir.c_str());
    }
    using FsId = polysynth::Synth::FileSystemId;
    h.synth->addFileSystem(FsId::kSynths, files("Synths/"));
    h.synth->addFileSystem(FsId::kPatches, files("Patches/"));
    h.synth->addFileSystem(FsId::kSamples, files("Samples/"));
    h.synth->addFileSystem(FsId::kWorkspace,
                           h.userDir.empty() ? files("Workspace/") : std::make_unique<PosixFileSystem>(h.userDir));
    h.sampleStore = h.synth->createSampleStore(FsId::kSamples);
    h.synth->initSamplePool(4 * 1024 * 1024, h.sampleStore);

    // the synth type with code name PERC (Tracker type id 6); only PERC.psyn is in Synths/
    for (int id : h.synth->getInstrumentTypeIds())
    {
        if (id > 0 && id < (int)polysynth::InstrumentTypeId::kDelay)
        {
            std::string name = h.synth->getInstrumentName(id);
            if (h.typeId < 0 || name == "PERC" || id == 6)
            {
                h.typeId = id;
                h.typeName = name;
            }
        }
    }
    if (h.typeId < 0)
    {
        err = "PERC.psyn could not be loaded";
        return false;
    }
    h.patchStore = h.synth->createPatchStore(FsId::kPatches, true);
    h.userStore = h.synth->createPatchStore(FsId::kWorkspace, false);
    h.midi = std::make_shared<PercMidi>();

    std::vector<std::shared_ptr<polysynth::Instrument>> list;
    for (int i = 0; i < kMaxSlots; i++)
    {
        auto inst = h.synth->createInstrument(i);
        std::shared_ptr<polysynth::Patch> patch = h.patchStore->createPatch(h.typeId);
        if (!inst || !patch)
        {
            err = "PERC instrument could not be created";
            return false;
        }
        inst->assignPatch(patch);
        inst->connect(*h.midi);
        inst->setVoiceCount(0); // a slot gets voices when an object claims it
        inst->setMidiChannel(i);
        h.instruments[i] = inst;
        list.push_back(inst);
    }
    h.synth->setup(list, {}, nullptr, []() -> tiny::optional<float> { return g_tempo.load(); });
    // parts 1 and 2 of every slot: an instrument outside setup() with 0 voices (never rendered)
    h.idleInstrument = h.synth->createInstrument(kMaxSlots);
    if (!h.idleInstrument)
    {
        err = "PERC instrument could not be created";
        return false;
    }
    h.idleInstrument->assignPatch(h.patchStore->createPatch(h.typeId));
    h.idleInstrument->setVoiceCount(0);
    h.started = true;
    return true;
}

Slot* makeSlot(int index)
{
    Slot* s = new Slot; // lives for the process: firmware AudioStreams stay in the global update list
    s->index = index;
    s->reverb = polyverbSlot(index);
    s->delayMemory.assign(3 * MAX_DELAYLINE_LENGTH, 0);
    auto con = [s](AudioStream* a, int out, AudioStream* b, int in)
    { s->connections.emplace_back(new AudioConnection(a, (unsigned char)out, b, (unsigned char)in)); };
    con(&s->poly, 0, &s->pan[0], 0);                         // post fader L (part 0)
    con(&s->poly, PolySynth::kRightChannelOffset, &s->pan[1], 0); // post fader R
    con(&s->poly, PolySynth::kSend1Offset, &s->preDelay, kPreFxSynthInput);  // send 1 -> delay (connectSynthToMixer)
    con(&s->poly, PolySynth::kSend2Offset, &s->preReverb, kPreFxSynthInput); // send 2 -> reverb
    con(&s->preReverb, 0, s->reverb->stream(), 0);            // MixerAndFxs: both reverb inputs
    con(&s->preReverb, 0, s->reverb->stream(), 1);
    con(&s->preDelay, 0, &s->delay, 0);
    for (int ch = 0; ch < 2; ch++)
    {
        con(&s->pan[ch], 0, &s->outMix[ch], kDryMixChannel);
        con(&s->delay, ch, &s->outMix[ch], kDelayChannel);
        con(s->reverb->stream(), ch, &s->outMix[ch], kReverbChannel);
        con(&s->outMix[ch], 0, &s->sink, ch);
        s->outMix[ch].setSaturationType(SaturationType::kSoftClip); // project default saturationType
    }
    s->part.synth = std::make_shared<SlotSynthView>(g_host.synth, index);
    s->part.parts[0].instrument = g_host.instruments[index];
    for (int p = 1; p < kSynthParts; p++)
        s->part.parts[p].instrument = g_host.idleInstrument;
    s->poly.init(&s->part);
    return s;
}

float sendGain(int send, int fxVolume, float volumeDb)
{
    // mtAudioEngine.cpp setSynthDelaySend / setSynthReverbSend, sendsModePostFader
    send = std::clamp(send, 0, 100);
    fxVolume = std::clamp(fxVolume, 0, 100);
    return sendsAmpLogValues[send] * mixAmpLogValues[fxVolume] * polysynth::sdk::dbToAmplitude(volumeDb);
}

struct Event
{
    uint8_t st, d1, d2;
};

} // namespace

void startEngineThread();

bool startHost(const HostConfig& config, std::string& error)
{
    std::lock_guard<std::mutex> lock(g_hostMutex);
    if (g_host.started)
        return true;
    if (!g_host.error.empty())
    {
        error = g_host.error;
        return false;
    }
    std::lock_guard<std::recursive_mutex> cs(g_cs);
    if (!startHostLocked(config, error))
    {
        g_host.error = error.empty() ? "start failed" : error;
        error = g_host.error;
        return false;
    }
    startEngineThread();
    return true;
}

bool hostStarted()
{
    std::lock_guard<std::mutex> lock(g_hostMutex);
    return g_host.started;
}

// ---------------------------------------------------------------------------------------------
// Engine thread. All emulator work runs here: rendering every instance ahead into its ring buffer,
// MIDI events, parameter and patch changes, creation and removal of instances. The audio callbacks
// only copy from the rings (no locks, no emulator), the main thread only posts jobs.
// ---------------------------------------------------------------------------------------------
namespace
{
// The engine thread renders audio ahead of the host's audio threads: it gets the same kind of scheduling
// (macOS: time-constraint policy as used by audio threads, Linux: SCHED_FIFO if permitted).
void setEngineThreadPriority()
{
#ifdef __APPLE__
    pthread_set_qos_class_self_np(QOS_CLASS_USER_INTERACTIVE, 0);
    mach_timebase_info_data_t tb;
    mach_timebase_info(&tb);
    auto ticks = [&](double ms) { return (uint32_t)(ms * 1e6 * tb.denom / tb.numer); };
    thread_time_constraint_policy_data_t pol;
    pol.period = ticks(2.9);
    pol.computation = ticks(1.2);
    pol.constraint = ticks(2.9);
    pol.preemptible = 1;
    thread_policy_set(pthread_mach_thread_np(pthread_self()), THREAD_TIME_CONSTRAINT_POLICY, (thread_policy_t)&pol,
                      THREAD_TIME_CONSTRAINT_POLICY_COUNT);
#elif defined(_WIN32)
    timeBeginPeriod(1); // the waits of this thread need 1 ms resolution
    DWORD task = 0;
    if (!AvSetMmThreadCharacteristicsA("Pro Audio", &task))
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
#elif defined(__linux__)
    sched_param sp{};
    sp.sched_priority = 10;
    pthread_setschedparam(pthread_self(), SCHED_FIFO, &sp);
#endif
}

int64_t nowNs()
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
      .count();
}

class EngineThread
{
  public:
    using Job = std::function<void()>;
    void start()
    {
        std::lock_guard<std::mutex> l(mx);
        if (running)
            return;
        running = true;
        thread = std::thread([this] { loop(); });
    }
    // process exit / unloading of the external: stop before the globals the thread uses go away
    ~EngineThread()
    {
        {
            std::lock_guard<std::mutex> l(mx);
            stopping = true;
        }
        cv.notify_one();
        if (thread.joinable())
            thread.join();
    }
    void post(Job j)
    {
        {
            std::lock_guard<std::mutex> l(mx);
            jobs.push_back(std::move(j));
        }
        cv.notify_one();
    }
    // audio threads: no lock; a missed wake-up costs at most one wait period
    void wake()
    {
        wakeFlag.store(true, std::memory_order_release);
        cv.notify_one();
    }
    bool onThread() const { return std::this_thread::get_id() == id.load(); }
    std::vector<Instance::Impl*> active; // engine thread only

  private:
    void loop();
    // one queued job (commands, patch changes); false if there was none
    bool runOneJob()
    {
        Job j;
        {
            std::lock_guard<std::mutex> l(mx);
            if (jobs.empty())
                return false;
            j = std::move(jobs.front());
            jobs.pop_front();
        }
        j();
        return true;
    }
  public:
    // engine thread: jobs that must run next, in this order (commands deferred by a patch change)
    void postFront(std::vector<Job>&& js)
    {
        std::lock_guard<std::mutex> l(mx);
        for (auto it = js.rbegin(); it != js.rend(); ++it)
            jobs.push_front(std::move(*it));
    }
  private:
    void fillRings();
    std::mutex mx;
    std::condition_variable cv;
    std::deque<Job> jobs;
    std::atomic<bool> wakeFlag{ false };
    std::atomic<std::thread::id> id{};
    std::thread thread;
    bool running = false;
    bool stopping = false;
};
PERC_IMMORTAL(EngineThread, g_engine);

// main thread: runs `fn` on the engine thread and waits for it (fn completes `done` itself, possibly later)
struct Waiter
{
    std::mutex mx;
    std::condition_variable cv;
    bool finished = false;
    std::vector<Message> out;
    void done()
    {
        {
            std::lock_guard<std::mutex> l(mx);
            finished = true;
        }
        cv.notify_all();
    }
    bool wait(int ms)
    {
        std::unique_lock<std::mutex> l(mx);
        return cv.wait_for(l, std::chrono::milliseconds(ms), [this] { return finished; });
    }
};
} // namespace

struct Instance::Impl
{
    Slot* s = nullptr;
    int slot = -1;
    std::shared_ptr<polysynth::Patch> patch;
    std::string patchName = "Init";

    // part settings (core/synth/Synth.h defaults) and project FX values (fileManagerProject.cpp)
    float volumeDb = -9.0f; // Synth::kGainDefault
    float panning = 0.0f;   // Synth::kPanningDefault
    int reverbSend = 0;     // Synth::kSendDefaultValue
    int delaySend = 0;
    int voices = 1;
    int reverbVolume = DEFAULT_REVERB_VOLUME;
    int delayVolume = DEFAULT_DELAY_VOLUME;
    float reverbSize = DEFAULT_REVERB_SIZE;
    float reverbDamp = DEFAULT_REVERB_DAMP;
    float reverbPredelay = DEFAULT_REVERB_PREDELAY;
    float reverbDiffusion = DEFAULT_REVERB_DIFFUSION;
    int delayFeedback = 50;
    int delayTime = 500;
    bool delayPingpong = false;
    bool delaySync = false;
    int delayRate = 0;
    int delayFilter = DELAY_FILTER_FREQ_MAX;
    float lastSyncTempo = 0;

    // gains of the part output stage, smoothed per engine block towards their targets
    struct Gains
    {
        float vol = 0, panL = 0, panR = 0, sendDelay = 0, sendReverb = 0;
    } target, current;
    bool gainsSettled = false;

    // pending patch change (engine thread): faded out, swapped at a block boundary, faded in
    struct PendingPatch
    {
        enum class Kind
        {
            kNone,
            kFactory,
            kUser,
            kInit
        } kind = Kind::kNone;
        std::string name;
    } pending;
    bool alive = true; // engine thread: false once the object is deleted (late jobs do nothing)
    std::atomic<bool> hasPending{ false };
    std::vector<std::function<void()>> deferred; // commands that arrived while a patch change was pending
    int fadeInBlocks = 0;
    bool changeDue = false; // the faded-out block is queued: swap the patch after the current ring round

    // events: Max threads push (mutex), the engine thread takes them when the block they fall into is rendered
    struct Event
    {
        int64_t stamp;
        uint8_t st, d1, d2;
        bool routed;
    };
    std::mutex evMutex;
    std::vector<Event> events;
    std::vector<Event> evWork;

    // output ring: engine thread writes, audio thread reads (single producer, single consumer)
    static constexpr size_t kRing = 1 << 15;
    std::vector<float> ring[2];
    std::atomic<int64_t> writePos{ 0 }, readPos{ 0 };
    std::atomic<int64_t> consumed{ 0 }; // host samples requested by the host so far
    std::atomic<int64_t> deficit{ 0 };  // host samples output as silence (underrun), the engine skips them
    std::atomic<int64_t> lastConsumeNs{ 0 };
    int64_t produced = 0; // engine thread: host samples written
    std::atomic<int> targetFill{ 0 };
    std::atomic<int> latency{ 0 };

    double hostRate = kEngineRate;
    int maxVector = 128;
    int reserveBlocks = 4;
    bool resample = false;
    Resampler rs[2];
    double blockHost = kBlock;

    // audio thread only: fades around underruns
    float lastOut[2] = { 0, 0 };
    int fadeIn = 0;
    bool inUnderrun = false;
    static constexpr int kFade = 64;

    std::atomic<long> stBlocks{ 0 }, stUnderrunSamples{ 0 }, stDropouts{ 0 }, stDropped{ 0 }, stCallbacks{ 0 };
    std::atomic<long> stPatchChanges{ 0 };
    std::atomic<int64_t> stCbNsTotal{ 0 }, stCbNsMax{ 0 }, stRenderNsTotal{ 0 }, stRenderNsMax{ 0 }, stChangeNsMax{ 0 };
    std::atomic<int> stMinFill{ 1 << 30 };

    // ---- engine thread -------------------------------------------------------------------------
    void computeTargets()
    {
        // mtAudioEngine.cpp setSynthPanning / setSynthGain / setSynthDelaySend / setSynthReverbSend
        const float volAmp = polysynth::sdk::dbToAmplitude(volumeDb);
        target.vol = volAmp;
        target.panR = mapClamped<float>(panning, -100.0f, 0.0f, 0.0f, 1.0f);
        target.panL = mapClamped<float>(panning, 0.0f, 100.0f, 1.0f, 0.0f);
        target.sendDelay = sendGain(delaySend, delayVolume, volumeDb);
        target.sendReverb = sendGain(reverbSend, reverbVolume, volumeDb);
        gainsSettled = false;
    }
    void applyGains(bool immediate)
    {
        if (gainsSettled && !immediate)
            return;
        // the gains of the firmware objects are constant per 128-sample block: move them in small linear
        // steps (at most 1.5 % of full scale per block, a full 0 -> 1 change takes about 0.2 s)
        constexpr float kStep = 0.015f;
        auto step = [&](float& c, float t)
        {
            if (immediate || std::fabs(t - c) <= kStep)
                c = t;
            else
                c += t > c ? kStep : -kStep;
            return c == t;
        };
        bool settled = true;
        settled &= step(current.vol, target.vol);
        settled &= step(current.panL, target.panL);
        settled &= step(current.panR, target.panR);
        settled &= step(current.sendDelay, target.sendDelay);
        settled &= step(current.sendReverb, target.sendReverb);
        gainsSettled = settled;
        s->poly.setGain(0, current.vol > 1e-5f ? 20.0f * std::log10(current.vol) : -100.0f);
        s->pan[0].gain(current.panL);
        s->pan[1].gain(current.panR);
        s->preDelay.gain(kPreFxSynthInput, current.sendDelay);
        s->preReverb.gain(kPreFxSynthInput, current.sendReverb);
    }
    void applyReverb()
    {
        s->reverb->setTime(reverbSize);
        s->reverb->setDamp(1.0f - reverbDamp);
        s->reverb->SetPredelayLength(reverbPredelay);
        s->reverb->SetDiffusion(reverbDiffusion);
    }
    void applyDelay()
    {
        // AudioEffectShortDelay::begin() order, with this slot's own delay memory
        s->delay.setPingpongEnable(delayPingpong);
        s->delay.setSyncEnable(delaySync);
        s->delay.setTime(delayTime);
        s->delay.setFeedback(delayFeedback / 100.0);
        s->delay.setRate(delayRate);
        s->delay.setFilterFrequency(delayFilter);
        lastSyncTempo = g_tempo.load();
    }

    void dispatch(uint8_t st, uint8_t d1, uint8_t d2)
    {
        using polysynth::MidiEvent;
        MidiEvent m{};
        m.channel = (uint8_t)slot;
        switch (st & 0xF0)
        {
            case 0x90:
                m.type = d2 ? MidiEvent::Type::kNoteOn : MidiEvent::Type::kNoteOff;
                m.data.note = { d1, d2 };
                break;
            case 0x80:
                m.type = MidiEvent::Type::kNoteOff;
                m.data.note = { d1, d2 };
                break;
            case 0xB0:
                m.type = MidiEvent::Type::kControlChange;
                m.data.controlChange.id = d1;
                m.data.controlChange.value = d2;
                break;
            case 0xE0:
                m.type = MidiEvent::Type::kPitchBendChange;
                m.data.pitchBendChange.value = (int16_t)(((int)d2 << 7 | d1) - 8192);
                break;
            case 0xA0:
                m.type = MidiEvent::Type::kPolyAftertouch;
                m.data.note = { d1, d2 };
                break;
            case 0xD0:
                m.type = MidiEvent::Type::kChannelAftertouch;
                m.data.channelAftertouch.velocity = d1;
                break;
            default: return;
        }
        g_host.midi->send(m);
    }
    void silence()
    {
        dispatch(0xB0, polysynth::MidiEvent::Data::ControlChange::kAllNotesOffCC, 0);
        g_host.instruments[slot]->reset();
    }

    bool audioActive() const { return nowNs() - lastConsumeNs.load(std::memory_order_acquire) < 100'000'000; }
    int64_t fill() const { return writePos.load(std::memory_order_relaxed) - readPos.load(std::memory_order_acquire); }
    bool needsBlock() const { return !changeDue && fill() < targetFill.load(std::memory_order_relaxed); }

    // patch change while the host does not pull audio: the ring still holds audio of the old patch that
    // would play when the host resumes; fade it out so that the switch to the new patch has no step
    void fadeQueuedAudio()
    {
        const int64_t r = readPos.load(std::memory_order_acquire), w = writePos.load(std::memory_order_acquire);
        for (int64_t i = r; i < w; i++)
        {
            const int64_t k = i - r;
            const float g = k < kFade ? 1.0f - (float)(k + 1) / kFade : 0.0f;
            ring[0][(size_t)i & (kRing - 1)] *= g;
            ring[1][(size_t)i & (kRing - 1)] *= g;
        }
        fadeInBlocks = 1;
    }

    // core/synth/Synth.cpp loadPatch order: silence the part, mark it loading, load into its patch
    void performPatchChange()
    {
        const int64_t t0 = nowNs();
        PendingPatch p = std::move(pending);
        pending = {};
        hasPending.store(false, std::memory_order_release);
        std::lock_guard<std::recursive_mutex> cs(g_cs);
        silence();
        auto& part = s->part.parts[0];
        part.loading.store(true, std::memory_order_release);
        if (p.kind == PendingPatch::Kind::kInit)
        {
            std::shared_ptr<polysynth::Patch> fresh = g_host.patchStore->createPatch(g_host.typeId);
            if (fresh)
            {
                g_host.instruments[slot]->assignPatch(fresh);
                patch = fresh;
                part.patch = fresh;
                patchName = "Init";
            }
        }
        else
        {
            auto* store = p.kind == PendingPatch::Kind::kUser ? g_host.userStore.get() : g_host.patchStore.get();
            if (store->loadPatch(p.name, *patch, true))
                patchName = p.name;
        }
        part.loading.store(false, std::memory_order_release);
        g_host.instruments[slot]->setVoiceCount(voices);
        stPatchChanges++;
        const int64_t dt = nowNs() - t0;
        if (dt > stChangeNsMax.load())
            stChangeNsMax.store(dt);
        std::vector<std::function<void()>> later;
        later.swap(deferred);
        g_engine.postFront(std::move(later));
    }

    // ---- note router (1.0.3) ---------------------------------------------------------------------
    // Everything a device has to do per note (key map, monophonic voice, velocity / note modulation, values of
    // the two hi-hats that share parameters) runs here on the engine thread, inside the block the note falls
    // into. Before, a Max "js" object did it: js always runs on Max's low-priority thread, so notes came late.
    struct HitMod
    {
        int kind = 0; // 0 keynote 1 keyfreq 2 level 3 time 4 freq 5 note 6 morph 7 send 8 fxrange 9 range
        double amount = 0;
        bool note = false; // source is the key instead of the velocity
    };
    struct HitOp
    {
        int type = 0; // 0 add, 1 multiply, 2 wave morph
        double a = 0, t = 0;
    };
    struct Hit
    {
        int id = 0;
        double base = 0, lo = 0, hi = 1;
        bool step = false, send = false;
        std::vector<HitMod> mods;
        std::vector<HitOp> ops;
    };
    static constexpr int kDrums = 7;
    std::vector<Hit> hits[kDrums], staged[kDrums];
    int lastVel[kDrums] = { -1, -1, -1, -1, -1, -1, -1 }, lastNote[kDrums] = {};
    int lastHat = -1;
    bool hatTimbreStale = false; // a hi-hat model change resets the timbre inside the synth
    std::map<int, double> lastFx;
    int routeVoice = 0, routeMode = 0; // mode 0: every key plays routeVoice, 1: drum kit
    struct Held
    {
        int src = -1, note = 0;
    } held[16];
    std::map<int, int> kitHeld; // channel << 8 | key -> synth note

    static double morph(double v, double amount)
    {
        const double family = std::floor(v / 11) * 11, pos = v - family;
        return family + std::clamp(pos + (pos <= 5 ? 1 : -1) * amount * 10, 0.0, 10.0);
    }
    static double hitValue(const Hit& h, int vel, int note)
    {
        double v = h.base;
        bool tracked = false;
        if (vel > 0 && !h.mods.empty())
        {
            for (const auto& m : h.mods)
            {
                if (m.kind <= 1)
                {
                    if (note == 60)
                        continue;
                    if (m.kind == 0)
                    {
                        v += note - 60;
                        tracked = true;
                    }
                    else
                        v *= std::pow(2.0, (note - 60) / 12.0);
                    continue;
                }
                const double a = m.amount / 100, x = m.note ? std::clamp((note - 36) / 48.0, 0.0, 1.0) : (vel - 1) / 126.0,
                             depth = (2 * x - 1) * a;
                const double lift = m.note ? (a >= 0 ? a * std::max(0.0, 2 * x - 1) : -a * std::max(0.0, 1 - 2 * x))
                                           : (a >= 0 ? a * x : -a * (1 - x));
                switch (m.kind)
                {
                    case 2: v *= m.note ? std::pow(2.0, depth) : 1 - a * (1 - x); break;
                    case 3: v *= std::pow(2.0, depth * 1.25); break;
                    case 4: v *= std::pow(2.0, depth * 1.5); break;
                    case 5: v += depth * 12; break;
                    case 6: v = morph(v, lift); break;
                    case 7: v += lift * (h.hi - h.lo); break;
                    case 8: v = std::min(v + depth * 25, std::max(v, 95.0)); break;
                    case 9: v += depth * (h.hi - h.lo) * .25; break;
                    default: break;
                }
            }
            v = std::clamp(v, h.lo, h.hi);
            if (h.step && !tracked && h.id < 1000)
                v = std::floor(v + .5);
        }
        bool moved = false;
        for (const auto& o : h.ops)
        {
            if (o.t == 0)
                continue;
            moved = true;
            if (o.type == 0)
                v += o.a * o.t;
            else if (o.type == 1)
                v *= std::pow(o.a, o.t);
            else
                v = morph(v, o.a * o.t / 10);
        }
        if (moved)
        {
            v = std::clamp(v, h.lo, h.hi);
            if (h.step)
                v = std::floor(v + .5);
        }
        return h.send ? v / (1 + v) : v;
    }
    bool setHitParam(int id, double v, bool force)
    {
        const auto& params = patch->getMetadata().params;
        if (id < 0 || id >= (int)params.size())
            return false;
        const float lo = (float)params[id].minValue, hi = (float)params[id].maxValue;
        const float f = std::clamp((float)v, std::min(lo, hi), std::max(lo, hi));
        const auto now = patch->getParamValue(id);
        if (!force && now && std::fabs((float)*now - f) < 1e-7f)
            return false;
        patch->setParamValue(id, f, polysynth::Patch::ParamChangeSource::kKnob);
        return true;
    }
    void applyHits(int drum, int vel, int note)
    {
        const auto& list = hits[drum];
        for (const auto& h : list)
            if (h.id == 35 && setHitParam(35, hitValue(h, vel, note), false))
                hatTimbreStale = true;
        for (const auto& h : list)
        {
            if (h.id == 35)
                continue;
            const double v = hitValue(h, vel, note);
            if (h.id < 1000)
            {
                setHitParam(h.id, v, h.id == 34 && hatTimbreStale);
                if (h.id == 34)
                    hatTimbreStale = false;
                continue;
            }
            auto f = lastFx.find(h.id);
            if (f != lastFx.end() && std::fabs(f->second - v) < 1e-7)
                continue;
            lastFx[h.id] = v;
            const char* c = h.id == 1000 ? "delay_feedback" : h.id == 1005 ? "delay_filter" : h.id == 1009 ? "delay_volume" :
                            h.id == 1010 ? "reverb_size" : h.id == 1011 ? "reverb_damp" : h.id == 1019 ? "reverb_volume" : nullptr;
            std::vector<Message> ignored;
            if (c)
                exec(Message{ c, h.id == 1005 ? std::min(11000.0, v) : v }, ignored);
        }
    }
    static bool isHat(int d) { return d == 4 || d == 5; }
    void drumOn(int drum, int vel, int key)
    {
        lastVel[drum] = vel;
        lastNote[drum] = key;
        if (isHat(drum))
            lastHat = drum;
        applyHits(drum, vel, key);
    }
    void routeClear()
    {
        std::vector<int> off;
        for (auto& k : kitHeld)
            if (std::find(off.begin(), off.end(), k.second) == off.end())
                off.push_back(k.second);
        for (auto& h : held)
            if (h.src >= 0)
                off.push_back(h.note);
        kitHeld.clear();
        for (auto& h : held)
            h = {};
        for (int n : off)
            dispatch(0x80, (uint8_t)n, 0);
    }
    static int kitDrum(int key)
    {
        switch (key)
        {
            case 36: return 0;
            case 38: return 1;
            case 39: return 2;
            case 41: case 43: case 45: case 47: case 48: case 50: return 3;
            case 42: return 4;
            case 46: return 5;
            case 49: return 6;
            default: return -1;
        }
    }
    void route(uint8_t st, uint8_t d1, uint8_t d2)
    {
        static const int native[kDrums] = { 60, 62, 71, 48, 64, 67, 69 };
        const int type = st & 0xF0, ch = st & 15;
        const bool on = type == 0x90 && d2 > 0, off = type == 0x80 || (type == 0x90 && !d2);
        if (!on && !off && type != 0xA0)
        {
            dispatch(st, d1, d2);
            if (type == 0xB0 && (d1 == 120 || d1 == 123))
            {
                held[ch] = {};
                kitHeld.clear();
            }
            return;
        }
        if (routeMode == 1)
        {
            const int key = ch << 8 | d1;
            if (on)
            {
                const int drum = kitDrum(d1);
                if (drum < 0)
                    return;
                const int note = drum == 3 ? d1 : native[drum];
                kitHeld[key] = note;
                drumOn(drum, d2, 60);
                dispatch(st, (uint8_t)note, d2);
                return;
            }
            auto k = kitHeld.find(key);
            if (k == kitHeld.end())
                return;
            const int note = k->second;
            if (type != 0xA0)
            {
                kitHeld.erase(k);
                for (auto& o : kitHeld)
                    if (o.second == note)
                        return; // another key still holds this drum
            }
            dispatch(st, (uint8_t)note, d2);
            return;
        }
        Held& h = held[ch];
        if (on)
        {
            if (h.src >= 0)
                dispatch(0x80, (uint8_t)h.note, 0);
            int note = native[routeVoice];
            if (routeVoice == 3)
            {
                note = std::clamp(d1 - 12, 0, 127);
                if (note >= 60 && note <= 71)
                    note = 59; // these notes play the other drums
            }
            h = { d1, note };
            drumOn(routeVoice, d2, d1);
            dispatch(st, (uint8_t)note, d2);
        }
        else if (h.src == d1)
        {
            dispatch(st, (uint8_t)h.note, d2);
            if (type != 0xA0)
                h = {};
        }
    }
    // route_* / hit* commands; true if `msg` was one of them
    bool execRoute(const Message& msg)
    {
        const std::string& c = msg[0].s;
        auto num = [&](size_t i) { return i < msg.size() && msg[i].isNum() ? msg[i].num() : 0.0; };
        const int d = (int)num(1);
        if (c == "route_voice")
        {
            if (d >= 0 && d < kDrums && d != routeVoice)
            {
                if (!routeMode)
                    routeClear();
                routeVoice = d;
            }
        }
        else if (c == "route_mode")
        {
            if ((d == 1) != (routeMode == 1))
            {
                routeClear();
                routeMode = d == 1;
            }
        }
        else if (c == "route_clear")
            routeClear();
        else if (c == "hitclear")
        {
            for (int i = 0; i < kDrums; i++)
            {
                hits[i].clear();
                lastVel[i] = -1;
            }
            lastHat = -1;
            lastFx.clear();
        }
        else if (d < 0 || d >= kDrums)
            return c == "hitbegin" || c == "hit" || c == "hitend";
        else if (c == "hitbegin")
            staged[d].clear();
        else if (c == "hit") // hit <drum> <id> <base> <lo> <hi> <step> <send> <mods> {kind amount note} <ops> {type a t}
        {
            Hit h;
            h.id = (int)num(2);
            h.base = num(3);
            h.lo = num(4);
            h.hi = num(5);
            h.step = num(6) != 0;
            h.send = num(7) != 0;
            size_t i = 9;
            for (int n = std::min(16, (int)num(8)); n > 0; n--, i += 3)
                h.mods.push_back({ (int)num(i), num(i + 1), num(i + 2) != 0 });
            int n = std::min(32, (int)num(i++));
            for (; n > 0; n--, i += 3)
                h.ops.push_back({ (int)num(i), num(i + 1), num(i + 2) });
            staged[d].push_back(std::move(h));
        }
        else if (c == "hitend")
        {
            hits[d].swap(staged[d]);
            staged[d].clear();
            lastFx.clear();
            if (!isHat(d) || lastHat < 0 || lastHat == d)
                applyHits(d, lastVel[d], lastNote[d]);
        }
        else
            return false;
        return true;
    }

    // ---- common block grid (1.0.3) ---------------------------------------------------------------
    // Notes start with the 128-sample block they fall into. Every object used to have its own block grid, so
    // the same note could start up to 2.9 ms apart in two objects. The host's sample counter (plugsync~) tells
    // how the sample clocks of the objects relate; each one moves its grid once onto the one of the oldest.
    std::atomic<int64_t> syncD{ 0 }, syncSince{ 0 }, syncSeen{ 0 };
    double exactStart = 0; // host sample at which the next block starts (fractional when resampling)
    int64_t alignedNs = 0;
    long configSeq = 0;
    std::atomic<long> stAligned{ 0 };
    void hostSync(int64_t samples)
    {
        const int64_t d = samples - consumed.load(std::memory_order_acquire), now = nowNs();
        if (d != syncD.load(std::memory_order_relaxed) || now - syncSeen.load(std::memory_order_relaxed) > 200'000'000)
        {
            syncSince.store(now, std::memory_order_release);
            syncD.store(d, std::memory_order_release);
        }
        syncSeen.store(now, std::memory_order_release);
    }
    bool syncValid(int64_t now) const
    {
        return audioActive() && now - syncSeen.load(std::memory_order_acquire) < 100'000'000 &&
               now - syncSince.load(std::memory_order_acquire) > 100'000'000;
    }
    int alignShift(); // host samples to insert before the next block (0: grid is fine)

    void takeEvents(double until)
    {
        {
            std::lock_guard<std::mutex> l(evMutex);
            if (events.empty())
                return;
            auto split = std::stable_partition(events.begin(), events.end(), [&](const Event& e) { return (double)e.stamp < until; });
            evWork.assign(events.begin(), split);
            events.erase(events.begin(), split);
        }
        for (const auto& e : evWork)
            if (e.routed)
                route(e.st, e.d1, e.d2);
            else
                dispatch(e.st, e.d1, e.d2);
        evWork.clear();
    }

    // renders one engine block into the ring
    void renderOne()
    {
        const int64_t t0 = nowNs();
        const int64_t missed = deficit.exchange(0, std::memory_order_acq_rel);
        produced += missed;
        exactStart += (double)missed;
        const int shift = alignShift();
        float ramp0 = 1.0f, ramp1 = 1.0f;
        bool changeAfter = false;
        {
            std::lock_guard<std::recursive_mutex> cs(g_cs);
            takeEvents(exactStart + blockHost - 0.01);
            if (pending.kind != PendingPatch::Kind::kNone)
            {
                ramp0 = 1.0f;
                ramp1 = 0.0f; // fade the part out in this block, swap the patch after it
                changeAfter = true;
            }
            else if (fadeInBlocks > 0)
            {
                ramp0 = 0.0f;
                ramp1 = 1.0f;
                fadeInBlocks--;
            }
            applyGains(false);
            if (delaySync && std::fabs(g_tempo.load() - lastSyncTempo) > 0.001f)
            {
                s->delay.setRate(delayRate);
                lastSyncTempo = g_tempo.load();
            }
            s->poly.update();
            s->pan[0].update();
            s->pan[1].update();
            s->preDelay.update();
            s->preReverb.update();
            s->reverb->update();
            s->delay.update();
            s->outMix[0].update();
            s->outMix[1].update();
            s->sink.update();
        }
        if (ramp0 != 1.0f || ramp1 != 1.0f)
            for (int i = 0; i < kBlock; i++)
            {
                const float g = ramp0 + (ramp1 - ramp0) * (float)(i + 1) / kBlock;
                s->sink.out[0][i] *= g;
                s->sink.out[1][i] *= g;
            }
        int64_t w = writePos.load(std::memory_order_relaxed);
        auto put = [&](float l, float r)
        {
            ring[0][(size_t)w & (kRing - 1)] = l;
            ring[1][(size_t)w & (kRing - 1)] = r;
            w++;
        };
        const int64_t w0 = w;
        for (int i = 0; i < kBlock; i++)
        {
            const float l = s->sink.out[0][i], r = s->sink.out[1][i];
            if (!resample)
                put(l, r);
            else
            {
                rs[0].push(l);
                rs[1].push(r);
                while (rs[0].canPull() && rs[1].canPull())
                {
                    const float a = rs[0].pull(), b = rs[1].pull();
                    put(a, b);
                }
            }
        }
        if (shift > 0)
            w = insertShift(w0, w, shift);
        exactStart += blockHost;
        produced += w - writePos.load(std::memory_order_relaxed);
        writePos.store(w, std::memory_order_release);
        stBlocks++;
        if (changeAfter)
            changeDue = true;
        const int64_t dt = nowNs() - t0;
        stRenderNsTotal += dt;
        if (dt > stRenderNsMax.load())
            stRenderNsMax.store(dt);
    }

    // delays the block [w0, w) in the ring by `d` samples with a short crossfade (no click, also in a tail)
    int64_t insertShift(int64_t w0, int64_t w, int d)
    {
        const int n = (int)(w - w0), fade = std::min(n, 64);
        for (auto& r : ring)
        {
            float b[1024];
            const int len = std::min(n, 1024);
            for (int i = 0; i < len; i++)
                b[i] = r[(size_t)(w0 + i) & (kRing - 1)];
            float old[1024];
            for (int i = 0; i < d; i++)
                old[i] = r[(size_t)(w0 - d + i) & (kRing - 1)];
            for (int k = 0; k < len + d; k++)
            {
                const float late = k < d ? old[k] : b[k - d];
                const float g = k < fade ? (float)(k + 1) / fade : 1.0f;
                r[(size_t)(w0 + k) & (kRing - 1)] = k < fade ? (1.0f - g) * b[k] + g * late : late;
            }
        }
        return w + d;
    }

    void reconfigure(double rate, int vector)
    {
        hostRate = (rate >= 8000 && rate <= 384000) ? rate : kEngineRate;
        maxVector = std::clamp(vector, 1, 8192);
        resample = std::fabs(hostRate - kEngineRate) > 0.01;
        for (auto& r : rs)
        {
            r.configure(kEngineRate, hostRate);
            r.reset();
        }
        blockHost = kBlock * hostRate / kEngineRate;
        for (auto& r : ring)
            if (r.size() != kRing)
                r.assign(kRing, 0.0f);
        // the ring holds one host vector plus `reserveBlocks` engine blocks of headroom for the engine thread
        const int t = std::min<int>((int)kRing / 2, maxVector + (int)std::ceil(reserveBlocks * blockHost));
        targetFill.store(t);
        const int resampleDelay = resample ? rs[0].halfTaps() : 0;
        latency.store(t + (int)std::lround(blockHost / 2) + resampleDelay);
        writePos.store(0);
        readPos.store(0);
        consumed.store(0);
        deficit.store(0);
        produced = 0;
        exactStart = 0;
        syncSince.store(nowNs());
        static long seq = 0;
        configSeq = ++seq;
        stMinFill.store(1 << 30);
        std::lock_guard<std::mutex> l(evMutex);
        events.clear();
    }

    // runs a command for this instance on the engine thread; while a patch change is pending, every
    // later command of this instance waits until the change is done (keeps the order of the messages)
    void exec(const Message& msg, std::vector<Message>& out);
    void execOrDefer(std::shared_ptr<Waiter> w, Message msg)
    {
        if (!alive)
        {
            w->out.push_back({ "error", msg[0].s, "object deleted" });
            w->done();
            return;
        }
        if (pending.kind != PendingPatch::Kind::kNone)
        {
            deferred.push_back([this, w, msg] { execOrDefer(w, msg); });
            return;
        }
        exec(msg, w->out);
        w->done();
    }

    // ---- audio thread --------------------------------------------------------------------------
    template<typename T>
    void process(T* outL, T* outR, int n)
    {
        const int64_t t0 = nowNs();
        stCallbacks++;
        const int64_t r = readPos.load(std::memory_order_relaxed);
        const int64_t avail = writePos.load(std::memory_order_acquire) - r;
        if ((int)avail < stMinFill.load(std::memory_order_relaxed))
            stMinFill.store((int)avail, std::memory_order_relaxed);
        const int got = (int)std::min<int64_t>(n, std::max<int64_t>(0, avail));
        for (int i = 0; i < got; i++)
        {
            float l = ring[0][(size_t)(r + i) & (kRing - 1)], rr = ring[1][(size_t)(r + i) & (kRing - 1)];
            if (fadeIn > 0)
            {
                const float g = 1.0f - (float)fadeIn / kFade;
                l *= g;
                rr *= g;
                fadeIn--;
            }
            outL[i] = (T)l;
            outR[i] = (T)rr;
        }
        if (got > 0)
        {
            lastOut[0] = (float)outL[got - 1];
            lastOut[1] = (float)outR[got - 1];
            inUnderrun = false;
        }
        readPos.store(r + got, std::memory_order_release);
        if (got < n)
        {
            // underrun: fade from the last sample to silence instead of a jump, fade in when audio returns
            for (int i = got; i < n; i++)
            {
                const int k = i - got;
                const float g = k < kFade && !inUnderrun ? 1.0f - (float)(k + 1) / kFade : 0.0f;
                outL[i] = (T)(lastOut[0] * g);
                outR[i] = (T)(lastOut[1] * g);
            }
            if (!inUnderrun)
                stDropouts++;
            inUnderrun = true;
            lastOut[0] = lastOut[1] = 0;
            fadeIn = kFade;
            stUnderrunSamples += n - got;
            deficit.fetch_add(n - got, std::memory_order_acq_rel);
        }
        consumed.fetch_add(n, std::memory_order_acq_rel);
        lastConsumeNs.store(nowNs(), std::memory_order_release);
        g_engine.wake();
        const int64_t dt = nowNs() - t0;
        stCbNsTotal += dt;
        if (dt > stCbNsMax.load(std::memory_order_relaxed))
            stCbNsMax.store(dt, std::memory_order_relaxed);
    }

    // ---- any non-audio thread ------------------------------------------------------------------
    void pushEvent(uint8_t st, uint8_t d1, uint8_t d2, bool routed = false)
    {
        const int64_t stamp = consumed.load(std::memory_order_acquire) + targetFill.load() + (int64_t)std::ceil(blockHost);
        std::lock_guard<std::mutex> l(evMutex);
        if (events.size() >= 4096)
        {
            stDropped++;
            return;
        }
        events.push_back({ stamp, st, d1, d2, routed });
        g_engine.wake();
    }

    void patchMetaLine(int id, const polysynth::Patch::Metadata::Param& p, Message& m) const
    {
        m = { "param", id, p.displayName, (double)(float)p.minValue, (double)(float)p.maxValue,
              p.defaultValue ? (double)*p.defaultValue : 0.0 };
        auto v = patch->getParamValue(id);
        m.push_back(v ? (double)*v : 0.0);
        m.push_back(p.isEnum ? 1 : 0);
        if (p.valueFormatter && v)
            m.push_back(p.valueFormatter(*patch, *v));
    }
};

int Instance::Impl::alignShift()
{
    const int64_t now = nowNs();
    if (now - alignedNs < 500'000'000 || !syncValid(now))
        return 0;
    const Impl* ref = this;
    for (auto* x : g_engine.active)
        if (x->configSeq < ref->configSeq && x->hostRate == hostRate && x->syncValid(now))
            ref = x;
    if (ref == this)
        return 0;
    const double mine = exactStart + (double)syncD.load(), other = ref->exactStart + (double)ref->syncD.load();
    double e = std::fmod(other - mine, blockHost);
    if (e < 0)
        e += blockHost;
    if (e < 0.005 || e > blockHost - 0.005)
        return 0;
    alignedNs = now;
    stAligned++;
    const int64_t before = std::llround(exactStart);
    exactStart += e;
    return (int)std::clamp<int64_t>(std::llround(exactStart) - before, 0, 1000);
}

void startEngineThread()
{
    g_engine.start();
}

void EngineThread::fillRings()
{
    // round robin: one block per instance and round until every ring is filled to its target
    for (int round = 0; round < 512; round++)
    {
        bool any = false;
        for (auto* x : active)
            if (x->needsBlock())
            {
                x->renderOne();
                any = true;
            }
        if (!any)
            break;
    }
    // patch changes run when every ring is full: the change of one instance (about 1-2 ms, a model
    // switch up to about 10 ms) then has the whole reserve of the others as headroom
    bool changed = false;
    for (auto* x : active)
        if (x->changeDue)
        {
            x->changeDue = false;
            x->performPatchChange();
            x->fadeInBlocks = 1;
            changed = true;
        }
        else if (x->pending.kind != Instance::Impl::PendingPatch::Kind::kNone && !x->audioActive())
        {
            // no audio pulled (no blocks rendered): change now, the queued audio is faded out
            x->fadeQueuedAudio();
            x->performPatchChange();
        }
    if (changed)
        fillRings();
}

void EngineThread::loop()
{
    id.store(std::this_thread::get_id());
    setEngineThreadPriority();
    for (;;)
    {
        {
            std::unique_lock<std::mutex> l(mx);
            cv.wait_for(l, std::chrono::milliseconds(1),
                        [this] { return wakeFlag.load(std::memory_order_acquire) || !jobs.empty() || stopping; });
            wakeFlag.store(false, std::memory_order_release);
            if (stopping)
                return;
        }
        // rendering first; commands one at a time in between, so that a burst of commands or a patch
        // load never holds back the audio of the other instances for longer than one job
        fillRings();
        while (runOneJob())
            fillRings();
    }
}

namespace
{
// main thread helper: run fn on the engine thread and wait
void runOnEngine(std::function<void()> fn)
{
    if (g_engine.onThread())
    {
        fn();
        return;
    }
    auto w = std::make_shared<Waiter>();
    g_engine.post([w, fn] {
        fn();
        w->done();
    });
    w->wait(10000);
}
} // namespace

Instance* Instance::create(std::string& error)
{
    int slot = -1;
    {
        std::lock_guard<std::mutex> lock(g_hostMutex);
        if (!g_host.started)
        {
            error = g_host.error.empty() ? "host not started" : g_host.error;
            return nullptr;
        }
        for (int i = 0; i < kMaxSlots; i++)
            if (!g_host.used[i])
            {
                slot = i;
                break;
            }
        if (slot < 0)
        {
            error = "all " + std::to_string(kMaxSlots) + " percsynth~ slots are in use";
            return nullptr;
        }
        g_host.used[slot] = true;
    }
    auto* inst = new Instance;
    inst->sp = std::make_shared<Impl>();
    inst->p = inst->sp.get();
    Impl* x = inst->p;
    x->slot = slot;
    runOnEngine(
      [x, slot]
      {
          std::lock_guard<std::recursive_mutex> cs(g_cs);
          if (!g_host.slots[slot])
              g_host.slots[slot] = makeSlot(slot);
          x->s = g_host.slots[slot];
          x->patch = g_host.patchStore->createPatch(g_host.typeId);
          auto& inst0 = g_host.instruments[slot];
          inst0->reset();
          inst0->assignPatch(x->patch);
          x->s->part.parts[0].patch = x->patch;
          inst0->setVoiceCount(x->voices);
          x->computeTargets();
          x->applyGains(true);
          x->s->reverb->reset();
          x->applyReverb();
          x->s->reverb->unblockUpdate();
          x->applyDelay();
          x->s->delay.setBuffer(x->s->delayMemory.data()); // clear() inside, blocks updates
          x->s->delay.unblockUpdate();
          x->reconfigure(kEngineRate, 128);
          g_engine.active.push_back(x);
      });
    return inst;
}

Instance::~Instance()
{
    Impl* x = p;
    runOnEngine(
      [x]
      {
          auto& a = g_engine.active;
          a.erase(std::remove(a.begin(), a.end(), x), a.end());
          x->alive = false;
          std::lock_guard<std::recursive_mutex> cs(g_cs);
          auto& inst0 = g_host.instruments[x->slot];
          inst0->setVoiceCount(0);
          inst0->reset();
          x->s->delay.blockUpdate();
          // commands still waiting for a patch change of this instance run now (before the instance goes)
          std::vector<std::function<void()>> later;
          later.swap(x->deferred);
          x->pending = {};
          x->hasPending.store(false);
          for (auto& f : later)
              f();
      });
    {
        std::lock_guard<std::mutex> lock(g_hostMutex);
        g_host.used[x->slot] = false;
    }
}

int Instance::slot() const
{
    return p->slot;
}

void Instance::configureAudio(double hostRate, int maxVector)
{
    Impl* x = p;
    runOnEngine([x, hostRate, maxVector] { x->reconfigure(hostRate, maxVector); });
}

int Instance::latencySamples() const
{
    return p->latency.load();
}

void Instance::process(float* outL, float* outR, int n)
{
    p->process(outL, outR, n);
}
void Instance::process(double* outL, double* outR, int n)
{
    p->process(outL, outR, n);
}

void Instance::midi(uint8_t status, uint8_t data1, uint8_t data2)
{
    p->pushEvent(status, (uint8_t)(data1 & 0x7F), (uint8_t)(data2 & 0x7F));
}

void Instance::routedMidi(uint8_t status, uint8_t data1, uint8_t data2)
{
    p->pushEvent(status, (uint8_t)(data1 & 0x7F), (uint8_t)(data2 & 0x7F), true);
}

void Instance::hostSync(int64_t samples)
{
    p->hostSync(samples);
}

void Instance::setHostTempo(double bpm)
{
    if (bpm >= 10 && bpm <= 999)
        g_tempo.store((float)bpm, std::memory_order_relaxed);
}

Instance::Stats Instance::stats() const
{
    Stats s;
    s.blocks = p->stBlocks;
    s.underruns = p->stUnderrunSamples;
    s.dropouts = p->stDropouts;
    s.eventsDropped = p->stDropped;
    s.callbacks = p->stCallbacks;
    s.patchChanges = p->stPatchChanges;
    s.callbackAvgUs = s.callbacks ? p->stCbNsTotal.load() / 1000.0 / s.callbacks : 0;
    s.callbackMaxUs = p->stCbNsMax.load() / 1000.0;
    s.renderAvgUs = s.blocks ? p->stRenderNsTotal.load() / 1000.0 / s.blocks : 0;
    s.renderMaxUs = p->stRenderNsMax.load() / 1000.0;
    s.patchChangeMaxUs = p->stChangeNsMax.load() / 1000.0;
    s.minFill = p->stMinFill.load() == (1 << 30) ? -1 : p->stMinFill.load();
    return s;
}

void Instance::resetPeakStats()
{
    p->stCbNsMax.store(0);
    p->stRenderNsMax.store(0);
    p->stChangeNsMax.store(0);
    p->stMinFill.store(1 << 30);
}

void Instance::idle()
{
}

bool Instance::waitFilled(int timeoutMs) const
{
    const int64_t end = nowNs() + (int64_t)timeoutMs * 1000000;
    while (p->needsBlock() || p->hasPending.load(std::memory_order_acquire))
    {
        g_engine.wake();
        if (nowNs() > end)
            return false;
        std::this_thread::sleep_for(std::chrono::microseconds(50));
    }
    return true;
}

void Instance::command(const Message& msg, std::vector<Message>& out)
{
    if (msg.empty() || msg[0].type != Atom::Type::kSym)
        return;
    auto x = sp;
    auto w = std::make_shared<Waiter>();
    g_engine.post([x, w, msg] { x->execOrDefer(w, msg); });
    if (msg[0].s.compare(0, 3, "hit") == 0 || msg[0].s.compare(0, 6, "route_") == 0)
        return; // no reply: do not make the caller wait
    if (!w->wait(10000))
    {
        out.push_back({ "error", msg[0].s, "engine busy" });
        return;
    }
    out = std::move(w->out);
}

namespace
{
bool argNum(const Message& m, size_t i, double& v)
{
    if (i >= m.size() || !m[i].isNum())
        return false;
    v = m[i].num();
    return std::isfinite(v);
}
std::string joinSyms(const Message& m, size_t from)
{
    std::string s;
    for (size_t i = from; i < m.size(); i++)
    {
        if (i > from)
            s += ' ';
        if (m[i].type == Atom::Type::kSym)
            s += m[i].s;
        else if (m[i].type == Atom::Type::kInt)
            s += std::to_string(m[i].i);
        else
        {
            char b[32];
            std::snprintf(b, sizeof b, "%g", m[i].f);
            s += b;
        }
    }
    return s;
}
} // namespace

void Instance::Impl::exec(const Message& msg, std::vector<Message>& out)
{
    Impl& x = *this;
    if (msg.empty() || msg[0].type != Atom::Type::kSym)
        return;
    const std::string& c = msg[0].s;
    auto err = [&](const std::string& t) { out.push_back({ "error", c, t }); };
    double v = 0;
    if (x.execRoute(msg))
        return;
    auto& meta = x.patch->getMetadata();

    auto setMix = [&](auto apply)
    {
        apply();
        x.computeTargets();
    };

    if (c == "version")
        out.push_back({ "version", version() });
    else if (c == "info")
        out.push_back({ "info", "slot", x.slot + 1, "type", g_host.typeName, "patch", x.patchName, "voices", x.voices,
                        "maxvoices", meta.maxVoices == std::numeric_limits<int>::max() ? (long)kSynthMaxVoices : (long)meta.maxVoices,
                        "latency", (long)x.latency.load() });
    else if (c == "patches")
    {
        Message m{ "patches" };
        for (auto n : g_host.patchStore->listPatchesByType(g_host.typeId))
            m.push_back(std::string(n));
        out.push_back(m);
        if (!g_host.userDir.empty())
        {
            Message u{ "userpatches" };
            for (auto n : g_host.userStore->listPatchesByType(g_host.typeId))
                u.push_back(std::string(n));
            out.push_back(u);
        }
    }
    else if (c == "patch" || c == "userpatch" || c == "patchindex" || c == "init")
    {
        std::string name;
        const bool user = c == "userpatch";
        if (c == "init")
            name = "Init";
        else if (c == "patchindex")
        {
            auto list = g_host.patchStore->listPatchesByType(g_host.typeId);
            if (!argNum(msg, 1, v) || v < 0 || v >= (double)list.size())
                return err("index out of range");
            name = std::string(list[(size_t)v]);
        }
        else
            name = joinSyms(msg, 1);
        if (name.empty())
            return err("patch name missing");
        if (user && g_host.userDir.empty())
            return err("no user folder");
        if (c != "init")
        {
            auto* store = user ? g_host.userStore.get() : g_host.patchStore.get();
            bool found = false;
            for (auto n : store->listPatchesByType(g_host.typeId))
                found |= n == name;
            if (!found)
                return err("could not load patch " + name);
        }
        // the change itself happens on the engine thread between two blocks, faded out and in
        x.pending.kind = c == "init" ? PendingPatch::Kind::kInit : user ? PendingPatch::Kind::kUser : PendingPatch::Kind::kFactory;
        x.pending.name = name;
        x.hasPending.store(true, std::memory_order_release);
        if (!x.audioActive())
        {
            x.fadeQueuedAudio();
            x.performPatchChange();
        }
        out.push_back({ c == "init" ? "init" : "patch", name });
    }
    else if (c == "savepatch")
    {
        std::string name = joinSyms(msg, 1);
        if (g_host.userDir.empty() || name.empty() || name.find('/') != std::string::npos)
            return err("no user folder or invalid name");
        if (!g_host.userStore->savePatch(name, *x.patch))
            return err("could not save " + name);
        out.push_back({ "savepatch", name });
    }
    else if (c == "params")
    {
        for (int id = 0; id < (int)meta.params.size(); id++)
        {
            Message m;
            x.patchMetaLine(id, meta.params[id], m);
            out.push_back(m);
        }
        Message mm{ "macros" };
        for (auto& mac : meta.macros)
            mm.push_back(mac.displayName.empty() ? std::string("-") : mac.displayName);
        out.push_back(mm);
        out.push_back({ "params_done", (long)meta.params.size() });
    }
    else if (c == "param" || c == "param_norm")
    {
        int id = -1;
        if (msg.size() >= 2 && msg[1].type == Atom::Type::kSym)
        {
            for (int i = 0; i < (int)meta.params.size(); i++)
                if (meta.params[i].displayName == msg[1].s)
                    id = i;
        }
        else if (argNum(msg, 1, v))
            id = (int)v;
        if (id < 0 || id >= (int)meta.params.size())
            return err("unknown parameter");
        if (msg.size() < 3)
        {
            Message m;
            x.patchMetaLine(id, meta.params[id], m);
            out.push_back(m);
            return;
        }
        if (!argNum(msg, 2, v))
            return err("value missing");
        if (c == "param_norm")
            x.patch->setParamValueEditMapped(id, (float)std::clamp(v, 0.0, 1.0), polysynth::Patch::ParamChangeSource::kKnob);
        else
        {
            const auto& pm = meta.params[id];
            float lo = (float)pm.minValue, hi = (float)pm.maxValue;
            x.patch->setParamValue(id, std::clamp((float)v, std::min(lo, hi), std::max(lo, hi)),
                                   polysynth::Patch::ParamChangeSource::kKnob);
        }
        auto nv = x.patch->getParamValue(id);
        out.push_back({ "paramvalue", id, nv ? (double)*nv : 0.0 });
    }
    else if (c == "macromap")
    {
        // per macro: the parameters it moves and how strongly (PolySynth Patch metadata + patch amounts)
        for (int mi = 0; mi < (int)meta.macros.size(); mi++)
        {
            const auto& mac = meta.macros[mi];
            Message m{ "macromap", mi + 1, mac.displayName, (long)mac.bipolar, (long)mac.perVoice, (long)mac.system };
            for (int k = 0; k < (int)mac.modifiers.size(); k++)
            {
                const auto& mod = mac.modifiers[k];
                if (!mod.paramId)
                    continue;
                auto amt = x.patch->getMacroModifierAmount(mi, k);
                m.push_back(meta.params[*mod.paramId].displayName);
                m.push_back((double)(amt ? *amt : mod.amount));
            }
            out.push_back(m);
        }
    }
    else if (c == "macro")
    {
        double mv = 0;
        if (!argNum(msg, 1, v) || !argNum(msg, 2, mv) || v < 1 || v > (double)meta.macros.size())
            return err("usage: macro <1..n> <0..100>");
        x.patch->setMacroValue((int)v - 1, (float)std::clamp(mv, -100.0, 100.0), std::nullopt);
        out.push_back({ "macro", (long)v, mv });
    }
    else if (c == "voices")
    {
        const int maxV = std::min<int>(kSynthMaxVoices, meta.maxVoices);
        if (!argNum(msg, 1, v) || v < 1 || v > maxV)
            return err("voices 1.." + std::to_string(maxV));
        x.voices = (int)v;
        std::lock_guard<std::recursive_mutex> cs(g_cs);
        g_host.instruments[x.slot]->setVoiceCount(x.voices);
        out.push_back({ "voices", x.voices });
    }
    else if (c == "volume")
    {
        if (!argNum(msg, 1, v))
            return err("dB missing");
        setMix([&] { x.volumeDb = (float)std::clamp(v, -96.0, 12.0); });
        out.push_back({ "volume", (double)x.volumeDb });
    }
    else if (c == "pan")
    {
        if (!argNum(msg, 1, v))
            return err("value missing");
        setMix([&] { x.panning = (float)std::clamp(v, -100.0, 100.0); });
        out.push_back({ "pan", (double)x.panning });
    }
    else if (c == "reverb_send" || c == "delay_send" || c == "reverb_volume" || c == "delay_volume")
    {
        if (!argNum(msg, 1, v))
            return err("value 0..100 missing");
        int iv = (int)std::lround(std::clamp(v, 0.0, 100.0));
        setMix(
          [&]
          {
              if (c == "reverb_send")
                  x.reverbSend = iv;
              else if (c == "delay_send")
                  x.delaySend = iv;
              else if (c == "reverb_volume")
                  x.reverbVolume = iv;
              else
                  x.delayVolume = iv;
          });
        out.push_back({ c, iv });
    }
    else if (c == "reverb_size" || c == "reverb_damp" || c == "reverb_predelay" || c == "reverb_diffusion")
    {
        if (!argNum(msg, 1, v))
            return err("value missing");
        std::lock_guard<std::recursive_mutex> cs(g_cs);
        float f;
        if (c == "reverb_size")
            f = x.reverbSize = (float)std::clamp(v, (double)REVERB_SIZE_MIN, (double)REVERB_SIZE_MAX);
        else if (c == "reverb_damp")
            f = x.reverbDamp = (float)std::clamp(v, (double)REVERB_DAMP_MIN, (double)REVERB_DAMP_MAX);
        else if (c == "reverb_predelay")
            f = x.reverbPredelay = (float)std::clamp(v, (double)REVERB_PREDELAY_MIN, (double)REVERB_PREDELAY_MAX);
        else
            f = x.reverbDiffusion = (float)std::clamp(v, (double)REVERB_DIFFUSION_MIN, (double)REVERB_DIFFUSION_MAX);
        x.applyReverb();
        out.push_back({ c, (double)f });
    }
    else if (c == "delay_feedback" || c == "delay_time" || c == "delay_pingpong" || c == "delay_sync" ||
             c == "delay_rate" || c == "delay_filter")
    {
        if (!argNum(msg, 1, v))
            return err("value missing");
        std::lock_guard<std::recursive_mutex> cs(g_cs);
        long r = 0;
        if (c == "delay_feedback")
            r = x.delayFeedback = (int)std::clamp(std::lround(v), (long)DELAY_FEEDBACK_MIN, (long)DELAY_FEEDBACK_MAX);
        else if (c == "delay_time")
            r = x.delayTime = (int)std::clamp(std::lround(v), (long)DELAY_TIME_MIN, (long)DELAY_TIME_MAX);
        else if (c == "delay_pingpong")
            r = x.delayPingpong = v != 0;
        else if (c == "delay_sync")
            r = x.delaySync = v != 0;
        else if (c == "delay_rate")
            r = x.delayRate = (int)std::clamp(std::lround(v), 0L, 18L);
        else
            r = x.delayFilter = (int)std::clamp(std::lround(v), (long)DELAY_FILTER_FREQ_MIN, (long)DELAY_FILTER_FREQ_MAX);
        // mtAudioEngine.cpp: setDelayFeedback / setDelayTime / setDelayParams / setDelayFilterFrequency
        if (c == "delay_feedback")
            x.s->delay.setFeedback(x.delayFeedback / 100.0);
        else if (c == "delay_time")
            x.s->delay.setTime(x.delayTime);
        else if (c == "delay_filter")
            x.s->delay.setFilterFrequency(x.delayFilter);
        else
        {
            x.s->delay.setPingpongEnable(x.delayPingpong);
            x.s->delay.setSyncEnable(x.delaySync);
            x.s->delay.setRate(x.delayRate);
            if (!x.delaySync)
                x.s->delay.setTime(x.delayTime);
            x.lastSyncTempo = g_tempo.load();
        }
        out.push_back({ c, r });
    }
    else if (c == "tempo")
    {
        if (!argNum(msg, 1, v))
            return err("bpm missing");
        setHostTempo(v);
        out.push_back({ "tempo", (double)g_tempo.load() });
    }
    else if (c == "panic" || c == "allnotesoff")
    {
        x.pushEvent(0xB0, polysynth::MidiEvent::Data::ControlChange::kAllNotesOffCC, 0);
    }
    else if (c == "stats")
    {
        Instance::Stats st;
        st.blocks = x.stBlocks;
        st.underruns = x.stUnderrunSamples;
        st.dropouts = x.stDropouts;
        st.callbacks = x.stCallbacks;
        auto e = psynemu::stats();
        const double cbAvg = st.callbacks ? x.stCbNsTotal.load() / 1000.0 / st.callbacks : 0.0;
        const double rAvg = st.blocks ? x.stRenderNsTotal.load() / 1000.0 / st.blocks : 0.0;
        out.push_back({ "stats", "blocks", st.blocks, "underruns", st.underruns, "dropouts", st.dropouts, "dropped",
                        (long)x.stDropped, "callbacks", st.callbacks, "patchchanges", (long)x.stPatchChanges,
                        "render_us_avg", rAvg, "render_us_max", x.stRenderNsMax.load() / 1000.0, "callback_us_avg", cbAvg,
                        "callback_us_max", x.stCbNsMax.load() / 1000.0, "patchchange_us_max", x.stChangeNsMax.load() / 1000.0, "minfill",
                        (long)(x.stMinFill.load() == (1 << 30) ? -1 : x.stMinFill.load()), "latency", (long)x.latency.load(),
                        "guestcalls", (double)e.guestCalls, "faults", (double)e.faults, "pool_used",
                        (double)g_psynPoolOffset, "pool_size", (double)sizeof(g_psynPool) });
    }
    else if (c == "diag_stall")
    {
        // diagnostics: blocks the engine thread for <ms> (provokes an underrun to check the fades)
        if (!argNum(msg, 1, v) || v < 0 || v > 1000)
            return err("ms 0..1000");
        std::this_thread::sleep_for(std::chrono::microseconds((int64_t)(v * 1000)));
        out.push_back({ "diag_stall", v });
    }
    else if (c == "syncinfo")
    {
        const int64_t now = nowNs();
        out.push_back({ "syncinfo", "valid", (int)x.syncValid(now), "aligned", (long)x.stAligned.load(), "phase",
                        std::fmod(x.exactStart + (double)x.syncD.load(), x.blockHost) });
    }
    else if (c == "getlatency")
        out.push_back({ "latency", (long)x.latency.load(), x.hostRate });
    else if (c == "audio_reserve")
    {
        if (!argNum(msg, 1, v) || v < 1 || v > 16)
            return err("blocks 1..16");
        x.reserveBlocks = (int)v;
        x.reconfigure(x.hostRate, x.maxVector);
        out.push_back({ "audio_reserve", x.reserveBlocks, "latency", (long)x.latency.load() });
    }
    else if (c == "state")
    {
        out.push_back({ "state", "patch", x.patchName, "volume", (double)x.volumeDb, "pan", (double)x.panning,
                        "reverb_send", x.reverbSend, "delay_send", x.delaySend, "voices", x.voices });
        out.push_back({ "fxstate", "reverb_size", (double)x.reverbSize, "reverb_damp", (double)x.reverbDamp,
                        "reverb_predelay", (double)x.reverbPredelay, "reverb_diffusion", (double)x.reverbDiffusion,
                        "reverb_volume", x.reverbVolume, "delay_feedback", x.delayFeedback, "delay_time", x.delayTime,
                        "delay_pingpong", (long)x.delayPingpong, "delay_sync", (long)x.delaySync, "delay_rate",
                        x.delayRate, "delay_filter", x.delayFilter, "delay_volume", x.delayVolume });
    }
    else
        err("unknown command");
}

} // namespace percsynth

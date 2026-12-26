#ifndef CONFIG_CONFIG_H_
#define CONFIG_CONFIG_H_

#define DISABLE_GLOBAL_INTERRUPTS() do {} while(0)
#define ENABLE_GLOBAL_INTERRUPTS() do {} while(0)

#define DMAMEM
#define AUDIO_CORE_FLASH
#define AUDIO_CORE_RAM
#define OCRAM_BSS_SECTION

static constexpr int kMaxFilesListLength = 256;
static constexpr int kMaxFilePathLen = 255;
static constexpr int kMaxFileNameLen = 80;

// !!! important: this value is supposed to be 0 if we do not include Synth
// if you need "independent" number of synth instruments use "kSynthInstrumentsCount" from
// mtStruth.h witch is always (3), this allows this constant to be used instead of the whole
// definition
#ifdef FEATURE_SYNTH
static constexpr int kSynthParts = 3;
#else
static constexpr int kSynthParts = 0;
#endif

static constexpr int kRedFrameWidth = 24;

static constexpr int kMidiChannelsPerPort = 16;
static constexpr int kSynthMaxVoices = 8;
static constexpr int kSynthCCs = 8;
static constexpr int kSends = 2;

const char* const kWorkspaceFolder = "Workspace";

#endif /* CONFIG_CONFIG_H_ */

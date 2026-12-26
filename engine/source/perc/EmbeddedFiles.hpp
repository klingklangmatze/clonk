// Files built into the binary (tools/embed.py). Without them (macOS bundle, tests) the table is empty.
#pragma once
#include <cstddef>
#include <cstdint>

namespace percsynth
{
struct EmbeddedFile
{
    const char* name; // e.g. "Synths/PERC.psyn"
    const uint8_t* data;
    size_t size;
};
const EmbeddedFile* embeddedFiles();
size_t embeddedFileCount();
} // namespace percsynth

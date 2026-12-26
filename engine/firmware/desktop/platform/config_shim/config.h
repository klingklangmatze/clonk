// Desktop: the upstream platform files (desktop/platform/upstream) include "config.h" and expect the
// platform configuration platforms/imx/config/config.h, while core/ uses core/config/config.h.
// This header provides both for platform translation units only.
#pragma once
#include "../../../core/config/config.h"

#ifndef CPU_FREQ
#define CPU_FREQ 720000000 // platforms/imx/config/config.h
#endif
static constexpr int kFileBufferSize = 1024;
static constexpr int kFileOperationsExternalBufferSize = 1024 * 10;
static constexpr int kMaxPathLength = 255;
static constexpr char kConfigFilePath[] = "/trackerConfig";
static constexpr char kFirmwareInfoFilePath[] = "/Firmware/_fwinfo";
static constexpr char kTurnOnFilePath[] = "/Firmware/_turnon";

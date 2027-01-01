#pragma once

#include "types.h"

class CObjectId;

// What kind of build the game thinks it is; a file can set them at the start.
namespace RProductionFlags {
extern bool gIsDemoVersion;
extern bool gUseProductionFrontEnd;
extern CObjectId gProductionFrontEndId; // invalid: the one that CGameGlobalObjects names
extern bool gLogGameStartup;
extern int gDemoVersion_NoInputResetTimeInSeconds;
extern int gDemoVersion_InLevelResetTimeInSeconds;
extern int gDemoVersion_InGameResetTimeInSeconds;
extern bool gCinemaSkipIgnorePreviouslySeenFlag;
extern bool gMarketingBuild;
extern bool gDisableSimplePerformanceMetrics;
extern int gProductionMetricsMode;
extern bool gForceWarnMetricsInactive;
extern bool gDisableConsolePrintf;
extern bool gAllowInfiniteLoopFinder;
extern bool gResetGameOnQuit;
extern int gLanguageOverride; // -1: none
extern int gAudioOutputChannels;
extern int gAudioMixerChannels;
extern int gAudioOutputRate; // samples a second
extern bool gEnableNonProductionPerformanceBallast;
extern bool gEnableWarnMetrics;
extern bool gEnableCinematicDebug;
extern bool gIsEPDVersionForScripting;
extern bool gEnableAllowNonProductionTokenReload;
extern bool gDisablePrint;
extern bool gDisableMemoryMetrics;
extern bool gIsTesterVersionForScripting;
extern bool gEnableCodeAndDataVersionDisplay;
extern bool gEnableNetworkClientCreation;
extern bool gEnableProductionDumpExceptionHandler;
extern bool gEnableProductionLoadTimeCheats;
extern bool gEnableNonProductionControllerConnectionLimit;
extern bool gEnableNonProductionControllerSupportAppletOnInsufficientConnectionCount;

const char* get_production_flags_file();
// A line sets one flag: its name, " = " and the value. Lines that start with ; or # are comments.
void load_production_flags(const char* text, uint size);
} // namespace RProductionFlags

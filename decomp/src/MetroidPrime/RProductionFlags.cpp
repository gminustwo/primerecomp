#define MPR_GUID_TEXT
#include "MetroidPrime/RProductionFlags.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CObjectId.hpp"
#include "rstl/string.hpp"

extern "C" {
size_t strlen(const char* str);
int sscanf(const char* str, const char* format, ...);
}

namespace RProductionFlags {

bool gIsDemoVersion = false;
bool gUseProductionFrontEnd = false;
CObjectId gProductionFrontEndId = CObjectId::Invalid();
bool gLogGameStartup = false;
int gDemoVersion_NoInputResetTimeInSeconds = 0;
int gDemoVersion_InLevelResetTimeInSeconds = 0;
int gDemoVersion_InGameResetTimeInSeconds = 0;
bool gCinemaSkipIgnorePreviouslySeenFlag = false;
bool gMarketingBuild = false;
bool gDisableSimplePerformanceMetrics = false;
int gProductionMetricsMode = 0;
bool gForceWarnMetricsInactive = false;
bool gDisableConsolePrintf = false;
bool gAllowInfiniteLoopFinder = false;
bool gResetGameOnQuit = false;
int gLanguageOverride = -1;
int gAudioOutputChannels = 6;
int gAudioMixerChannels = 2;
int gAudioOutputRate = 48000;
bool gEnableNonProductionPerformanceBallast = true;
bool gEnableWarnMetrics = false;
bool gEnableCinematicDebug = false;
bool gIsEPDVersionForScripting = false;
bool gEnableAllowNonProductionTokenReload = false;
bool gDisablePrint = true;
bool gDisableMemoryMetrics = true;
bool gIsTesterVersionForScripting = false;
bool gEnableCodeAndDataVersionDisplay = false;
bool gEnableNetworkClientCreation = false;
bool gEnableProductionDumpExceptionHandler = false;
bool gEnableProductionLoadTimeCheats = false;
bool gEnableNonProductionControllerConnectionLimit = false;
bool gEnableNonProductionControllerSupportAppletOnInsufficientConnectionCount = false;

namespace {

enum EType {
  kT_Bool,
  kT_Int,
  kT_Float,
  kT_ObjectId,
};

// All flags in one list, the last one first. The names are guesses.
struct SFlag {
  SFlag(const char* name, bool& value);
  SFlag(const char* name, int& value);
  SFlag(const char* name, CObjectId& value);

  const char* mName;
  void* mValue;
  EType mType;
  SFlag* mNext;
  bool mChanged; // the file gave another value
};
CHECK_SIZEOF(SFlag, 0x28);

SFlag* sFlags = nullptr;

inline SFlag::SFlag(const char* name, bool& value)
: mName(name), mValue(&value), mType(kT_Bool), mNext(sFlags), mChanged(false) {
  sFlags = this;
}
inline SFlag::SFlag(const char* name, int& value)
: mName(name), mValue(&value), mType(kT_Int), mNext(sFlags), mChanged(false) {
  sFlags = this;
}
inline SFlag::SFlag(const char* name, CObjectId& value)
: mName(name), mValue(&value), mType(kT_ObjectId), mNext(sFlags), mChanged(false) {
  sFlags = this;
}

SFlag sIsDemoVersionFlag("gIsDemoVersion", gIsDemoVersion);
SFlag sUseProductionFrontEndFlag("gUseProductionFrontEnd", gUseProductionFrontEnd);
SFlag sProductionFrontEndIdFlag("gProductionFrontEndId", gProductionFrontEndId);
SFlag sLogGameStartupFlag("gLogGameStartup", gLogGameStartup);
SFlag sDemoVersion_NoInputResetTimeInSecondsFlag("gDemoVersion_NoInputResetTimeInSeconds", gDemoVersion_NoInputResetTimeInSeconds);
SFlag sDemoVersion_InLevelResetTimeInSecondsFlag("gDemoVersion_InLevelResetTimeInSeconds", gDemoVersion_InLevelResetTimeInSeconds);
SFlag sDemoVersion_InGameResetTimeInSecondsFlag("gDemoVersion_InGameResetTimeInSeconds", gDemoVersion_InGameResetTimeInSeconds);
SFlag sCinemaSkipIgnorePreviouslySeenFlagFlag("gCinemaSkipIgnorePreviouslySeenFlag", gCinemaSkipIgnorePreviouslySeenFlag);
SFlag sMarketingBuildFlag("gMarketingBuild", gMarketingBuild);
SFlag sDisableSimplePerformanceMetricsFlag("gDisableSimplePerformanceMetrics", gDisableSimplePerformanceMetrics);
SFlag sProductionMetricsModeFlag("gProductionMetricsMode", gProductionMetricsMode);
SFlag sForceWarnMetricsInactiveFlag("gForceWarnMetricsInactive", gForceWarnMetricsInactive);
SFlag sDisableConsolePrintfFlag("gDisableConsolePrintf", gDisableConsolePrintf);
SFlag sAllowInfiniteLoopFinderFlag("gAllowInfiniteLoopFinder", gAllowInfiniteLoopFinder);
SFlag sResetGameOnQuitFlag("gResetGameOnQuit", gResetGameOnQuit);
SFlag sLanguageOverrideFlag("gLanguageOverride", gLanguageOverride);
SFlag sAudioOutputChannelsFlag("gAudioOutputChannels", gAudioOutputChannels);
SFlag sAudioMixerChannelsFlag("gAudioMixerChannels", gAudioMixerChannels);
SFlag sAudioOutputRateFlag("gAudioOutputRate", gAudioOutputRate);
SFlag sEnableNonProductionPerformanceBallastFlag("gEnableNonProductionPerformanceBallast", gEnableNonProductionPerformanceBallast);
SFlag sEnableWarnMetricsFlag("gEnableWarnMetrics", gEnableWarnMetrics);
SFlag sEnableCinematicDebugFlag("gEnableCinematicDebug", gEnableCinematicDebug);
SFlag sIsEPDVersionForScriptingFlag("gIsEPDVersionForScripting", gIsEPDVersionForScripting);
SFlag sEnableAllowNonProductionTokenReloadFlag("gEnableAllowNonProductionTokenReload", gEnableAllowNonProductionTokenReload);
SFlag sDisablePrintFlag("gDisablePrint", gDisablePrint);
SFlag sDisableMemoryMetricsFlag("gDisableMemoryMetrics", gDisableMemoryMetrics);
SFlag sIsTesterVersionForScriptingFlag("gIsTesterVersionForScripting", gIsTesterVersionForScripting);
SFlag sEnableCodeAndDataVersionDisplayFlag("gEnableCodeAndDataVersionDisplay", gEnableCodeAndDataVersionDisplay);
SFlag sEnableNetworkClientCreationFlag("gEnableNetworkClientCreation", gEnableNetworkClientCreation);
SFlag sEnableProductionDumpExceptionHandlerFlag("gEnableProductionDumpExceptionHandler", gEnableProductionDumpExceptionHandler);
SFlag sEnableProductionLoadTimeCheatsFlag("gEnableProductionLoadTimeCheats", gEnableProductionLoadTimeCheats);
SFlag sEnableNonProductionControllerConnectionLimitFlag("gEnableNonProductionControllerConnectionLimit", gEnableNonProductionControllerConnectionLimit);
SFlag sEnableNonProductionControllerSupportAppletOnInsufficientConnectionCountFlag("gEnableNonProductionControllerSupportAppletOnInsufficientConnectionCount", gEnableNonProductionControllerSupportAppletOnInsufficientConnectionCount);

inline ulong Length(const char* text) {
  ulong length = 0;
  while (text[length] != 0) {
    ++length;
  }
  return length;
}

inline rstl::string ToString(const char* text) { return rstl::string(text, text + Length(text)); }

inline bool IsSame(const rstl::string& a, const char* b) {
  const ulong length = Length(b);
  ulong i = 0;
  while (i < a.length() && i < length) {
    if (a[i] != b[i]) {
      return false;
    }
    ++i;
  }
  return i == a.length() && i == length;
}

inline SFlag* FindFlag(const rstl::string& name) {
  for (SFlag* flag = sFlags; flag != nullptr; flag = flag->mNext) {
    if (IsSame(name, flag->mName)) {
      return flag;
    }
  }
  return nullptr;
}

inline bool IsSpace(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }
inline bool IsLineEnd(char c) { return c == '\n' || c == '\r'; }

} // namespace

const char* get_production_flags_file() { return "ProductionFlags.ini"; }

void load_production_flags(const char* text, uint size) {
  const char* const end = text + size;
  const char* at = text;
  while (at < end) {
    while (IsSpace(*at)) {
      if (at == end) {
        return;
      }
      ++at;
    }
    if (at == end) {
      return;
    }
    if (*at != ';' && *at != '#') {
      char name[1024];
      sscanf(at, "%[A-Za-z0-9_.:]1023s", name);
      at += strlen(name);
      if (SFlag* const flag = FindFlag(ToString(name))) {
        switch (flag->mType) {
        case kT_Bool: {
          char value[128];
          sscanf(at, " = %[A-Za-z]127s", value);
          const bool on = CStringExtras::CompareCaseInsensitive(ToString(value), rstl::string_l("true")) == 0;
          bool& old = *static_cast< bool* >(flag->mValue);
          flag->mChanged = old != on;
          old = on;
          break;
        }
        case kT_Int: {
          int value;
          sscanf(at, " = %d", &value);
          int& old = *static_cast< int* >(flag->mValue);
          flag->mChanged = old != value;
          old = value;
          break;
        }
        case kT_Float: {
          float value;
          sscanf(at, " = %f", &value);
          float& old = *static_cast< float* >(flag->mValue);
          flag->mChanged = old != value;
          old = value;
          break;
        }
        case kT_ObjectId: {
          char value[128];
          sscanf(at, " = %127s", value);
          CObjectId& old = *static_cast< CObjectId* >(flag->mValue);
          flag->mChanged = old != CObjectId::FromString(rstl::string_l(value));
          old = CObjectId::FromString(rstl::string_l(value));
          break;
        }
        }
      }
    }
    while (!IsLineEnd(*at)) {
      if (at == end) {
        return;
      }
      ++at;
    }
  }
}

} // namespace RProductionFlags

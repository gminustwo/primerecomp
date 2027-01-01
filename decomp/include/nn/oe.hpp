#pragma once

#include "nn/os.hpp"
#include "types.h"

// The state of the console, as far as the engine uses it.
namespace nn {

namespace settings {

enum Language {
  Language_Japanese,
  Language_AmericanEnglish,
  Language_French,
  Language_German,
  Language_Italian,
  Language_Spanish,
  Language_Chinese,
  Language_Korean,
  Language_Dutch,
  Language_Portuguese,
  Language_Russian,
  Language_Taiwanese,
  Language_BritishEnglish,
  Language_CanadianFrench,
  Language_LatinAmericanSpanish,
  Language_SimplifiedChinese,
  Language_TraditionalChinese,
};

struct LanguageCode { char mText[8]; };

int GetAvailableLanguageCodeCount();
bool operator==(const Language& language, const LanguageCode& code);

} // namespace settings

namespace oe {

enum OperationMode { OperationMode_Handheld, OperationMode_Console };
enum PerformanceMode { PerformanceMode_Normal, PerformanceMode_Boost };

enum { // that the configuration is one number for processor, graphics and memory is a guess
  PerformanceConfiguration_Boost = 0x10001,
  PerformanceConfiguration_GraphicsLow = 0x20003,
  PerformanceConfiguration_Normal = 0x20004,
};

enum { Message_OperationModeChanged = 30, Message_PerformanceModeChanged = 31 };

void Initialize();
void SetPerformanceModeChangedNotificationEnabled(bool enabled);
void SetOperationModeChangedNotificationEnabled(bool enabled);
void SetPerformanceConfiguration(PerformanceMode mode, int configuration);
int GetPerformanceConfiguration(PerformanceMode mode);
OperationMode GetOperationMode();
PerformanceMode GetPerformanceMode();
settings::LanguageCode GetDesiredLanguage();
bool TryPopNotificationMessage(uint* message);

} // namespace oe

namespace time {

Result Initialize();
Result Finalize();

} // namespace time
} // namespace nn

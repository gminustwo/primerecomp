#pragma once

#include "types.h"

namespace NHardwareContext {

enum EMode : char { kM_Handheld, kM_Console };

// By the graphics processor's clock; the names are guesses.
enum EPerformanceConfig : char { kPC_Default, kPC_Lowest, kPC_Low, kPC_Highest };

struct SClockRates {
  SClockRates();
  SClockRates(uint processor, uint graphics, uint memory);

  // In MHz.
  uint mProcessor;
  uint mGraphics;
  uint mMemory;
};
CHECK_SIZEOF(SClockRates, 0xc);

// Two letters: C(onsole) or H(andheld), then N(ormal) or B(oost).
struct SHardwareCode {
  SHardwareCode(char mode, char performance);

  char mMode;
  char mPerformance;
};
CHECK_SIZEOF(SHardwareCode, 2);

} // namespace NHardwareContext

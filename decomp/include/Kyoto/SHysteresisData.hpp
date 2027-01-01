#pragma once

#include "types.h"

// A value in whole steps that turns around only after half a step. The names are guesses.
struct SHysteresisData {
  float Update(float value);

  float mStep;
  bool mIsRising;
  int mSteps;
};
CHECK_SIZEOF(SHysteresisData, 0xc);

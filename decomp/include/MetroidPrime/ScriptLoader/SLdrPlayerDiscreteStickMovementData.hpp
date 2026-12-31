#pragma once

#include "types.h"

// How far the stick has to go for each speed. Nothing in this game loads it; the fields' names are guesses.
struct SLdrPlayerDiscreteStickMovementData {
  float mSprint;
  float mRun;
  float mJog;
  float mWalk;
};
CHECK_SIZEOF(SLdrPlayerDiscreteStickMovementData, 0x10);

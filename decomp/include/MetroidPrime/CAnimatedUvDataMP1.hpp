#pragma once

#include "types.h"

class CRandom16;
struct SLdrMinMaxDouble;

// How a model's moving texture coordinates begin. The names of the fields are guesses.
class CAnimatedUvDataMP1 {
public:
  enum EAllowPause { kAP_No, kAP_Yes };

  static CAnimatedUvDataMP1 FromScriptData(CRandom16& random, const SLdrMinMaxDouble& rate,
                                           const SLdrMinMaxDouble& time, EAllowPause pause);

  float mRate;
  float mRatePaused;
  float mTime;
};
CHECK_SIZEOF(CAnimatedUvDataMP1, 0xc);

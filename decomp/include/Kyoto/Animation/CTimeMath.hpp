#pragma once

#include "types.h"

// Times of animations are frames of 1/60 of a second ("native"), kept to whole parts of a frame so that they add up the
// same everywhere.
class CTimeMath {
public:
  // The game inlines these; the names are guesses.
  static inline float Round(float time) {
    return skNativePrecisionIntInv32 * __builtin_floorf(skNativePrecisionInt32 * time + 0.5f);
  }
  static inline double Round(double time) {
    return skNativePrecisionIntInv64 * __builtin_floor(skNativePrecisionInt64 * time + 0.5);
  }

  static const float skNativeRate32; // frames a second
  static const float skNativePrecisionIntInv32;
  static const float skNativePrecisionScale32; // parts a second
  static const float skNativePrecisionInt32;   // parts of a frame
  static const float skNativeRateInv32;
  static const double skNativeRate64;
  static const double skNativePrecisionIntInv64;
  static const double skNativePrecisionScale64;
  static const double skNativePrecisionInt64;
  static const double skNativeRateInv64;
  static const float skEventStreamPrecisionIntInv32;
  static const float skEventStreamPrecisionInt32;
  static const float skMaxAnimRateNative;
  static const float skMinAnimRateNative;
  static const float skMinAnimRateNativeInv;
  static const float skMaxAnimRateNativeInv;
};

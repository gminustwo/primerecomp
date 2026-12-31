#pragma once

#include "types.h"

// Times of animations are kept to whole parts of a second, so that they add up the same everywhere. The rest of the class
// isn't known.
class CAnimTime {
public:
  // The game inlines these; the names are guesses, except the constants'.
  inline CAnimTime() : mTime(0.0) {}
  explicit inline CAnimTime(float seconds) : mTime(__builtin_floor(skNativeAnimRate * double(seconds) + 0.5)) {}
  inline float GetSeconds() const {
    return float(skSecondsPrecisionInv * __builtin_floor(mTime * skAnimTimeToSeconds * skSecondsPrecision + 0.5));
  }
  inline CAnimTime& operator+=(const CAnimTime& other) { mTime += other.mTime; return *this; }
  inline CAnimTime& operator-=(const CAnimTime& other) { mTime -= other.mTime; return *this; }
  inline bool operator>=(const CAnimTime& other) const { return mTime >= other.mTime; }
  inline bool IsNegative() const { return mTime < 0.0; }

  static inline float RoundSeconds(float seconds) {
    return float(skSecondsPrecisionInv * __builtin_floor(skSecondsPrecision * double(seconds) + 0.5));
  }

  static const double skNativeAnimRate; // units of mTime in a second
  static const double skNativeAnimRateInv;
  static const double skNativeRate_60;
  static const double skNativeRateInv_60;
  static const double skAnimTimeToSeconds;
  static const double skNativePrecision;
  static const double skNativePrecisionInv;
  static const double skInternalAnimPrecision;
  static const double skInternalAnimPrecisionInv;
  static const double skMinTimeIncrement;
  static const double skRatePrecision;
  static const double skNativePrecisionScale;
  static const double skNativePrecisionScale_60;
  static const double skNativeToUpdatePrecision;
  static const double skUpdate60PrecisionInv;
  static const double skUpdate50PrecisionInv;
  static const double skNativeTickInv;
  static const float skMaxAnimSourceFrameRate;
  static const double skSecondsPrecision; // parts of a second
  static const double skSecondsPrecisionInv;
  static const double skRatePrecisionInv; // 1/64

private:
  double mTime;
};
CHECK_SIZEOF(CAnimTime, 0x8);

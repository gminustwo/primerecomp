#pragma once

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Animation/CTimeMath.hpp"
#include "types.h"

// How long an animation can go on: a time, for as long as one likes, or not at all. All names but the classes' and the
// constants' are guesses.
enum ETimeType : signed char { kTT_Invalid = -1, kTT_Time = 0, kTT_Infinite = 1 };

class CTime32 {
public:
  inline CTime32() {}
  constexpr CTime32(ETimeType type, float time) : mType(type), mTime(time) {}
  constexpr explicit CTime32(float time) : mType(kTT_Time), mTime(time) {}
  constexpr CTime32(const CTime32& other) : mType(other.mType), mTime(other.mTime) {}
  inline CTime32& operator=(const CTime32& other) {
    mType = other.mType;
    mTime = other.mTime;
    return *this;
  }

  inline bool IsValid() const { return mType != kTT_Invalid; }
  inline bool IsInfinite() const { return mType == kTT_Infinite; }
  inline ETimeType GetType() const { return mType; }
  inline float GetTime() const { return mTime; }
  inline void SetTime(float time) { mTime = time; }

  // Whether it isn't longer than the other one.
  inline bool IsNotLonger(const CTime32& other) const {
    if (mType == other.mType) {
      return other.mType != kTT_Time || mTime <= other.mTime;
    }
    return mType != kTT_Infinite;
  }

  static inline const CTime32& Shorter(const CTime32& a, const CTime32& b) {
    if (a.mType == b.mType) {
      return a.mType != kTT_Time || a.mTime <= b.mTime ? a : b;
    }
    if (a.IsInfinite()) {
      return b.IsValid() ? b : a;
    }
    return a;
  }

  // Not longer than this from now on.
  inline void Limit(float time) {
    if (mType != kTT_Invalid) {
      if (mType == kTT_Infinite) {
        *this = CTime32(time);
      } else {
        mTime = CMath::FastMin(mTime, time);
      }
    }
  }

  static const CTime32 sInvalid;
  static const CTime32 sInfinite;

private:
  ETimeType mType;
  float mTime;
};
CHECK_SIZEOF(CTime32, 0x8);

class CTime64 {
public:
  constexpr CTime64(ETimeType type, double time) : mType(type), mTime(time) {}

  static const CTime64 sInvalid;
  static const CTime64 sInfinite;

private:
  ETimeType mType;
  double mTime;
};
CHECK_SIZEOF(CTime64, 0x10);

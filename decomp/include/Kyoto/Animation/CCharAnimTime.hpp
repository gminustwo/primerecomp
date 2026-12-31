#pragma once

#include "types.h"

class CInputStream;
class COutputStream;

// A time in an animation that also knows which way it runs when it is 0. The names are the GameCube game's.
class CCharAnimTime {
public:
  enum EType { kT_NonZero, kT_ZeroIncreasing, kT_ZeroSteady, kT_ZeroDecreasing, kT_Infinity };

  CCharAnimTime(float time);
  CCharAnimTime(CInputStream& in);
  inline CCharAnimTime(EType type, float time) : mTime(time), mType(type) {}

  bool operator<(const CCharAnimTime& other) const;
  bool operator==(const CCharAnimTime& other) const;
  bool operator!=(const CCharAnimTime& other) const;
  bool operator>(const CCharAnimTime& other) const;
  bool operator<=(const CCharAnimTime& other) const;
  bool operator>=(const CCharAnimTime& other) const;
  float operator/(const CCharAnimTime& other) const;
  CCharAnimTime operator/(float other) const;
  CCharAnimTime operator*(const float& other) const;
  CCharAnimTime operator-(const CCharAnimTime& other) const;
  CCharAnimTime operator+(const CCharAnimTime& other) const;
  const CCharAnimTime& operator+=(const CCharAnimTime& other);
  const CCharAnimTime& operator-=(const CCharAnimTime& other);

  bool EqualsZero() const;
  bool GreaterThanZero() const;
  bool NonNegative() const;
  void PutTo(COutputStream& out) const;

  static inline CCharAnimTime Infinity() { return CCharAnimTime(kT_Infinity, 1.f); }
  static inline CCharAnimTime NegativeInfinity() { return CCharAnimTime(kT_Infinity, -1.f); }
  static inline CCharAnimTime ZeroFlat() { return CCharAnimTime(kT_ZeroSteady, 0.f); }

  inline float GetSeconds() const { return mTime; }

private:
  inline int ZeroOrdering() const {
    if (mType == kT_ZeroDecreasing) {
      return -1;
    }
    return mType == kT_ZeroSteady ? 0 : 1;
  }
  static inline EType ZeroTypeFromOrdering(int ordering) {
    if (ordering == -1) {
      return kT_ZeroDecreasing;
    }
    return ordering == 0 ? kT_ZeroSteady : kT_ZeroIncreasing;
  }
  inline CCharAnimTime ZeroSignScale(float scale) const {
    if (scale > 0.f) {
      return *this;
    }
    if (scale < 0.f) {
      return CCharAnimTime(ZeroTypeFromOrdering(-ZeroOrdering()), 0.f);
    }
    return ZeroFlat();
  }

  float mTime;
  EType mType;
};
CHECK_SIZEOF(CCharAnimTime, 8);

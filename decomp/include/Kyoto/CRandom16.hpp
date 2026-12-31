#pragma once

#include "types.h"

class CVector2f;
class CVector3f;

class CRandom16 {
public:
  CRandom16(uint seed);

  int Next();
  // Both ends can come up.
  int RangeI(int min, int max);
  // From 0 up to 1.
  float Float();
  float RangeF(float min, float max);
  float RangeDelta(float base, float range);
  CVector2f GetVector2f();
  CVector3f GetVector3f();
  void GetVector2f(CVector2f* out);
  void GetVector3f(CVector3f* out);

  uint GetSeed() const { return mSeed; }
  // The number itself, not the next one; the name is a guess.
  inline float GetFloat() const { return static_cast< float >(mSeed & 0xfffffff) * skRangeMult; }
  void SetSeed(uint seed) { mSeed = seed; }

  static const float skRangeMult; // turns 28 bits into a number from 0 to 1

private:
  // Name is a guess: always inlined.
  inline uint Advance() {
    mSeed = mSeed * 0x41c64e6d + 0x3039;
    return mSeed;
  }
  inline float AdvanceFloat() {
    return static_cast< float >(Advance() & 0xfffffff) * (1.f / 268435456.f);
  }

  uint mSeed;
};
CHECK_SIZEOF(CRandom16, 0x4);

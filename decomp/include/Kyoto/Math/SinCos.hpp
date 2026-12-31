#pragma once

#include "Kyoto/Math/CMath.hpp"
#include "Simd.hpp"

// Into -pi to pi. The name is a guess, like the others here: always inlined.
static inline float WrapAngleF(float radians) {
  if (!(__builtin_fabsf(radians) <= CMath::skPi)) {
    const float twoPi = 6.2831855f;
    radians -= float(int(radians * (1.f / twoPi))) * twoPi;
    const float wrapped = CMath::FastFSel(-CMath::skPi - radians, radians + twoPi, radians);
    radians = CMath::FastFSel(radians - CMath::skPi, radians - twoPi, wrapped);
  }
  return radians;
}

// Two parabolas instead of CMath::FastSinR's series, of an angle that is wrapped already.
static inline float RoughSinF(float radians) {
  const float v = radians * 1.2732395f - (radians * 0.4052847f) * __builtin_fabsf(radians);
  return v + (v * __builtin_fabsf(v) - v) * 0.225f;
}
static inline float RoughCosF(float radians) { return RoughSinF(WrapAngleF(radians + 1.5707964f)); }

// Name is a guess: inlined where the game builds rotations from angles. The quick sine and cosine,
// made exactly as long as they should be together.
struct SSinCos {
  inline explicit SSinCos(float radians)
  : mSin(CMath::FastSinR(radians)), mCos(CMath::FastCosR(radians)) {}

  inline void Normalize() {
    const float32x2_t squared = vset_lane_f32(mSin * mSin + mCos * mCos, vdup_n_f32(1.f), 0);
    const float32x2_t estimate = vrsqrte_f32(squared);
    const float32x2_t inverse =
        vmul_f32(estimate, vrsqrts_f32(squared, vmul_f32(estimate, estimate)));
    mSin = mSin * vget_lane_f32(inverse, 0);
    mCos = mCos * vget_lane_f32(inverse, 0);
  }

  float mSin;
  float mCos;
};

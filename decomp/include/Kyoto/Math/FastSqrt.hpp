#pragma once

#include "Simd.hpp"

// Name is a guess: inlined where the game wants a quick square root. One refinement step instead of
// CMath::SqrtF's two; 0 for zero and below.
inline float FastSqrtF(float v) {
  const float32x2_t value = vset_lane_f32(v, vdup_n_f32(1.f), 0);
  const float32x2_t estimate = vrsqrte_f32(value);
  const float32x2_t inverse =
      vmul_f32(estimate, vrsqrts_f32(value, vmul_f32(estimate, estimate)));
  const uint32x2_t masked = vbic_u32(vreinterpret_u32_f32(inverse), vclez_f32(value));
  return v * vget_lane_f32(vreinterpret_f32_u32(masked), 0);
}

// The same for one over it, only for more than zero.
inline float FastInvSqrtF(float v) {
  const float32x2_t value = vset_lane_f32(v, vdup_n_f32(1.f), 0);
  const float32x2_t estimate = vrsqrte_f32(value);
  return vget_lane_f32(vmul_f32(estimate, vrsqrts_f32(value, vmul_f32(estimate, estimate))), 0);
}

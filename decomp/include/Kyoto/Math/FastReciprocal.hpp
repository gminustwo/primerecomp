#pragma once

#include "Simd.hpp"

// Only the first estimate. The name is a guess.
inline float ReciprocalEstimateF(float v) {
  return vget_lane_f32(vrecpe_f32(vset_lane_f32(v, vdup_n_f32(1.f), 0)), 0);
}

// Name is a guess: inlined where the game divides one by something, near enough.
inline float FastReciprocalF(float v) {
  const float32x2_t value = vset_lane_f32(v, vdup_n_f32(1.f), 0);
  float32x2_t estimate = vrecpe_f32(value);
  estimate = vmul_f32(estimate, vrecps_f32(estimate, value));
  estimate = vmul_f32(estimate, vrecps_f32(estimate, value));
  return vget_lane_f32(estimate, 0);
}

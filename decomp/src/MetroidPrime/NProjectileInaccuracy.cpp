#include "MetroidPrime/NProjectileInaccuracy.hpp"

#include "Kyoto/Math/CVector3f.hpp"
#include "Simd.hpp"

// Only the processor's first estimate, good to about 1 in 256. The name is a guess.
static inline float RoughReciprocal(float v) {
  return vget_lane_f32(vrecpe_f32(vset_lane_f32(v, vdup_n_f32(1.f), 0)), 0);
}

void NProjectileInaccuracy::update_velocity_from_vector_to_intersect_change(const CVector3f& from, const CVector3f& to,
                                                                            const float& gravity, CVector3f& velocity) {
  float time = 0.f;
  if (from.GetX() != 0.f) {
    velocity.SetX(velocity.GetX() * (to.GetX() * RoughReciprocal(from.GetX())));
    time = to.GetX() * RoughReciprocal(velocity.GetX());
  }
  if (from.GetZ() != 0.f) {
    velocity.SetZ(velocity.GetZ() * (to.GetZ() * RoughReciprocal(from.GetZ())));
    if (time == 0.f) {
      time = to.GetZ() * RoughReciprocal(velocity.GetZ());
    }
  }
  velocity.SetY(to.GetY() * RoughReciprocal(time) + time * (gravity * 0.5f));
}

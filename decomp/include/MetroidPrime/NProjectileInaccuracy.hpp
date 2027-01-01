#pragma once

class CVector3f;

namespace NProjectileInaccuracy {
// Turns a velocity made to hit something at one place into one that hits something at another. Both places are seen
// from the start.
void update_velocity_from_vector_to_intersect_change(const CVector3f& from, const CVector3f& to, const float& gravity,
                                                     CVector3f& velocity);
} // namespace NProjectileInaccuracy

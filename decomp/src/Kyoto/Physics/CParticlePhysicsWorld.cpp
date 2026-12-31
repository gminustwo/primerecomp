#include "Kyoto/Physics/CParticlePhysicsWorld.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"

const CPhysicsWorld* CParticlePhysicsWorld::spPhysicsWorlds[7];

// normal is that of what is met, position where the sphere's center is then, remaining the part of the way that is left.
bool CParticlePhysicsWorld::GetSweptCollision(const CSphere& sphere, const CVector3f& move, CVector3f& normal,
                                              CVector3f& position, float& remaining) const {
  [[clang::no_destroy]] static const CPassAllCollisionFilter skFilter;
  if (!move.IsNormalizable()) {
    return false;
  }
  CCollisionInfoList collisions;
  CVector3f direction = move;
  const float length = direction.NormalizeWithMagnitude();
  float distance = length;
  if (NPhysicsCollision::GetSweptCollision(*spPhysicsWorlds[mIndex], sphere, skFilter,
                                           CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()),
                                           distance, collisions) != NCollisionRayCast::kRR_Hit) {
    return false;
  }
  const CCollisionContact& contact = collisions.GetInfo(0).GetImpact(collisions, 0).GetOtherContact(kInvalidUniqueId);
  position = sphere.GetCenter() + direction * distance;
  remaining = (length - distance) * FastReciprocalF(length);
  normal = contact.GetNormal();
  return true;
}

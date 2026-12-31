#include "MetroidPrime/NAudioEvaluatorUtils.hpp"

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"

namespace NAudioEvaluatorUtils {

// What is within a quarter of a meter of the start doesn't count.
bool IsSoundPathObstructed(const CPhysicsWorld& world, const CVector3f& start, const CVector3f& end,
                           const ICollisionFilter& filter) {
  CVector3f direction = start - end;
  if (!direction.IsNormalizable()) {
    return false;
  }
  const float distance = direction.NormalizeWithMagnitude();
  const CFixedLengthRay ray(end, CUnitVector3f(direction), distance - 0.25f);
  NPhysicsTypes::CPhysicsNearList nearList;
  static const CCollisionFilterList sFilters(0x10);
  [[clang::no_destroy]] static const CIncludeCollisionFilter sNearFilter(sFilters);
  NPhysicsCollision::FindOverlap(world, ray, kInvalidPhysicsObjectId, sNearFilter, nearList);
  return NPhysicsCollision::RayIntersection_Boolean(world, nearList, ray, filter,
                                                    NCollisionRayCast::kBT_Unknown0) != 0;
}

} // namespace NAudioEvaluatorUtils

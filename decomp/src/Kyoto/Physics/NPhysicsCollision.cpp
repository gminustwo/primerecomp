#include "Kyoto/Physics/NPhysicsCollision.hpp"

#include "Collision/CCollidableAABox.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/CPhysicsState.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "rstl/memory_array.hpp"

namespace NPhysicsCollision {
static const float kSqrtHalf = 0.70710683f;
static const float kSqrtThird = 0.57735032f;

// The directions that CalculateOffsetToSafeCollisionPoint tries: only up, all but up, and all.
static const CUnitVector3f skUpDirections[] = {
    CUnitVector3f(0.f, 1.f, 0.f),
    CUnitVector3f(kSqrtHalf, kSqrtHalf, 0.f),
    CUnitVector3f(-kSqrtHalf, kSqrtHalf, 0.f),
    CUnitVector3f(0.f, kSqrtHalf, kSqrtHalf),
    CUnitVector3f(0.f, kSqrtHalf, -kSqrtHalf),
};
static const CUnitVector3f skOtherDirections[] = {
    CUnitVector3f(0.f, 0.f, 1.f),
    CUnitVector3f(0.f, 0.f, -1.f),
    CUnitVector3f(-1.f, 0.f, 0.f),
    CUnitVector3f(1.f, 0.f, 0.f),
    CUnitVector3f(0.f, -1.f, 0.f),
    CUnitVector3f(-kSqrtHalf, -kSqrtHalf, 0.f),
    CUnitVector3f(kSqrtHalf, -kSqrtHalf, 0.f),
    CUnitVector3f(kSqrtHalf, 0.f, kSqrtHalf),
    CUnitVector3f(-kSqrtHalf, 0.f, -kSqrtHalf),
    CUnitVector3f(-kSqrtHalf, 0.f, kSqrtHalf),
    CUnitVector3f(kSqrtHalf, 0.f, -kSqrtHalf),
    CUnitVector3f(0.f, -kSqrtHalf, -kSqrtHalf),
    CUnitVector3f(0.f, -kSqrtHalf, kSqrtHalf),
    CUnitVector3f(kSqrtThird, kSqrtThird, kSqrtThird),
    CUnitVector3f(-kSqrtThird, kSqrtThird, kSqrtThird),
    CUnitVector3f(kSqrtThird, -kSqrtThird, kSqrtThird),
    CUnitVector3f(-kSqrtThird, -kSqrtThird, kSqrtThird),
    CUnitVector3f(kSqrtThird, kSqrtThird, -kSqrtThird),
    CUnitVector3f(-kSqrtThird, kSqrtThird, -kSqrtThird),
    CUnitVector3f(kSqrtThird, -kSqrtThird, -kSqrtThird),
    CUnitVector3f(-kSqrtThird, -kSqrtThird, -kSqrtThird),
};
static const CUnitVector3f skAllDirections[] = {
    CUnitVector3f(0.f, 0.f, 1.f),
    CUnitVector3f(0.f, 0.f, -1.f),
    CUnitVector3f(-1.f, 0.f, 0.f),
    CUnitVector3f(1.f, 0.f, 0.f),
    CUnitVector3f(0.f, 1.f, 0.f),
    CUnitVector3f(0.f, -1.f, 0.f),
    CUnitVector3f(kSqrtHalf, kSqrtHalf, 0.f),
    CUnitVector3f(-kSqrtHalf, -kSqrtHalf, 0.f),
    CUnitVector3f(-kSqrtHalf, kSqrtHalf, 0.f),
    CUnitVector3f(kSqrtHalf, -kSqrtHalf, 0.f),
    CUnitVector3f(kSqrtHalf, 0.f, kSqrtHalf),
    CUnitVector3f(-kSqrtHalf, 0.f, -kSqrtHalf),
    CUnitVector3f(-kSqrtHalf, 0.f, kSqrtHalf),
    CUnitVector3f(kSqrtHalf, 0.f, -kSqrtHalf),
    CUnitVector3f(0.f, kSqrtHalf, kSqrtHalf),
    CUnitVector3f(0.f, -kSqrtHalf, -kSqrtHalf),
    CUnitVector3f(0.f, -kSqrtHalf, kSqrtHalf),
    CUnitVector3f(0.f, kSqrtHalf, -kSqrtHalf),
    CUnitVector3f(kSqrtThird, kSqrtThird, kSqrtThird),
    CUnitVector3f(-kSqrtThird, kSqrtThird, kSqrtThird),
    CUnitVector3f(kSqrtThird, -kSqrtThird, kSqrtThird),
    CUnitVector3f(-kSqrtThird, -kSqrtThird, kSqrtThird),
    CUnitVector3f(kSqrtThird, kSqrtThird, -kSqrtThird),
    CUnitVector3f(-kSqrtThird, kSqrtThird, -kSqrtThird),
    CUnitVector3f(kSqrtThird, -kSqrtThird, -kSqrtThird),
    CUnitVector3f(-kSqrtThird, -kSqrtThird, -kSqrtThird),
};
// How far they are tried.
static const float skDistances[] = {0.01f, 0.015f, 0.02f, 0.03f, 0.045f, 0.065f, 0.095f, 0.14f, 0.21f, 0.315f, 0.47f,
                                    0.705f, 1.055f, 1.58f, 2.37f, 3.f, 4.f, 5.f, 6.f, 7.f, 8.f};
static const int kNumUpDirections = sizeof(skUpDirections) / sizeof(skUpDirections[0]);
static const int kNumOtherDirections = sizeof(skOtherDirections) / sizeof(skOtherDirections[0]);
static const int kNumDirections = sizeof(skAllDirections) / sizeof(skAllDirections[0]);
static const int kNumDistances = sizeof(skDistances) / sizeof(skDistances[0]);

static inline const CPhysicsState& get_simulation_state(const CPhysicsWorld& world, const TPhysicsObjectId& id) {
  return static_cast< const CPhysicsSimulationObject* >(world.GetPhysicsObjectById(id))->GetSimulationState();
}

void FindOverlap(const CPhysicsWorld& world, const CAABox& box, const TPhysicsObjectId& self,
                 NPhysicsTypes::CPhysicsNearList& nearList) {
  world.GetBroadPhase().FindOverlap(box, self, nearList);
}

void FindOverlap(const CPhysicsWorld& world, const CFixedLengthRay& ray, const TPhysicsObjectId& self,
                 NPhysicsTypes::CPhysicsNearList& nearList) {
  world.GetBroadPhase().FindOverlap(ray, self, nearList);
}

void FindOverlap(const CPhysicsWorld& world, const CAABox& box, const TPhysicsObjectId& self,
                 const ICollisionFilter& materialFilter, NPhysicsTypes::CPhysicsNearList& nearList) {
  world.GetBroadPhase().FindOverlap(box, self, materialFilter, nearList);
}

void FindOverlap(const CPhysicsWorld& world, const CFixedLengthRay& ray, const TPhysicsObjectId& self,
                 const ICollisionFilter& materialFilter, NPhysicsTypes::CPhysicsNearList& nearList) {
  world.GetBroadPhase().FindOverlap(ray, self, materialFilter, nearList);
}

NCollisionRayCast::ERayResult RayIntersection(const CPhysicsWorld& world, const CFixedLengthRay& ray,
                                              const ICollisionFilter& filter, const TPhysicsObjectId& ignored,
                                              SRayResult& result) {
  return RayIntersection(world, ray, filter, ignored, NCollisionRayCast::kBT_Unknown1, result);
}

NCollisionRayCast::ERayResult RayIntersection(const CPhysicsWorld& world, const CFixedLengthRay& ray,
                                              const ICollisionFilter& filter, const TPhysicsObjectId& ignored,
                                              NCollisionRayCast::EBackfacingTris backfacing, SRayResult& result) {
  NPhysicsTypes::CPhysicsNearList nearList;
  world.GetBroadPhase().FindOverlap(ray, ignored, nearList);
  return RayIntersection(world, nearList, ray, filter, backfacing, result);
}

NCollisionRayCast::ERayResult RayIntersection(const CPhysicsWorld& world,
                                              const NPhysicsTypes::CPhysicsNearList& nearList,
                                              const CFixedLengthRay& ray, const ICollisionFilter& filter,
                                              NCollisionRayCast::EBackfacingTris backfacing, SRayResult& result) {
  CFixedLengthRay left = ray; // up to what it met so far
  float distance = ray.GetLength();
  CUnitVector3f normal = static_cast< const CUnitVector3f& >(CVector3f::skUpVector);
  CCollisionMaterial material = CCollisionMaterial::DefaultCollisionMaterial();
  for (NPhysicsTypes::CPhysicsNearList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    const CPhysicsObject* object = world.GetPhysicsObjectById(*it);
    if (object == nullptr) {
      continue;
    }
    const CCollidableObject& collidable = *object->GetState().GetCollisionObject();
    const NCollisionRayCast::ERayResult met =
        collidable.RayCast(object->GetTransform(), ray, filter, backfacing, distance, normal, material);
    if (met != NCollisionRayCast::kRR_Miss && distance < left.GetLength()) {
      result.x0_ = met;
      result.mDistance = distance;
      result.mScriptObjectId = object->GetScriptObjectId();
      result.mObjectId = object->GetId();
      result.mNormal = normal;
      result.mMaterial = material;
      if (__builtin_fabsf(distance) < 0.00001f) {
        break;
      }
      left = CFixedLengthRay(ray.GetStart(), ray.GetDirection(), distance);
    }
  }
  return result.x0_;
}

NCollisionRayCast::ERayResult RayIntersection(const CPhysicsWorld& world, const CFixedLengthRay& ray,
                                              const ICollisionFilter& filter, SRayResult& result) {
  return RayIntersection(world, ray, filter, kInvalidPhysicsObjectId, result);
}

NCollisionRayCast::ERayResult RayIntersection(const CPhysicsWorld& world, const CFixedLengthRay& ray,
                                              const ICollisionFilter& filter,
                                              NCollisionRayCast::EBackfacingTris backfacing, SRayResult& result) {
  return RayIntersection(world, ray, filter, kInvalidPhysicsObjectId, backfacing, result);
}

NCollisionRayCast::ERayResult RayIntersection(const CPhysicsWorld& world,
                                              const NPhysicsTypes::CPhysicsNearList& nearList,
                                              const CFixedLengthRay& ray, const ICollisionFilter& filter,
                                              SRayResult& result) {
  return RayIntersection(world, nearList, ray, filter, NCollisionRayCast::kBT_Unknown1, result);
}

NCollisionRayCast::ERayResult RayIntersection_Boolean(const CPhysicsWorld& world, const CFixedLengthRay& ray,
                                                      const ICollisionFilter& filter,
                                                      const TPhysicsObjectId& ignored) {
  NPhysicsTypes::CPhysicsNearList nearList;
  world.GetBroadPhase().FindOverlap(ray, ignored, nearList);
  return RayIntersection_Boolean(world, nearList, ray, filter);
}

NCollisionRayCast::ERayResult RayIntersection_Boolean(const CPhysicsWorld& world,
                                                      const NPhysicsTypes::CPhysicsNearList& nearList,
                                                      const CFixedLengthRay& ray, const ICollisionFilter& filter) {
  return RayIntersection_Boolean(world, nearList, ray, filter, NCollisionRayCast::kBT_Unknown1);
}

NCollisionRayCast::ERayResult RayIntersection_Boolean(const CPhysicsWorld& world,
                                                      const NPhysicsTypes::CPhysicsNearList& nearList,
                                                      const CFixedLengthRay& ray, const ICollisionFilter& filter,
                                                      NCollisionRayCast::EBackfacingTris backfacing) {
  float distance = ray.GetLength();
  CUnitVector3f normal = static_cast< const CUnitVector3f& >(CVector3f::skUpVector);
  CCollisionMaterial material = CCollisionMaterial::DefaultCollisionMaterial();
  for (NPhysicsTypes::CPhysicsNearList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    const CPhysicsObject* object = world.GetPhysicsObjectById(*it);
    if (object == nullptr) {
      continue;
    }
    const CCollidableObject& collidable = *object->GetState().GetCollisionObject();
    const NCollisionRayCast::ERayResult met =
        collidable.RayCast(object->GetTransform(), ray, filter, backfacing, distance, normal, material);
    if (met != NCollisionRayCast::kRR_Miss && distance < ray.GetLength()) {
      return met;
    }
  }
  return NCollisionRayCast::kRR_Miss;
}

bool GetCollision(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                  const NPhysicsTypes::CPhysicsNearList& nearList, const ICollisionFilter& filter,
                  CCollisionInfoList& list) {
  bool touches = false;
  for (NPhysicsTypes::CPhysicsNearList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    const CPhysicsState& other = world.GetPhysicsObjectById(*it)->GetState();
    touches |= CCollidableObject::GetCollision(object, xf, *other.GetCollisionObject(), other.GetTransform(), filter,
                                               list);
  }
  return touches;
}

bool GetCollision(const CPhysicsWorld& world, const CAABox& box, const NPhysicsTypes::CPhysicsNearList& nearList,
                  const ICollisionFilter& filter, CCollisionInfoList& list) {
  const CCollidableAABox object(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(), box);
  return GetCollision(world, object, CTransform4f::skIdentity, nearList, filter, list);
}

bool GetCollisionWithWorld(const CPhysicsWorld& world, TPhysicsObjectId id, const ICollisionFilter& filter,
                           CCollisionInfoList& list) {
  return GetCollisionWithWorld(world, id, filter, CPassAllCollisionFilter(), list);
}

bool GetCollisionWithWorld(const CPhysicsWorld& world, TPhysicsObjectId id, const ICollisionFilter& filter,
                           const ICollisionFilter& materialFilter, CCollisionInfoList& list) {
  const CPhysicsObject* object = world.GetPhysicsObjectById(id);
  if (object == nullptr) {
    return false;
  }
  const rstl::ncrc_ptr< CCollidableObject > collidable = object->GetState().GetCollisionObject();
  const CTransform4f xf = object->GetState().GetTransform();
  return GetCollisionWithWorld(world, *collidable, xf, filter, materialFilter, id, list);
}

bool GetCollisionWithWorld(const CPhysicsWorld& world, TPhysicsObjectId id, const CTransform4f& xf,
                           const ICollisionFilter& filter, CCollisionInfoList& list) {
  return GetCollisionWithWorld(world, id, xf, filter, CPassAllCollisionFilter(), list);
}

bool GetCollisionWithWorld(const CPhysicsWorld& world, TPhysicsObjectId id, const CTransform4f& xf,
                           const ICollisionFilter& filter, const ICollisionFilter& materialFilter,
                           CCollisionInfoList& list) {
  const CPhysicsObject* object = world.GetPhysicsObjectById(id);
  if (object == nullptr) {
    return false;
  }
  const rstl::ncrc_ptr< CCollidableObject > collidable = object->GetState().GetCollisionObject();
  return GetCollisionWithWorld(world, *collidable, xf, filter, materialFilter, id, list);
}

bool GetCollisionWithWorld(const CPhysicsWorld& world, const CAABox& box, const ICollisionFilter& filter,
                           CCollisionInfoList& list) {
  NPhysicsTypes::CPhysicsNearList nearList;
  world.GetBroadPhase().FindOverlap(box, kInvalidPhysicsObjectId, filter, nearList);
  return GetCollision(world, box, nearList, filter, list);
}

bool GetCollisionWithWorld(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                           const ICollisionFilter& filter, CCollisionInfoList& list) {
  return GetCollisionWithWorld(world, object, xf, filter, CPassAllCollisionFilter(), list);
}

bool GetCollisionWithWorld(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                           const ICollisionFilter& filter, const ICollisionFilter& materialFilter,
                           const TPhysicsObjectId& ignored, CCollisionInfoList& list) {
  NPhysicsTypes::CPhysicsNearList nearList;
  world.GetBroadPhase().FindOverlap(object.GetTransformedAABox(xf), ignored, materialFilter, nearList);
  return GetCollision(world, object, xf, nearList, filter, list);
}

bool GetCollisionWithWorld(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                           const ICollisionFilter& filter, const ICollisionFilter& materialFilter,
                           CCollisionInfoList& list) {
  return GetCollisionWithWorld(world, object, xf, filter, materialFilter, kInvalidPhysicsObjectId, list);
}

typedef rstl::memory_array< const CUnitVector3f > direction_array;

// Tries the directions, all of them at each distance. The name is a guess.
static rstl::optional_object< CVector3f >
find_offset_to_safe_point(const CPhysicsWorld& world, TPhysicsObjectId id, const CCollidableObject& object,
                          const CTransform4f& xf, const ICollisionFilter& filter, direction_array directions,
                          float maxDistance) {
  rstl::optional_object< CVector3f > result;
  CTransform4f moved = xf;
  const CVector3f origin = xf.GetTranslation();
  const CAABox bounds = object.GetTransformedAABox(moved);
  const CVector3f center = bounds.GetCenterPoint();
  const CAABox reach = bounds.MakePaddedAABox(CVector3f::skOneVector * maxDistance);
  NPhysicsTypes::CPhysicsNearList nearList;
  world.GetBroadPhase().FindOverlap(reach, id, nearList);
  if (!GetCollision_Boolean(world, object, moved, nearList, filter)) {
    result = CVector3f::skZeroVector;
    return result;
  }
  const CVector3f halfExtent = (bounds.GetMaxPoint() - bounds.GetMinPoint()) * 0.5f;
  float smallest = halfExtent.GetX() < halfExtent.GetY() ? halfExtent.GetX() : halfExtent.GetY();
  smallest = smallest < halfExtent.GetZ() ? smallest : halfExtent.GetZ();
  bool found = false;
  for (int i = 0; i < kNumDistances; ++i) {
    const float distance = skDistances[i];
    if (!(distance < maxDistance)) {
      break;
    }
    for (ulong j = 0; j < ulong(directions.size()) && !found; ++j) {
      const CUnitVector3f direction = directions[j];
      const CFixedLengthRay ray(center, direction, distance);
      // Beyond its own size it could end up behind a wall.
      if (!(distance < smallest) &&
          RayIntersection_Boolean(world, nearList, ray, filter) != NCollisionRayCast::kRR_Miss) {
        continue;
      }
      const CVector3f offset = direction * distance;
      moved.SetTranslation(origin + offset);
      if (!GetCollision_Boolean(world, object, moved, nearList, filter)) {
        result = offset;
        found = true;
      }
    }
  }
  return result;
}

rstl::optional_object< CVector3f > CalculateOffsetToSafeCollisionPoint(const CPhysicsWorld& world,
                                                                       const CPhysicsObject& object,
                                                                       const CTransform4f& xf, float maxDistance) {
  return CalculateOffsetToSafeCollisionPoint(world, object.GetId(), *object.GetState().GetCollisionObject(), xf,
                                             *object.GetState().GetCollisionFilter(), maxDistance);
}

rstl::optional_object< CVector3f > CalculateOffsetToSafeCollisionPoint(const CPhysicsWorld& world,
                                                                       TPhysicsObjectId id,
                                                                       const CCollidableObject& object,
                                                                       const CTransform4f& xf,
                                                                       const ICollisionFilter& filter,
                                                                       float maxDistance) {
  return find_offset_to_safe_point(world, id, object, xf, filter, direction_array(skAllDirections, kNumDirections),
                                   maxDistance);
}

rstl::optional_object< CVector3f > CalculateOffsetToSafeCollisionPointWithUpAsLastResort(const CPhysicsWorld& world,
                                                                                         const CPhysicsObject& object,
                                                                                         const CTransform4f& xf,
                                                                                         float maxDistance) {
  return CalculateOffsetToSafeCollisionPointWithUpAsLastResort(
      world, object.GetId(), *object.GetState().GetCollisionObject(), xf, *object.GetState().GetCollisionFilter(),
      maxDistance);
}

rstl::optional_object< CVector3f >
CalculateOffsetToSafeCollisionPointWithUpAsLastResort(const CPhysicsWorld& world, TPhysicsObjectId id,
                                                      const CCollidableObject& object, const CTransform4f& xf,
                                                      const ICollisionFilter& filter, float maxDistance) {
  rstl::optional_object< CVector3f > result =
      find_offset_to_safe_point(world, id, object, xf, filter,
                                direction_array(skOtherDirections, kNumOtherDirections), maxDistance);
  if (!result.valid()) {
    result =
        find_offset_to_safe_point(world, id, object, xf, filter,
                                  direction_array(skUpDirections, kNumUpDirections), maxDistance);
  }
  return result;
}

bool GetCollision_Boolean(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                          const NPhysicsTypes::CPhysicsNearList& nearList, const ICollisionFilter& filter) {
  for (NPhysicsTypes::CPhysicsNearList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    if (GetCollision_Boolean(object, xf, *world.GetPhysicsObjectById(*it), filter)) {
      return true;
    }
  }
  return false;
}

bool GetCollisionWithWorld_Boolean(const CPhysicsWorld& world, const CCollidableObject& object,
                                   const CTransform4f& xf, const ICollisionFilter& filter) {
  return GetCollisionWithWorld_Boolean(world, object, xf, filter, CPassAllCollisionFilter());
}

bool GetCollisionWithWorld_Boolean(const CPhysicsWorld& world, const CCollidableObject& object,
                                   const CTransform4f& xf, const ICollisionFilter& filter,
                                   const ICollisionFilter& materialFilter) {
  NPhysicsTypes::CPhysicsNearList nearList;
  world.GetBroadPhase().FindOverlap(object.GetTransformedAABox(xf), kInvalidPhysicsObjectId, materialFilter,
                                    nearList);
  return GetCollision_Boolean(world, object, xf, nearList, filter);
}

bool GetCollisionWithWorld_Boolean(const CPhysicsWorld& world, const CAABox& box, const ICollisionFilter& filter) {
  const CCollidableAABox object(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(), box);
  return GetCollisionWithWorld_Boolean(world, object, CTransform4f::skIdentity, filter);
}

bool GetCollisionWithWorld_Boolean(const CPhysicsWorld& world, const CSphere& sphere,
                                   const ICollisionFilter& filter) {
  const CCollidableSphere object(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(), sphere,
                                 CCollidableSphere::kTB_Unknown0);
  return GetCollisionWithWorld_Boolean(world, object, CTransform4f::skIdentity, filter);
}

bool GetCollision_Boolean(const CCollidableObject& object, const CTransform4f& xf, const CPhysicsObject& other,
                          const ICollisionFilter& filter) {
  return CCollidableObject::GetCollision_Boolean(object, xf, *other.GetState().GetCollisionObject(),
                                                 other.GetState().GetTransform(), filter);
}

bool GetCollision_Boolean(const CAABox& box, const CPhysicsObject& other, const ICollisionFilter& filter) {
  const CCollidableAABox object(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(), box);
  return GetCollision_Boolean(object, CTransform4f::skIdentity, other, filter);
}

bool GetSweptCollision_Boolean(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                               const NPhysicsTypes::CPhysicsNearList& nearList, const ICollisionFilter& filter,
                               const CUnitVector3f& direction, float& distance) {
  NCollisionRayCast::ERayResult result = NCollisionRayCast::kRR_Miss;
  for (NPhysicsTypes::CPhysicsNearList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    const CPhysicsObject* other = world.GetPhysicsObjectById(*it);
    if (other == nullptr) {
      continue;
    }
    const NCollisionRayCast::ERayResult met = CCollidableObject::GetSweptCollision_Boolean(
        object, xf, *other->GetState().GetCollisionObject(), other->GetState().GetTransform(), filter, direction,
        distance);
    if (met != NCollisionRayCast::kRR_Miss) {
      result = met;
    }
  }
  return result != NCollisionRayCast::kRR_Miss;
}

// The box around the object here and at the end of its way.
static inline CAABox get_swept_bounds(const CCollidableObject& object, const CTransform4f& xf,
                                      const CUnitVector3f& direction, float distance) {
  CAABox bounds = object.GetTransformedAABox(xf);
  const CAABox end = object.GetTransformedAABox(CTransform4f::Translate(direction * distance) * xf);
  bounds.AccumulateBounds(end.GetMinPoint());
  bounds.AccumulateBounds(end.GetMaxPoint());
  return bounds;
}

bool GetSweptCollision_Boolean(const CPhysicsWorld& world, const CCollidableObject& object, const CTransform4f& xf,
                               const ICollisionFilter& filter, const ICollisionFilter& materialFilter,
                               const TPhysicsObjectId& ignored, const CUnitVector3f& direction, float& distance) {
  const CAABox bounds = get_swept_bounds(object, xf, direction, distance);
  NPhysicsTypes::CPhysicsNearList nearList;
  world.GetBroadPhase().FindOverlap(bounds, ignored, materialFilter, nearList);
  return GetSweptCollision_Boolean(world, object, xf, nearList, filter, direction, distance);
}

bool GetSweptCollision_Boolean(const CPhysicsWorld& world, const CSphere& sphere, const ICollisionFilter& filter,
                               const ICollisionFilter& materialFilter, const CUnitVector3f& direction,
                               float& distance) {
  const CCollidableSphere object(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(), sphere,
                                 CCollidableSphere::kTB_Unknown0);
  return GetSweptCollision_Boolean(world, object, CTransform4f::skIdentity, filter, materialFilter,
                                   kInvalidPhysicsObjectId, direction, distance);
}

// The game's own: the object itself is among what may be in its way.
bool GetSweptCollision_Boolean(const CPhysicsWorld& world, TPhysicsObjectId id,
                               const ICollisionFilter& materialFilter, const CUnitVector3f& direction,
                               float& distance) {
  const CPhysicsObject* object = world.GetPhysicsObjectById(id);
  if (object == nullptr) {
    return false;
  }
  const CTransform4f xf = object->GetTransform();
  return GetSweptCollision_Boolean(world, *object->GetState().GetCollisionObject(), xf,
                                   *object->GetState().GetCollisionFilter(), materialFilter, kInvalidPhysicsObjectId,
                                   direction, distance);
}

NCollisionRayCast::ERayResult GetSweptCollision(const CPhysicsWorld& world, const CCollidableObject& object,
                                                const CTransform4f& xf,
                                                const NPhysicsTypes::CPhysicsNearList& nearList,
                                                const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                float& distance, CCollisionInfoList& list) {
  NCollisionRayCast::ERayResult result = NCollisionRayCast::kRR_Miss;
  for (NPhysicsTypes::CPhysicsNearList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    const CPhysicsState& other = get_simulation_state(world, *it);
    const NCollisionRayCast::ERayResult met = CCollidableObject::GetSweptCollision(
        object, xf, *other.GetCollisionObject(), other.GetTransform(), filter, direction, list, distance);
    if (met != NCollisionRayCast::kRR_Miss) {
      result = met;
    }
  }
  return result;
}

NCollisionRayCast::ERayResult GetSweptCollision(const CPhysicsWorld& world, const CCollidableObject& object,
                                                const CTransform4f& xf, const ICollisionFilter& filter,
                                                const ICollisionFilter& materialFilter,
                                                const CUnitVector3f& direction, float& distance,
                                                CCollisionInfoList& list) {
  return GetSweptCollision(world, object, xf, filter, materialFilter, kInvalidPhysicsObjectId, direction, distance,
                           list);
}

NCollisionRayCast::ERayResult GetSweptCollision(const CPhysicsWorld& world, const CCollidableObject& object,
                                                const CTransform4f& xf, const ICollisionFilter& filter,
                                                const ICollisionFilter& materialFilter,
                                                const TPhysicsObjectId& ignored, const CUnitVector3f& direction,
                                                float& distance, CCollisionInfoList& list) {
  const CAABox bounds = object.GetTransformedAABox(xf);
  NPhysicsTypes::CPhysicsNearList nearList;
  world.GetBroadPhase().FindSweptOverlap(bounds, direction * distance, ignored, materialFilter, nearList);
  return GetSweptCollision(world, object, xf, nearList, filter, direction, distance, list);
}

NCollisionRayCast::ERayResult GetSweptCollision(const CPhysicsWorld& world, const CSphere& sphere,
                                                const ICollisionFilter& filter,
                                                const ICollisionFilter& materialFilter,
                                                const TPhysicsObjectId& ignored, const CUnitVector3f& direction,
                                                float& distance, CCollisionInfoList& list) {
  const CCollidableSphere object(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(), sphere,
                                 CCollidableSphere::kTB_Unknown0);
  return GetSweptCollision(world, object, CTransform4f::skIdentity, filter, materialFilter, ignored, direction,
                           distance, list);
}

NCollisionRayCast::ERayResult GetSweptCollision(const CPhysicsWorld& world, const CSphere& sphere,
                                                const ICollisionFilter& filter,
                                                const ICollisionFilter& materialFilter,
                                                const CUnitVector3f& direction, float& distance,
                                                CCollisionInfoList& list) {
  return GetSweptCollision(world, sphere, filter, materialFilter, kInvalidPhysicsObjectId, direction, distance, list);
}

NCollisionRayCast::ERayResult GetSweptCollision(const CPhysicsWorld& world, const CSphere& sphere,
                                                const ICollisionFilter& filter, const CUnitVector3f& direction,
                                                float& distance, CCollisionInfoList& list) {
  return GetSweptCollision(world, sphere, filter, CPassAllCollisionFilter(), direction, distance, list);
}
} // namespace NPhysicsCollision

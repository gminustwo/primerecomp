#include "Kyoto/Physics/CPhysicsCollisionFailsafe.hpp"

#include "Collision/CCollidableOBBox.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/IPhysicsCollisionResultFilter.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/Physics/NPhysicsSimulationUtils.hpp"

#include <float.h>

// Surfaces with one of these belong to things that move: they push an object away from their middle, and it can't fall
// through them. A guess.
static const uint kMovingFilters = 0x41;
static const uint kNoPushBehavior = 1 << 5;
static const int kMaxPushes = 5;
static const float kPushMargin = 0.0001f;
static const float kMaxPushSpeed = 50.f;

bool CPhysicsCollisionFailsafe::DoCollisionFailsafe(const CPhysicsWorld& world, CPhysicsSimulationObject& object) {
  CTransform4f safe(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f);
  if (!DoCollisionFailsafe(world, object, object.GetSimulationState().GetTransform(), safe)) {
    return false;
  }
  object.SimulationState().SetTranslation(safe.GetTranslation());
  return true;
}

// If the object's own filter finds no place, the failsafe's may; if that doesn't either, it stays where it is.
bool CPhysicsCollisionFailsafe::DoCollisionFailsafe(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                                    const CTransform4f& xf, CTransform4f& out) {
  const CPhysicsState& state = object.GetSimulationState();
  const ICollisionFilter* failsafeFilter = state.GetCollisionFailsafeFilter().get();
  const bool moved = DoCollisionFailsafe(world, object, xf, *state.GetCollisionFilter(), out);
  if (failsafeFilter == nullptr || !moved) {
    return moved;
  }
  if (NPhysicsSimulationUtils::CheckGlobalCollision_Boolean_NoPostFilter(world, object, out,
                                                                         *state.GetCollisionFilter())) {
    if (!DoCollisionFailsafe(world, object, xf, *state.GetCollisionFailsafeFilter(), out)) {
      return false;
    }
    if (NPhysicsSimulationUtils::CheckGlobalCollision_Boolean_NoPostFilter(world, object, out,
                                                                           *state.GetCollisionFailsafeFilter())) {
      out = xf;
    }
  }
  return true;
}

// Pushes the object out of what it is in the deepest, a few times.
bool CPhysicsCollisionFailsafe::DoCollisionFailsafe(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                                    const CTransform4f& xf, const ICollisionFilter& filter,
                                                    CTransform4f& out) {
  const TPhysicsObjectId id = object.GetId();
  const IPhysicsCollisionResultFilter& resultFilter = *object.GetSimulationState().GetCollisionResultFilter();
  bool moved = false;
  out = xf;
  for (int i = 0; i < kMaxPushes; ++i) {
    const CPhysicsMotionState motion(out.GetTranslation(), CQuaternion::FromMatrix(out), CVector3f::skZeroVector,
                                     CAxisAngle(CVector3f::skZeroVector));
    CCollisionInfoList list;
    CCollisionInfoList filtered;
    if (!NPhysicsSimulationUtils::CheckCollision(world, object, *object.GetState().GetCollisionObject(), filter, out,
                                                 list) ||
        !resultFilter.Filter(world, 2, motion, id, list, filtered)) {
      break;
    }
    CVector3f offset = CVector3f::skZeroVector;
    float deepest = -FLT_EPSILON;
    for (const CCollisionInfo& info : filtered.GetInfos()) {
      bool found = false;
      CVector3f push = CVector3f::skZeroVector;
      float smallest = FLT_MAX;
      for (int j = 0; j < info.GetImpactCount(); ++j) {
        const CCollisionImpact& impact = info.GetImpact(filtered, j);
        const CCollisionContact& theirs = impact.GetOtherContact(id);
        const CPhysicsObject* other = world.GetPhysicsObjectById(theirs.GetPhysicsObjectId());
        if ((theirs.GetMaterial().GetBehaviors() & kNoPushBehavior) != 0) {
          continue;
        }
        const CCollisionContact& own = impact.GetContact(id);
        if (!(own.GetDepth() < smallest)) {
          continue;
        }
        if ((theirs.GetMaterial().GetFilters() & kMovingFilters) != 0) {
          CVector3f center = other->GetTransformedCollisionBounds().GetCenterPoint();
          const CCollidableObject* shape = other->GetState().GetCollisionObject().get();
          if (shape != nullptr && shape->GetObjectType() == CCollidableObject::kOT_OBBox) {
            const CCollidableOBBox* box = static_cast< const CCollidableOBBox* >(shape);
            center = other->GetTransform() * box->GetOBBox().GetTransform().GetTranslation();
          }
          const CVector3f away(xf.GetTranslation().GetX() - center.GetX(), 0.f,
                               xf.GetTranslation().GetZ() - center.GetZ());
          push = away.AsNormalizedOrZero() *
                 CMath::FastMin(world.GetScaledTimeStep() * kMaxPushSpeed, own.GetDepth() + kPushMargin);
        } else {
          push = theirs.GetNormal() * (own.GetDepth() + kPushMargin);
        }
        smallest = own.GetDepth();
        found = true;
        moved = true;
      }
      if (found && smallest > deepest) {
        offset = push;
        deepest = smallest;
      }
    }
    out.SetTranslation(offset + out.GetTranslation());
  }
  CTransform4f before = out;
  if (DoTunnelingFailsafe(world, object, object.GetSimulationState().GetTransform(), out, before)) {
    out = before;
    moved = true;
  }
  return moved;
}

// What moved further than its own size may have passed through something: it stops there.
bool CPhysicsCollisionFailsafe::DoTunnelingFailsafe(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                                    const CTransform4f& from, const CTransform4f& to,
                                                    CTransform4f& out) {
  out = to;
  const CAABox bounds = object.GetTransformedCollisionBounds();
  const float middle = bounds.GetCenterPoint().GetY() - object.GetState().GetTranslation().GetY();
  const float bottom = bounds.GetMinPoint().GetY() - object.GetState().GetTranslation().GetY();
  const CVector3f halfExtent = (bounds.GetMaxPoint() - bounds.GetMinPoint()) * 0.5f;
  float smallest = halfExtent.GetX() < halfExtent.GetY() ? halfExtent.GetX() : halfExtent.GetY();
  smallest = smallest < halfExtent.GetZ() ? smallest : halfExtent.GetZ();
  CVector3f direction = out.GetTranslation() - from.GetTranslation();
  const float distance = direction.NormalizeOrZeroWithMagnitude();
  if (!(distance > smallest)) {
    return false;
  }

  static const CCollisionFilterList skMoving(kMovingFilters);
  [[clang::no_destroy]] static const CExcludeCollisionFilter skStillFilter(skMoving);
  NPhysicsTypes::CPhysicsNearList nearList;
  CAABox path = object.GetSimulationState().GetCollisionObject()->GetTransformedAABox(from);
  const CAABox end = object.GetSimulationState().GetCollisionObject()->GetTransformedAABox(out);
  path.AccumulateBounds(end.GetMinPoint());
  path.AccumulateBounds(end.GetMaxPoint());
  world.GetSimulationBroadPhase().FindOverlap(path, object.GetId(), skStillFilter, nearList);

  const CVector3f origin = object.GetSimulationState().GetOrigin().AsCVector3f();
  const CFixedLengthRay ray(middle * CVector3f::skUpVector + (from.GetTranslation() + origin), AsUnitVector(direction),
                            distance);
  NPhysicsCollision::SRayResult result;
  switch (NPhysicsCollision::RayIntersection(world, nearList, ray, *object.GetState().GetCollisionFilter(), result)) {
  case NCollisionRayCast::kRR_Inside:
    out = from;
    return true;
  case NCollisionRayCast::kRR_Hit: {
    const CAABox box = object.GetTransformedCollisionBounds();
    const float radius = CMath::FastMax(box.GetMaxPoint().GetX() - box.GetMinPoint().GetX(),
                                        box.GetMaxPoint().GetZ() - box.GetMinPoint().GetZ()) *
                         0.5f;
    if (radius > result.mDistance) {
      out = from;
      return true;
    }
    out.SetTranslation(direction * (result.mDistance - radius) + ray.GetStart() - bottom * CVector3f::skUpVector);
    if (NCollisionUtils::is_floor(result.mMaterial, AsUnitVector(result.mNormal))) {
      const rstl::optional_object< CVector3f > offset =
          NPhysicsCollision::CalculateOffsetToSafeCollisionPoint(world, object, out, smallest + FLT_EPSILON);
      if (offset.valid()) {
        out.SetTranslation(*offset + out.GetTranslation());
      }
    }
    out.SetTranslation(out.GetTranslation() - origin);
    return true;
  }
  default:
    return false;
  }
}

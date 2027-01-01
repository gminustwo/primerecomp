#include "Kyoto/Physics/NPhysicsSimulationUtils.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/IPhysicsCollisionResultFilter.hpp"

namespace NPhysicsSimulationUtils {
typedef NPhysicsTypes::CPhysicsNearList::const_iterator near_iterator;

static inline const CPhysicsSimulationObject* get_object(const CPhysicsWorld& world, const TPhysicsObjectId& id) {
  return static_cast< const CPhysicsSimulationObject* >(world.GetPhysicsObjectById(id));
}

// The object's transforms are from its origin; this is what the others' need to be so too.
static inline CVector3f get_offset(const CPhysicsSimulationObject& object) {
  return -object.GetSimulationState().GetOrigin().AsCVector3f();
}

// Whether the other one wants to collide with it. Static ones are always there.
static inline bool wants_collision(const CPhysicsSimulationObject& other, const CCollidableObject& collidable,
                                   const CCollisionMaterial& material) {
  return other.GetType() == NPhysicsTypes::kOT_Static ||
         other.GetSimulationState().GetCollisionFilter()->Passes(collidable, material);
}

bool CheckCollision(const CPhysicsWorld& world, const CPhysicsSimulationObject& object, const CTransform4f& xf,
                    CCollisionInfoList& list) {
  const CPhysicsState state = object.GetSimulationState();
  return CheckCollision(world, object, *state.GetCollisionObject(), *state.GetCollisionFilter(), xf, list);
}

bool CheckCollision(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                    const CCollidableObject& collidable, const ICollisionFilter& filter, const CTransform4f& xf,
                    CCollisionInfoList& list) {
  list.SetPhysicsObjectId(object.GetId());
  const CVector3f offset = get_offset(object);
  bool touches = false;
  for (near_iterator it = object.GetNearList().begin(); it != object.GetNearList().end(); ++it) {
    const CPhysicsSimulationObject* other = get_object(world, *it);
    const CTransform4f otherXf = other->GetSimulationState().GetTransformWithOffset(offset);
    if (wants_collision(*other, collidable, collidable.GetMaterial())) {
      touches |= CCollidableObject::GetCollision(
          collidable, xf, *other->GetSimulationState().GetCollisionObject(), otherXf, filter, list);
    }
  }
  return touches;
}

bool CheckCollision_Boolean(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                            const CTransform4f& xf) {
  return CheckCollision_Boolean(world, object, xf, *object.GetSimulationState().GetCollisionFilter());
}

bool CheckCollision_Boolean(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                            const CTransform4f& xf, const ICollisionFilter& filter) {
  const CPhysicsState& state = object.GetSimulationState();
  const IPhysicsCollisionResultFilter& resultFilter = *state.GetCollisionResultFilter();
  CCollisionInfoList list;
  CCollisionInfoList filtered;
  const CVector3f offset = get_offset(object);
  for (near_iterator it = object.GetNearList().begin(); it != object.GetNearList().end(); ++it) {
    list.Clear();
    const CPhysicsSimulationObject* other = get_object(world, *it);
    const CTransform4f otherXf = other->GetSimulationState().GetTransformWithOffset(offset);
    if (!wants_collision(*other, *state.GetCollisionObject(), state.GetCollisionMaterial()) ||
        !CCollidableObject::GetCollision(*state.GetCollisionObject(), xf,
                                         *other->GetSimulationState().GetCollisionObject(), otherXf, filter, list)) {
      continue;
    }
    filtered.Clear();
    const CVector3f velocity =
        (xf.GetTranslation() - state.GetTranslation()) * (1.f / world.GetScaledTimeStep());
    const CPhysicsMotionState motion(xf.GetTranslation(), CQuaternion::FromMatrix(xf), velocity,
                                     CAxisAngle(CVector3f::skZeroVector));
    if (resultFilter.Filter(world, 0, motion, object.GetId(), list, filtered)) {
      return true;
    }
  }
  return false;
}

bool CheckCollision_Boolean_NoPostFilter(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                         const CTransform4f& xf) {
  const CPhysicsState& state = object.GetSimulationState();
  const ICollisionFilter& filter = *state.GetCollisionFilter();
  const CVector3f offset = get_offset(object);
  for (near_iterator it = object.GetNearList().begin(); it != object.GetNearList().end(); ++it) {
    const CPhysicsSimulationObject* other = get_object(world, *it);
    const CTransform4f otherXf = other->GetSimulationState().GetTransformWithOffset(offset);
    if (wants_collision(*other, *state.GetCollisionObject(), state.GetCollisionMaterial()) &&
        CCollidableObject::GetCollision_Boolean(*state.GetCollisionObject(), xf,
                                                *other->GetSimulationState().GetCollisionObject(), otherXf, filter)) {
      return true;
    }
  }
  return false;
}

bool CheckGlobalCollision_Boolean_NoPostFilter(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                               const CTransform4f& xf, const ICollisionFilter& filter) {
  const CPhysicsState& state = object.GetSimulationState();
  const CVector3f origin = state.GetOrigin().AsCVector3f();
  const CVector3f offset = -origin;
  const CTransform4f worldXf = xf.AsTranslated(origin);
  NPhysicsTypes::CPhysicsNearList nearList;
  world.GetSimulationBroadPhase().FindOverlap(state.GetCollisionObject()->GetTransformedAABox(worldXf),
                                              object.GetId(), nearList);
  for (near_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    const CPhysicsSimulationObject* other = get_object(world, *it);
    const CTransform4f otherXf = other->GetSimulationState().GetTransformWithOffset(offset);
    if (wants_collision(*other, *state.GetCollisionObject(), state.GetCollisionMaterial()) &&
        CCollidableObject::GetCollision_Boolean(*state.GetCollisionObject(), xf,
                                                *other->GetSimulationState().GetCollisionObject(), otherXf, filter)) {
      return true;
    }
  }
  return false;
}

NCollisionRayCast::ERayResult CheckSweptCollision(const CPhysicsWorld& world,
                                                  const NPhysicsTypes::CPhysicsNearList& nearList,
                                                  const CPhysicsSimulationObject& object, const CTransform4f& xf,
                                                  const CUnitVector3f& direction, CCollisionInfoList& list,
                                                  float& distance) {
  const CPhysicsState& state = object.GetSimulationState();
  const ICollisionFilter& filter = *state.GetCollisionFilter();
  list.SetPhysicsObjectId(object.GetId());
  const CVector3f offset = get_offset(object);
  NCollisionRayCast::ERayResult result = NCollisionRayCast::kRR_Miss;
  for (near_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    const CPhysicsSimulationObject* other = get_object(world, *it);
    if (!wants_collision(*other, *state.GetCollisionObject(), state.GetCollisionMaterial())) {
      continue;
    }
    const CPhysicsState& otherState = other->GetSimulationState();
    const NCollisionRayCast::ERayResult met = CCollidableObject::GetSweptCollision(
        *state.GetCollisionObject(), xf, *otherState.GetCollisionObject(), otherState.GetTransformWithOffset(offset),
        filter, direction, list, distance);
    if (met != NCollisionRayCast::kRR_Miss) {
      result = met;
    }
  }
  return result;
}

NCollisionRayCast::ERayResult CheckSweptCollision(const CPhysicsWorld& world,
                                                  const NPhysicsTypes::CPhysicsNearList& nearList,
                                                  const CPhysicsSimulationObject& object,
                                                  const CCollidableObject& collidable, const CTransform4f& xf,
                                                  const CUnitVector3f& direction, CCollisionInfoList& list,
                                                  float& distance) {
  const ICollisionFilter& filter = *object.GetSimulationState().GetCollisionFilter();
  list.SetPhysicsObjectId(object.GetId());
  const CVector3f offset = get_offset(object);
  NCollisionRayCast::ERayResult result = NCollisionRayCast::kRR_Miss;
  for (near_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    const CPhysicsSimulationObject* other = get_object(world, *it);
    // the game's own: whether the other one lets the object pass, not the collidable
    if (!wants_collision(*other, *object.GetState().GetCollisionObject(), object.GetState().GetCollisionMaterial())) {
      continue;
    }
    const CPhysicsState& otherState = other->GetSimulationState();
    const NCollisionRayCast::ERayResult met = CCollidableObject::GetSweptCollision(
        collidable, xf, *otherState.GetCollisionObject(), otherState.GetTransformWithOffset(offset), filter,
        direction, list, distance);
    if (met != NCollisionRayCast::kRR_Miss) {
      result = met;
    }
  }
  return result;
}
} // namespace NPhysicsSimulationUtils

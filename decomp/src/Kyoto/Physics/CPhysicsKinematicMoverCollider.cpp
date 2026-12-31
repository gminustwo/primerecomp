#include "Kyoto/Physics/CPhysicsKinematicMoverCollider.hpp"

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Math/CNUQuaternion.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/IPhysicsCollisionResultFilter.hpp"
#include "Kyoto/Physics/IPhysicsMovementIntegrator.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"

static const CFourCC kType('K', 'I', 'N', 'E');

CPhysicsKinematicMoverCollider::CPhysicsKinematicMoverCollider(uint flags) : mFlags(flags) {}

void CPhysicsKinematicMoverCollider::MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const {
  CPhysicsState& state = object.SimulationState();
  const IPhysicsMovementIntegrator& integrator = *state.GetMovementIntegrator();
  integrator.PreApplyForces(world, state, world.GetScaledTimeStep());
  const CPhysicsMotionState motion =
      integrator.PredictMotion(world, state, world.GetScaledTimeStep(), IPhysicsMovementIntegrator::kAEM_Yes);
  if (!close_enough(motion.GetTranslation(), object.GetState().GetTranslation(), 0.0001f) ||
      !close_enough(motion.GetRotation(), object.GetState().GetRotation(), 0.001f)) {
    CheckCollision(world, object, motion);
  }
  state.ApplyMotionState(motion);
  integrator.PostApplyForces(world, state, world.GetScaledTimeStep());
}

// What is in the way hears of it, with the motion as the other one sees it, and may be carried along.
void CPhysicsKinematicMoverCollider::CheckCollision(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                                                    const CPhysicsMotionState& motion) const {
  CPhysicsState& state = object.SimulationState();
  const CVector3f from = state.GetTranslation();
  const CNUQuaternion fromRotation = CNUQuaternion::BuildFromQuaternion(state.GetRotation());
  const CVector3f move = motion.GetTranslation() - from;
  const CNUQuaternion turn = CNUQuaternion::BuildFromQuaternion(motion.GetRotation()) - fromRotation;
  const CTransform4f xf = motion.GetTargetTransform();
  CCollisionInfoList list;
  list.SetPhysicsObjectId(object.GetId());
  state.ClearLastCollisionInfo();
  for (const TPhysicsObjectId& id : object.NearList()) {
    CPhysicsSimulationObject* other =
        const_cast< CPhysicsSimulationObject* >(static_cast< const CPhysicsSimulationObject* >(
            world.GetPhysicsObjectById(id)));
    if (other->GetType() != NPhysicsTypes::kOT_Dynamic && other->GetType() != NPhysicsTypes::kOT_Unknown3) {
      continue;
    }
    CPhysicsState& otherState = other->SimulationState();
    const ICollisionFilter& filter = *otherState.GetCollisionFilter();
    const CTransform4f otherXf = otherState.GetTransform();
    list.Clear();
    if (!CCollidableObject::GetCollision(*otherState.GetCollisionObject(), otherXf, *state.GetCollisionObject(), xf,
                                         filter, list)) {
      continue;
    }
    const IPhysicsCollisionResultFilter& resultFilter = *otherState.GetCollisionResultFilter();
    const CVector3f point = otherState.GetTranslation();
    const CVector3f after = motion.GetTargetTransform().GetQuickInverse() * point;
    const CVector3f before = state.GetTransform().GetQuickInverse() * point;
    const CVector3f slip = motion.GetTargetTransform().GetRotation() * (after - before);
    const float rate = 1.f / world.GetScaledTimeStep();
    const CPhysicsMotionState relative(
        slip + (otherState.GetTranslation() - move),
        CQuaternion::FromNUQuaternion(CNUQuaternion::BuildFromQuaternion(otherState.GetRotation()) - turn),
        slip * rate - motion.GetVelocity(), CAxisAngle(-motion.GetAngularVelocity()));
    CCollisionInfoList filtered;
    if (resultFilter.Filter(world, 4, relative, id, list, filtered)) {
      if ((mFlags & kF_DontCarry) == 0 && state.CanBeRidden()) {
        otherState.SetRiderController(object.GetId());
      }
      if ((mFlags & kF_NoteCollisions) != 0) {
        NPhysicsUtils::copy_collision_info_list_into(filtered, state.LastCollisionInfo());
      }
    }
  }
}

CAABox CPhysicsKinematicMoverCollider::PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
                                                           float dt) const {
  CAABox box = state.GetCollisionObject()->GetTransformedAABox(state.GetTransform());
  const CPhysicsMotionState motion = state.GetMovementIntegrator()->PredictMotion(
      world, state, dt, IPhysicsMovementIntegrator::kAEM_YesWithForces);
  const CAABox moved = state.GetCollisionObject()->GetTransformedAABox(motion.GetTargetTransform());
  box.AccumulateBounds(moved.GetMinPoint());
  box.AccumulateBounds(moved.GetMaxPoint());
  return box;
}

void CPhysicsKinematicMoverCollider::PutTo(COutputStream& out) const { kType.PutTo(out); }

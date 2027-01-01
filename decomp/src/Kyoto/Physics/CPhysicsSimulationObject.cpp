#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"

#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/IPhysicsMoverCollider.hpp"

static const float kDefaultGroundVelocityDamp = 0.8f;

CPhysicsSimulationObject::CPhysicsSimulationObject(
    const rstl::ncrc_ptr< CCollidableObject >& collisionObject, const CCollisionMaterial& material,
    NPhysicsTypes::EObjectType type, const rstl::rc_ptr< IPhysicsMovementIntegrator >& integrator,
    const rstl::rc_ptr< IPhysicsMoverCollider >& moverCollider,
    const rstl::rc_ptr< ICollisionFilter >& filter,
    const rstl::rc_ptr< IPhysicsCollisionResultFilter >& resultFilter, float mass,
    const CVector3f& centerOfGravity, const CVector3f& momentOfInertia, const CTransform4f& xf,
    const TUniqueId& scriptObjectId, const TAreaId& area,
    CPhysicsState::EObjectActivationState activationState)
: CPhysicsObject(collisionObject, material, type, integrator, moverCollider, filter, resultFilter,
                 mass, centerOfGravity, momentOfInertia, xf, scriptObjectId, area, activationState)
, mSimulationState(mass, xf.GetColumn(3), CQuaternion::FromMatrix(xf.BuildMatrix3f()),
                   xf.GetColumn(3), CQuaternion::FromMatrix(xf.BuildMatrix3f()),
                   CVector3f::skZeroVector, CVector3f::skZeroVector, CAxisAngle::ZeroRotation(),
                   CVector3f::skZeroVector, CAxisAngle::ZeroRotation(), CVector3f::skZeroVector,
                   CAxisAngle::ZeroRotation(), CVector3f::skZeroVector, CAxisAngle::ZeroRotation(),
                   CVector3f::skZeroVector, CAxisAngle::ZeroRotation(), momentOfInertia,
                   centerOfGravity, 0.f, 0.f, kDefaultGroundVelocityDamp, CVector3f::skZeroVector,
                   CPhysicsState::kCBR_Yes, CPhysicsState::kOS_OffGround, activationState, material,
                   collisionObject, integrator, moverCollider, filter, resultFilter)
, mNearList() // also clears its room
, mPredictedBounds(CAABox::skInvertedBox)
, mInIsland(false) {}

void CPhysicsSimulationObject::PreSimulation() {
  mSimulationState.UpdateFrom(State());
  mSimulationState.ClearChangeFlags();
  State().ClearChangeFlags();
}

void CPhysicsSimulationObject::RunSimulationStep(CPhysicsWorld& world) {
  mSimulationState.GetMoverCollider()->MoveObject(world, *this);
}

void CPhysicsSimulationObject::PostSimulation() {
  mSimulationState.ClearForcesAndImpulses();
  mSimulationState.DecayRiderFrameCount();
  State().UpdateFrom(mSimulationState);
  mSimulationState.ClearChangeFlags();
}

CAABox CPhysicsSimulationObject::PredictMotionBoundsForSimulation(CPhysicsWorld& world) {
  return mSimulationState.GetMoverCollider()->PredictMotionBounds(world, mSimulationState, world.GetScaledTimeStep());
}

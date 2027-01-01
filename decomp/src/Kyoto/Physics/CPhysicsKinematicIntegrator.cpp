#include "Kyoto/Physics/CPhysicsKinematicIntegrator.hpp"

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Math/CNUQuaternion.hpp"
#include "Kyoto/Physics/CPhysicsState.hpp"

static const CFourCC kType('K', 'I', 'N', 'E');

void CPhysicsKinematicIntegrator::PreApplyForces(const CPhysicsWorld&, CPhysicsState&, float) const {}

void CPhysicsKinematicIntegrator::PostApplyForces(const CPhysicsWorld&, CPhysicsState&, float) const {}

CPhysicsMotionState CPhysicsKinematicIntegrator::PredictMotion(const CPhysicsWorld&, const CPhysicsState& state,
                                                               float dt, EApplyExtraMotion) const {
  const CVector3f velocity = state.GetVelocity() + state.GetImpulse();
  const CVector3f translation = (velocity + state.GetMomentumlessImpulse()) * dt + state.GetTranslation();
  const CAxisAngle angularVelocity(state.GetAngularVelocity() + state.GetAngularImpulse());
  const CNUQuaternion extra =
      CNUQuaternion::BuildFromAxisAngle(CAxisAngle(state.GetMomentumlessAngularImpulse() * dt));
  const CNUQuaternion turn = CNUQuaternion::BuildFromAxisAngle(CAxisAngle(angularVelocity * dt));
  const CQuaternion rotation =
      CQuaternion::Multiply(CQuaternion::FromNUQuaternion(extra * turn), state.GetRotation());
  return CPhysicsMotionState(translation, rotation.BuildNormalized(), velocity, angularVelocity);
}

void CPhysicsKinematicIntegrator::PutTo(COutputStream& out) const { kType.PutTo(out); }

#include "Kyoto/Physics/CPhysicsNoMovementIntegrator.hpp"

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Physics/CPhysicsState.hpp"

static const CFourCC kType('N', 'O', 'M', 'O');

void CPhysicsNoMovementIntegrator::PreApplyForces(const CPhysicsWorld&, CPhysicsState&, float) const {}

void CPhysicsNoMovementIntegrator::PostApplyForces(const CPhysicsWorld&, CPhysicsState&, float) const {}

CPhysicsMotionState CPhysicsNoMovementIntegrator::PredictMotion(const CPhysicsWorld&, const CPhysicsState&, float,
                                                                EApplyExtraMotion) const {
  return CPhysicsMotionState::NoMovement();
}

void CPhysicsNoMovementIntegrator::PutTo(COutputStream& out) const { kType.PutTo(out); }

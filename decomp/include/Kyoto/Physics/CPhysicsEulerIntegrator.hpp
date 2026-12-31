#pragma once

#include "Kyoto/Physics/IPhysicsMovementIntegrator.hpp"

class CAxisAngle;
class CVector3f;

// The usual one.
class CPhysicsEulerIntegrator : public IPhysicsMovementIntegrator {
public:
  inline CPhysicsEulerIntegrator() {}

  CVector3f CalculateLinearVelocityFromForces(const CPhysicsState& state, float dt) const;
  CAxisAngle CalculateAngularVelocityFromForces(const CPhysicsState& state, float dt) const;
  void ApplyForces(const CPhysicsWorld& world, CPhysicsState& state, float dt) const;
  void PreApplyForces(const CPhysicsWorld& world, CPhysicsState& state, float dt) const override;
  void PostApplyForces(const CPhysicsWorld& world, CPhysicsState& state, float dt) const override;
  CPhysicsMotionState PredictMotion(const CPhysicsWorld& world, const CPhysicsState& state,
                                    float dt, EApplyExtraMotion extra) const override;
  void PutTo(COutputStream& out) const override;
};
CHECK_SIZEOF(CPhysicsEulerIntegrator, 0x8);

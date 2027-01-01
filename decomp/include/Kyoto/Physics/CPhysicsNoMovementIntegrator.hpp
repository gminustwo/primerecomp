#pragma once

#include "Kyoto/Physics/IPhysicsMovementIntegrator.hpp"

// For what never moves.
class CPhysicsNoMovementIntegrator : public IPhysicsMovementIntegrator {
public:
  inline CPhysicsNoMovementIntegrator() {}

  void PreApplyForces(const CPhysicsWorld& world, CPhysicsState& state, float dt) const override;
  void PostApplyForces(const CPhysicsWorld& world, CPhysicsState& state, float dt) const override;
  CPhysicsMotionState PredictMotion(const CPhysicsWorld& world, const CPhysicsState& state, float dt,
                                    EApplyExtraMotion extra) const override;
  void PutTo(COutputStream& out) const override;
};
CHECK_SIZEOF(CPhysicsNoMovementIntegrator, 0x8);

#pragma once

#include "Kyoto/Physics/IPhysicsMovementIntegrator.hpp"

// Moves an object by its velocity: forces don't count.
class CPhysicsKinematicIntegrator : public IPhysicsMovementIntegrator {
public:
  inline CPhysicsKinematicIntegrator() {}

  void PreApplyForces(const CPhysicsWorld& world, CPhysicsState& state, float dt) const override;
  void PostApplyForces(const CPhysicsWorld& world, CPhysicsState& state, float dt) const override;
  CPhysicsMotionState PredictMotion(const CPhysicsWorld& world, const CPhysicsState& state, float dt,
                                    EApplyExtraMotion extra) const override;
  void PutTo(COutputStream& out) const override;
};
CHECK_SIZEOF(CPhysicsKinematicIntegrator, 0x8);

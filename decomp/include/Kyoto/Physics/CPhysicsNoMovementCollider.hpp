#pragma once

#include "Kyoto/Physics/IPhysicsMoverCollider.hpp"

// For what never moves.
class CPhysicsNoMovementCollider : public IPhysicsMoverCollider {
public:
  inline CPhysicsNoMovementCollider() {}

  void MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const override;
  CAABox PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state, float dt) const override;
  void PutTo(COutputStream& out) const override;
};
CHECK_SIZEOF(CPhysicsNoMovementCollider, 0x8);

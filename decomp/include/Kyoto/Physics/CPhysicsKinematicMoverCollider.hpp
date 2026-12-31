#pragma once

#include "Kyoto/Physics/IPhysicsMoverCollider.hpp"
#include "types.h"

class CPhysicsMotionState;

// Goes where it's told, through everything, and may note what it touched.
class CPhysicsKinematicMoverCollider : public IPhysicsMoverCollider {
public:
  CPhysicsKinematicMoverCollider(uint flags);
  void MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const override;
  CAABox PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state, float dt) const override;
  void PutTo(COutputStream& out) const override;

private:
  void CheckCollision(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                      const CPhysicsMotionState& motion) const;

  // Names are guesses.
  enum EFlags { kF_NoteCollisions = 1, kF_DontCarry = 2 };

  uint mFlags;
};
CHECK_SIZEOF(CPhysicsKinematicMoverCollider, 0x10);

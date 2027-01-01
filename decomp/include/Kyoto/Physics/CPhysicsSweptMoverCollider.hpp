#pragma once

#include "Kyoto/Physics/IPhysicsMoverCollider.hpp"
#include "types.h"

class CInputStream;
class CTransform4f;
class ICollisionFilter;

// Moves as far as the first thing in the way.
class CPhysicsSweptMoverCollider : public IPhysicsMoverCollider {
public:
  CPhysicsSweptMoverCollider();
  CPhysicsSweptMoverCollider(CInputStream& in);
  void MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const override;
  CAABox PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
                             float dt) const override;
  void PutTo(COutputStream& out) const override;

private:
  bool SphereFailsafe(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                      const CTransform4f& xf, const ICollisionFilter& filter,
                      CTransform4f& out) const;
  void SphereFailsafe(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const;
};
CHECK_SIZEOF(CPhysicsSweptMoverCollider, 0x8);

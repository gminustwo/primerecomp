#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "types.h"

class COutputStream;
class CPhysicsSimulationObject;
class CPhysicsState;
class CPhysicsWorld;

// Moves an object through the world and stops it at what it hits.
class IPhysicsMoverCollider {
public:
  virtual ~IPhysicsMoverCollider() = 0;
  virtual void MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const = 0;
  virtual CAABox PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
                                     float dt) const = 0;
  virtual void PutTo(COutputStream& out) const = 0;
};
inline IPhysicsMoverCollider::~IPhysicsMoverCollider() {}

#pragma once

#include "types.h"

class CPhysicsSimulationObject;
class CPhysicsWorld;
class CTransform4f;
class ICollisionFilter;

// Looks for a place nearby where an object doesn't touch anything.
class CPhysicsCollisionFailsafe {
public:
  static bool DoCollisionFailsafe(const CPhysicsWorld& world, CPhysicsSimulationObject& object);
  static bool DoCollisionFailsafe(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                  const CTransform4f& xf, CTransform4f& out);
  static bool DoCollisionFailsafe(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                  const CTransform4f& xf, const ICollisionFilter& filter, CTransform4f& out);
  static bool DoTunnelingFailsafe(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                                  const CTransform4f& from, const CTransform4f& to, CTransform4f& out);
};

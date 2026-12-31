#pragma once

#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "types.h"

class CCollisionInfoList;
class COutputStream;
class CPhysicsMotionState;
class CPhysicsWorld;

// Has a last look at an object's collisions before anything is done about them.
class IPhysicsCollisionResultFilter {
public:
  virtual ~IPhysicsCollisionResultFilter() = 0;
  // Copies the collisions that count from one list to the other: whether there are any.
  virtual bool Filter(const CPhysicsWorld& world, int x, const CPhysicsMotionState& state,
                      const TPhysicsObjectId& id, const CCollisionInfoList& in,
                      CCollisionInfoList& out) const = 0;
  virtual void PutTo(COutputStream& out) const = 0;
};
inline IPhysicsCollisionResultFilter::~IPhysicsCollisionResultFilter() {}

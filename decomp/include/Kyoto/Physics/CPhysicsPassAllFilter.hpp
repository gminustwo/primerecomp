#pragma once

#include "Kyoto/Physics/IPhysicsCollisionResultFilter.hpp"

// All collisions count.
class CPhysicsPassAllFilter : public IPhysicsCollisionResultFilter {
public:
  inline CPhysicsPassAllFilter() {}
  bool Filter(const CPhysicsWorld& world, int x, const CPhysicsMotionState& state,
              const TPhysicsObjectId& id, const CCollisionInfoList& in,
              CCollisionInfoList& out) const override;
  void PutTo(COutputStream& out) const override;
};
CHECK_SIZEOF(CPhysicsPassAllFilter, 0x8);

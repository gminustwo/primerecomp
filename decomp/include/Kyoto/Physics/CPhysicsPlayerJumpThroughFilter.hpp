#pragma once

#include "Kyoto/Physics/IPhysicsCollisionResultFilter.hpp"

// Platforms that are only solid from above.
class CPhysicsPlayerJumpThroughFilter : public IPhysicsCollisionResultFilter {
public:
  inline CPhysicsPlayerJumpThroughFilter() {}
  bool Filter(const CPhysicsWorld& world, int x, const CPhysicsMotionState& state, const TPhysicsObjectId& id,
              const CCollisionInfoList& in, CCollisionInfoList& out) const override;
  void PutTo(COutputStream& out) const override;
};
CHECK_SIZEOF(CPhysicsPlayerJumpThroughFilter, 0x8);

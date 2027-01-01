#pragma once

#include "Collision/CCollisionInfoList.hpp"
#include "Kyoto/Physics/IPhysicsCollisionResultFilter.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"

// Several filters, one after the other.
class CPhysicsMultiFilter : public IPhysicsCollisionResultFilter {
public:
  typedef rstl::vector< rstl::rc_ptr< IPhysicsCollisionResultFilter > > filter_vector; // the name is a guess

  CPhysicsMultiFilter(const filter_vector& filters);
  bool Filter(const CPhysicsWorld& world, int x, const CPhysicsMotionState& state, const TPhysicsObjectId& id,
              const CCollisionInfoList& in, CCollisionInfoList& out) const override;
  void PutTo(COutputStream& out) const override;

private:
  filter_vector mFilters;
  mutable CCollisionInfoList mLists[2]; // what one filter leaves for the next
};
CHECK_SIZEOF(CPhysicsMultiFilter, 0x1e18);

#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Changes to some of a node's models. The names of the fields are guesses.
struct SModConVisualEditBatch {
  template < typename T >
  using TVector = rstl::vector< T, rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::kHI_None, 8 > >;

  TVector< uint > mMoved;
  TVector< CTransform4f > mTransforms; // where they are now, inside the node
  TVector< uint > mSwitched;
  rstl::bit_vector< TVector< uint > > mActive; // whether they are drawn from now on
};
CHECK_SIZEOF(SModConVisualEditBatch, 0x48);

#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Gives out numbers, always the lowest one that is free, and grows when there is none.
class CHandleIndexer {
public:
  CHandleIndexer(uint count);
  ~CHandleIndexer();

  uint Alloc();
  void ForceAlloc(uint handle);
  void Free(uint handle);

private:
  rstl::bit_vector< rstl::vector< uint, rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > > >
      mUsed;
};
CHECK_SIZEOF(CHandleIndexer, 0x18);

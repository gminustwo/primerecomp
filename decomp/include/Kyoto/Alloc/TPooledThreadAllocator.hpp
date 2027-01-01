#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "types.h"

namespace rstl_pool {

// Allocates from the pools of small blocks.
template < IAllocator::ECategory Category >
class TPooledThreadAllocator {
public:
  template < typename T >
  static inline void allocate(T*& out, ulong count) {
    out = static_cast< T* >(
        CMemoryPooled::AllocPooled(count * sizeof(T), true, Category, nullptr));
  }
  template < typename T >
  static inline void deallocate(T* ptr) {
    CMemoryPooled::FreePooled(ptr);
  }

  inline bool operator!=(const TPooledThreadAllocator&) const { return false; }
};

} // namespace rstl_pool

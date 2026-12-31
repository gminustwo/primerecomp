#pragma once

#include "Kyoto/Alloc/CMemory.hpp"
#include "rstl/new.hpp"
#include "types.h"

namespace rstl {

// The allocator containers use when they aren't told another. Count is in elements.
class rmemory_allocator {
public:
  template < typename T >
  static inline void allocate(T*& out, ulong count) {
    const ulong size = count * sizeof(T);
    out = size == 0 ? nullptr : reinterpret_cast< T* >(new ("NA", nullptr) uchar[size]);
  }
  template < typename T >
  static inline void deallocate(T* ptr) {
    CMemory::Free(const_cast< void* >(static_cast< const void* >(ptr)));
  }
  inline bool operator!=(const rmemory_allocator&) const { return false; }
};

} // namespace rstl

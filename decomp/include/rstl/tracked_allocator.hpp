#pragma once

#include "Kyoto/Alloc/CMemory.hpp"
#include "rstl/new.hpp"
#include "types.h"

namespace rstl {

// Allocates straight from CMemory; the category is only for the counters of other builds.
template < IAllocator::ECategory Category, IAllocator::EHint Hint, ulong Align >
class tracked_allocator {
public:
  inline tracked_allocator() {}
  template < typename T >
  static inline void allocate(T*& out, ulong count) {
    const ulong size = count * sizeof(T);
    out = size == 0 ? nullptr
                    : static_cast< T* >(CMemory::Alloc(size, IAllocator::EHint(Hint | 2),
                                                       IAllocator::EScope(1), Align, "NA", "uint8"));
  }
  template < typename T >
  static inline void deallocate(T* ptr) {
    CMemory::Free(const_cast< void* >(static_cast< const void* >(ptr)));
  }
  inline bool operator!=(const tracked_allocator&) const { return false; }
};

// The same for memory with a larger alignment. It doesn't say who asks.
template < IAllocator::ECategory Category, IAllocator::EHint Hint, ulong Align >
class tracked_aligned_allocator {
public:
  template < typename T >
  static inline void allocate(T*& out, ulong count) {
    const ulong size = count * sizeof(T);
    out = size == 0 ? nullptr
                    : static_cast< T* >(CMemory::Alloc(size, IAllocator::EHint(Hint | 2),
                                                       IAllocator::EScope(1), Align, nullptr, nullptr));
  }
  template < typename T >
  static inline void deallocate(T* ptr) {
    CMemory::Free(const_cast< void* >(static_cast< const void* >(ptr)));
  }
  inline bool operator!=(const tracked_aligned_allocator&) const { return false; }
};

} // namespace rstl

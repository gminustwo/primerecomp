#pragma once

#include "types.h"

namespace rstl {

// Lets containers use an allocator that belongs to somebody else and that frees everything at once.
template < typename Alloc >
class reference_allocator {
public:
  inline reference_allocator(Alloc& alloc) : mAlloc(&alloc) {}

  template < typename T >
  inline void allocate(T*& out, ulong count) {
    mAlloc->allocate(out, count);
  }
  template < typename T >
  static inline void deallocate(T*) {}
  inline bool operator!=(const reference_allocator& other) const { return mAlloc != other.mAlloc; }

private:
  Alloc* mAlloc;
};

} // namespace rstl

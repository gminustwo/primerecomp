#pragma once

#include "rstl/fixed_allocator.hpp"
#include "rstl/red_black_tree.hpp"
#include "types.h"

namespace rstl {

// A set with room for N items inside.
template < typename T, int N, typename Cmp = less< T > >
class reserved_set
: public red_black_tree< T, T, false, identity< T, __is_scalar(T) >, Cmp, fixed_allocator< N, (28 + sizeof(T) + 7) / 8 * 8 > > {
  typedef fixed_allocator< N, (28 + sizeof(T) + 7) / 8 * 8 > TAllocator;
  typedef red_black_tree< T, T, false, identity< T, __is_scalar(T) >, Cmp, TAllocator > TBase;

public:
  inline reserved_set() : TBase(TAllocator(mMemory)) {}

private:
  typename TAllocator::memory mMemory;
};

} // namespace rstl

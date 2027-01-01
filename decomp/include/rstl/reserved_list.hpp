#pragma once

#include "rstl/fixed_allocator.hpp"
#include "rstl/list.hpp"
#include "types.h"

namespace rstl {

// A list with room for N elements in itself. The game's assignment also copies the blocks, free ones and all; it only does
// that with an empty list.
template < typename T, int N >
class reserved_list : public list< T, fixed_allocator< N, sizeof(T) + 2 * sizeof(void*) > > {
  typedef fixed_allocator< N, sizeof(T) + 2 * sizeof(void*) > allocator;

public:
  inline reserved_list() : list< T, allocator >(allocator(mBlocks)) {}
  // Declared, so that a temporary is copied as well: its blocks can't change hands.
  inline ~reserved_list() {}

private:
  typename allocator::memory mBlocks;
};

} // namespace rstl

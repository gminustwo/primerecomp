#pragma once

#include "rstl/vector.hpp"

namespace rstl {
// Room for one more, twice as much each time. The name is a guess.
template < typename T, typename Alloc >
inline void make_room(vector< T, Alloc >& items) {
  const ulong needed = ulong(items.size()) + 1;
  if (needed > ulong(items.capacity())) {
    ulong capacity = ulong(long(items.capacity() == 0 ? 1 : items.capacity() * 2));
    while (capacity < needed) {
      capacity *= 2;
    }
    items.reserve(capacity);
  }
}
} // namespace rstl

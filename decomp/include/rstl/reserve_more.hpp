#pragma once

#include "types.h"

namespace rstl {

// Makes room for that many more, for at least twice as many as before when there isn't enough. The game inlines it; the name is
// a guess.
template < typename C >
inline void reserve_more(C& container, ulong count) {
  const ulong needed = ulong(long(container.size())) + count;
  if (ulong(long(container.capacity())) < needed) {
    ulong capacity = ulong(long(container.capacity() == 0 ? 1 : container.capacity() * 2));
    while (capacity < needed) {
      capacity *= 2;
    }
    container.reserve(capacity);
  }
}

} // namespace rstl

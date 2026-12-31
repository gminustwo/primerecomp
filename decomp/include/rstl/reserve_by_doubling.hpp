#pragma once

#include "types.h"

namespace rstl {

// Room for that many in all: the capacity doubles as often as it takes, and starts with least.
template < typename T >
inline void reserve_by_doubling(T& items, typename T::size_type needed, typename T::size_type least) {
  const ulong old = ulong(long(items.capacity()));
  if (old >= needed) {
    return;
  }
  ulong capacity = old * 2 > least ? old * 2 : least;
  while (capacity < needed) {
    capacity *= 2;
  }
  items.reserve(capacity);
}

template < typename T >
void clear_and_reserve(T& items, typename T::size_type capacity) {
  items.clear();
  items.reserve(capacity);
}

template < typename T >
void reserve_by_doubling_for_push_back(T& items, typename T::size_type count = 1) {
  const ulong needed = ulong(long(items.size())) + count;
  if (ulong(long(items.capacity())) >= needed) {
    return;
  }
  const ulong twice = ulong(long(items.capacity() * 2));
  ulong capacity = twice > count ? twice : count;
  while (capacity < needed) {
    capacity *= 2;
  }
  items.reserve(capacity);
}

} // namespace rstl

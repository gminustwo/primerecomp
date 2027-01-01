#pragma once

#include "rstl/red_black_tree.hpp"
#include "types.h"

namespace rstl {

template < typename T, typename Cmp = less< T >, typename Alloc = rmemory_allocator >
class set : public red_black_tree< T, T, false, identity< T, __is_scalar(T) >, Cmp, Alloc > {
public:
  inline set() {}
  inline explicit set(const Alloc& alloc)
  : red_black_tree< T, T, false, identity< T, __is_scalar(T) >, Cmp, Alloc >(alloc) {}
};

} // namespace rstl

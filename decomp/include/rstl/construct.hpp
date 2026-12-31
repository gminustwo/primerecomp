#pragma once

#include "rstl/new.hpp"
#include "types.h"

// The game's library is a part of clang's: only the names its symbols need.
namespace std {
inline namespace __1 {
template < typename T, T Value >
struct integral_constant {
  static constexpr T value = Value;
};
} // namespace __1
} // namespace std

namespace rstl {

typedef std::integral_constant< bool, true > true_type;
typedef std::integral_constant< bool, false > false_type;

template < typename T >
struct remove_reference {
  typedef T type;
};
template < typename T >
struct remove_reference< T& > {
  typedef T type;
};
template < typename T >
struct remove_reference< T&& > {
  typedef T type;
};

template < typename T >
inline typename remove_reference< T >::type&& move(T&& value) {
  return static_cast< typename remove_reference< T >::type&& >(value);
}
template < typename T >
inline T&& forward(typename remove_reference< T >::type& value) {
  return static_cast< T&& >(value);
}

template < typename T, typename... Args >
void construct(T* at, Args&&... args) {
  ::new (static_cast< void* >(at)) T(rstl::forward< Args >(args)...);
}

template < typename T >
inline void destroy(T* item) {
  item->~T();
}
template < typename T >
inline void destroy_n(T* items, ulong count) {
  for (ulong i = 0; i < count; ++i) {
    items[i].~T();
  }
}

template < typename It, typename T >
inline void uninitialized_copy_n(It in, ulong count, T* out) {
  for (ulong i = 0; i < count; ++i, ++in, ++out) {
    ::new (static_cast< void* >(out)) T(*in);
  }
}
template < typename T >
inline void uninitialized_move_n(T* in, ulong count, T* out) {
  for (ulong i = 0; i < count; ++i) {
    ::new (static_cast< void* >(out + i)) T(rstl::move(in[i]));
  }
}

} // namespace rstl

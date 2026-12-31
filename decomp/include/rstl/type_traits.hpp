#pragma once

// The game's library is a part of clang's: only the names its symbols need.
namespace std {
inline namespace __1 {
template < bool Enable, typename T = void >
struct enable_if {};
template < typename T >
struct enable_if< true, T > {
  typedef T type;
};
} // namespace __1
} // namespace std

namespace rstl {

template < typename T >
struct is_class {
  static constexpr bool value = __is_class(T);
};
template < typename T >
struct is_void {
  static constexpr bool value = __is_void(T);
};

} // namespace rstl

#pragma once

#include "rstl/initializer_list.hpp"
#include "rstl/string.hpp"

namespace rstl {

// What the game knows about an enum at run time: its values' names, in order.
template < typename E >
struct enum_traits {
  static const std::initializer_list< string >& get_names();
};

} // namespace rstl

// Names an enum's values. The list lives until the program ends.
#define RSTL_ENUM_NAMES(E, ...)                                                                    \
  template <>                                                                                      \
  inline const std::initializer_list< rstl::string >& rstl::enum_traits< E >::get_names() {        \
    static const std::initializer_list< rstl::string > sNames = {__VA_ARGS__};                     \
    return sNames;                                                                                 \
  }

// The same for four names, which our compiler alone would put into the callers.
#define RSTL_ENUM_NAMES_4(E, ...)                                                                  \
  template <>                                                                                      \
  __attribute__((noinline)) inline const std::initializer_list< rstl::string >&                    \
  rstl::enum_traits< E >::get_names() {                                                            \
    static const std::initializer_list< rstl::string > sNames = {__VA_ARGS__};                     \
    return sNames;                                                                                 \
  }

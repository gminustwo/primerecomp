#pragma once

namespace rstl {

// How a function that isn't a template takes a value: numbers as they are, objects by reference. The name is a guess.
template < typename T, bool Object = __is_class(T) >
struct value_parameter {
  typedef T type;
};
template < typename T >
struct value_parameter< T, true > {
  typedef const T& type;
};

} // namespace rstl

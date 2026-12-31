#pragma once

#include "rstl/optional_object.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "types.h"

// The last N values, the newest first, for their average.
template < typename T, int N >
class TReservedAverage : public rstl::reserved_circular_buffer< T, N > {
public:
  TReservedAverage() = default; // so that T() clears all of it
  inline explicit TReservedAverage(const T& value) : rstl::reserved_circular_buffer< T, N >(value) {} // starts full of it

  inline rstl::optional_object< T > GetAverage() const {
    rstl::optional_object< T > average;
    if (!this->empty()) {
      typename rstl::reserved_circular_buffer< T, N >::const_iterator it = this->begin();
      const long count = this->end() - it;
      T sum = *it;
      for (++it; it != this->end(); ++it) {
        sum = sum + *it;
      }
      average = sum / float(count);
    }
    return average;
  }
};

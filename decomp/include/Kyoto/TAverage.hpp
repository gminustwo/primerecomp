#pragma once

#include "rstl/circular_buffer.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// The last few values, the newest first, for their average. How many is said at run time.
template < typename T >
class TAverage : public rstl::circular_buffer< T > {
public:
  inline TAverage(int count, const T& value) : rstl::circular_buffer< T >(ulong(long(count)), value) {} // full of it

  inline void AddValue(const T& value) { this->push_front(value); }
  inline rstl::optional_object< T > GetAverage() const {
    rstl::optional_object< T > average;
    if (!this->empty()) {
      typename rstl::circular_buffer< T >::const_iterator it = this->begin();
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

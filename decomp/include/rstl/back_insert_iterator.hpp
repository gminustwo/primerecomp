#pragma once

#include "types.h"

namespace rstl {

// Writing to it adds to the end of a container.
template < typename Container >
class back_insert_iterator {
public:
  inline explicit back_insert_iterator(Container& container) : mContainer(&container) {}

  inline back_insert_iterator& operator*() { return *this; }
  inline back_insert_iterator& operator++() { return *this; }
  inline back_insert_iterator& operator=(const typename Container::value_type& item) {
    mContainer->push_back(item);
    return *this;
  }

private:
  Container* mContainer;
};

template < typename Container >
inline back_insert_iterator< Container > back_inserter(Container& container) {
  return back_insert_iterator< Container >(container);
}

template < typename It, typename Out >
const Out copy(It first, It last, Out out) {
  for (; first != last; ++first, ++out) {
    *out = *first;
  }
  return out;
}

} // namespace rstl

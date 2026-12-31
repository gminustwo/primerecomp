#pragma once

#include "rstl/deque.hpp"

namespace rstl {

// First in, first out.
template < typename T, typename Container = deque< T > >
class queue {
public:
  inline int size() const { return mItems.size(); }
  inline bool empty() const { return mItems.empty(); }
  inline T& front() { return mItems.front(); }
  inline void push(const T& item) { mItems.push_back(item); }
  inline void pop() { mItems.pop_front(); }

private:
  Container mItems;
};

} // namespace rstl

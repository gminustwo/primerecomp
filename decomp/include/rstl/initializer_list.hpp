#pragma once

#include "types.h"

// The compiler makes these for lists in braces; it asks for this name and layout.
namespace std {
template < typename T >
class initializer_list {
public:
  constexpr initializer_list() : mItems(nullptr), mCount(0) {}

  constexpr const T* begin() const { return mItems; }
  constexpr const T* end() const { return mItems + mCount; }
  constexpr size_t size() const { return mCount; }

private:
  const T* mItems;
  size_t mCount;
};
} // namespace std

#pragma once

#include "types.h"

namespace rstl {

// The kind of values that its iterators name.
namespace NMemoryArrayPrivate {
struct SMemoryArrayValues;
}

// Items that belong to somebody else. The order is known from its users.
template < typename T >
class memory_array {
public:
  inline memory_array() : mItems(nullptr), mCount(0) {}
  inline memory_array(T* items, ulong count) : mItems(items), mCount(long(count)) {}

  inline long size() const { return mCount; }
  inline T* data() { return mItems; }
  inline const T* data() const { return mItems; }
  inline T* begin() const { return mItems; }
  inline T* end() const { return mItems + mCount; }
  inline T& operator[](long i) const { return mItems[i]; }

private:
  T* mItems;
  long mCount;
};

} // namespace rstl

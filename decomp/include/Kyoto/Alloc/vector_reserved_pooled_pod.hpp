#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "types.h"

// Plain items in pooled memory that never grows. Only what its readers use; the members' names are guesses.
template < typename T, bool Zeroed, IAllocator::ECategory Category >
class vector_reserved_pooled_pod {
public:
  inline int size() const { return mCount; }
  inline T* data() const { return mItems; }
  inline T& operator[](int i) const { return mItems[i]; }

private:
  T* mItems;
  int mCount;
  int mCapacity;
};

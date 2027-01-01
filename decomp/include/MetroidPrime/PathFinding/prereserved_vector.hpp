#pragma once

#include "rstl/vector.hpp"
#include "types.h"

// Shows the items of a vector, or a part of them.
template < typename T >
class prereserved_vector {
public:
  inline prereserved_vector() : mSize(0), mData(nullptr) {}

  inline int size() const { return mSize; }
  inline bool empty() const { return mSize == 0; }
  inline T* data() const { return mData; }
  inline T& operator[](int i) const { return mData[i]; }
  inline T& back() const { return mData[mSize - 1]; }
  inline T* begin() const { return mData; }
  inline T* end() const { return mData + mSize; }
  // The names are guesses.
  inline void set(int size, T* data) {
    mSize = size;
    mData = size == 0 ? nullptr : data;
  }
  inline void set(rstl::vector< T >& items) { set(items.size(), items.data()); }

private:
  int mSize;
  T* mData;
};
CHECK_SIZEOF(prereserved_vector< int >, 0x10);

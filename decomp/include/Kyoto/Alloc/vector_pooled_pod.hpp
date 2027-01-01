#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "types.h"

// Plain items in pooled memory. The members' names are guesses.
template < typename T, IAllocator::ECategory Category >
class vector_pooled_pod {
public:
  inline vector_pooled_pod() : mItems(nullptr), mCount(0), mCapacity(0) {}
  inline ~vector_pooled_pod() {
    T* const items = mItems;
    if (items != nullptr) {
      mItems = nullptr;
      CMemoryPooled::FreePooled(items);
    }
  }

  inline int size() const { return mCount; }
  inline T* data() const { return mItems; }
  inline T& operator[](int i) const { return mItems[i]; }
  inline void clear() { mCount = 0; }

  inline void reserve(int count) {
    if (mCapacity >= count) {
      return;
    }
    int size = 0;
    T* const items = static_cast< T* >(CMemoryPooled::AllocPooled(size_t(long(count * int(sizeof(T)))), true, Category, &size));
    mCapacity = int(size / long(sizeof(T)));
    T* const old = mItems;
    if (old != nullptr) {
      CBasics::FastMemCopy(items, old, size_t(long(mCount * int(sizeof(T)))));
      CMemoryPooled::FreePooled(old);
    }
    mItems = items;
  }
  inline void resize(int count) { // the new ones are 0
    reserve(count);
    for (long i = mCount; i < count; ++i) {
      mItems[i] = T();
    }
    mCount = count;
  }
  inline void resize_uninitialized(int count) {
    reserve(count);
    mCount = count;
  }

private:
  T* mItems;
  int mCount;
  int mCapacity;
};

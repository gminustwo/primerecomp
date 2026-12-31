#pragma once

#include "types.h"

// Adds up how much memory an allocator needs for a list of allocations. One can hand them on to another, as the
// layers of an allocator do.
class CAllocatorHelper {
public:
  inline CAllocatorHelper() : mNext(nullptr), mSize(0) {}
  inline explicit CAllocatorHelper(CAllocatorHelper* next) : mNext(next), mSize(0) {}

  // The hint is IAllocator's, the type IMappedMemory's.
  virtual void Alloc(size_t len, size_t align, uint hint, uint type) {
    if (mNext != nullptr) {
      mNext->Alloc(len, align, hint, type);
    } else {
      mSize += len + align - 1;
    }
  }
  virtual size_t CalcHeapSize(size_t len, size_t align) const {
    if (mNext != nullptr) {
      return mNext->CalcHeapSize(len, align);
    }
    return len + ((mSize + align - 1) & -align) - 1;
  }

protected:
  CAllocatorHelper* mNext;
  size_t mSize;
};
CHECK_SIZEOF(CAllocatorHelper, 0x18);

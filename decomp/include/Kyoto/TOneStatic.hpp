#pragma once

#include "types.h"

// A class with one object, which `new` puts into a static block of memory.
template < typename T >
class TOneStatic {
public:
  inline void* operator new(size_t) {
    ++ReferenceCount();
    return GetAllocSpace();
  }
  inline void operator delete(void*) { --ReferenceCount(); }

private:
  static inline void* GetAllocSpace() {
    alignas(T) static char sAllocSpace[sizeof(T)];
    return sAllocSpace;
  }
  static inline uint& ReferenceCount() {
    static uint sReferenceCount = 0;
    return sReferenceCount;
  }
};

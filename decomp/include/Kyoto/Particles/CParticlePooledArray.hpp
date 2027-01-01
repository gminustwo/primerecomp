#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "types.h"

// The names of these two are guesses.

// Memory of the particle pool with an owner.
template < typename T >
class TParticlePooledPtr {
public:
  inline TParticlePooledPtr() : mPtr(nullptr) {}
  inline ~TParticlePooledPtr() { reset(nullptr); }

  inline void reset(T* ptr) {
    T* const old = mPtr;
    if (old != nullptr) {
      mPtr = nullptr;
      CMemoryPooled::FreePooled(old);
    }
    mPtr = ptr;
  }
  inline T* get() const { return mPtr; }
  inline void set(T* ptr) { mPtr = ptr; } // what was there is lost

  static inline T* Alloc(int size, int* outSize = nullptr, bool zero = true) {
    return static_cast< T* >(
        CMemoryPooled::AllocPooled(size_t(long(size)), zero, IAllocator::ECategory(15), outSize));
  }

private:
  T* mPtr;
};

// The same with its size.
template < typename T >
class TParticlePooledBuffer {
public:
  inline TParticlePooledBuffer() : mCount(0) {}

  inline void Alloc(int count, bool zero = true) { // it's empty
    const int size = int(uint(count) * uint(sizeof(T)));
    mCount = count;
    if (size > 0) {
      mPtr.set(TParticlePooledPtr< T >::Alloc(size, nullptr, zero));
    }
  }
  inline void clear() { mCount = 0; } // the memory stays
  inline T* get() const { return mPtr.get(); }
  inline int size() const { return mCount; }

private:
  TParticlePooledPtr< T > mPtr;
  int mCount;
};

// Pointers in the particle pool. It grows by a quarter, and uses all of what it gets.
template < typename T >
class TParticlePtrArray {
public:
  inline TParticlePtrArray() : mCount(0), mCapacity(0) {}

  inline int size() const { return mCount; }
  inline T*& operator[](int i) { return mItems.get()[i]; }
  inline T* const& operator[](int i) const { return mItems.get()[i]; }
  inline T** begin() const { return mItems.get(); }
  inline T** end() const { return mItems.get() + mCount; }

  inline T* pop_back() { return mItems.get()[--mCount]; }

  inline void erase(int i) {
    --mCount;
    for (; i < mCount; ++i) {
      mItems.get()[i] = mItems.get()[i + 1];
    }
  }

  // Makes room for one more; by at least minimum if there is none.
  inline void reserve_one(int minimum) {
    if (mCount >= mCapacity) {
      const int more = mCount >> 2;
      Grow((more > minimum ? more : minimum) + mCapacity);
    }
  }
  // Makes room for more; by at least minimum if there isn't enough.
  inline void reserve_more(int count, int minimum) {
    if (mCount + count > mCapacity) {
      const int more = mCount >> 2;
      Grow((more > minimum ? more : minimum) + mCapacity);
    }
  }
  inline void push_back(T* item) {
    if (mCount == mCapacity) {
      const int more = mCapacity >> 2;
      Grow((more > 1 ? more : 1) + mCapacity);
    }
    mItems.get()[mCount++] = item;
  }

private:
  inline void Grow(int capacity) {
    int size = 0;
    T** const items = TParticlePooledPtr< T* >::Alloc(capacity * int(sizeof(T*)), &size);
    mCapacity = size >> 3;
    if (mItems.get() != nullptr) {
      CBasics::FastMemCopy(items, mItems.get(), mCount * int(sizeof(T*)));
      CMemoryPooled::FreePooled(mItems.get());
    }
    mItems.set(items);
  }

  TParticlePooledPtr< T* > mItems;
  int mCount;
  int mCapacity;
};

#pragma once

#include "rstl/reserved_circular_buffer.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "types.h"

namespace rstl {

// The same with as much room as it needs: at the end one can be added, at the start one taken away.
template < typename T, typename Alloc = rmemory_allocator >
class circular_buffer : private Alloc {
public:
  typedef T value_type;
  typedef cb_details::iterator< circular_buffer, cb_details::nonconst_traits< circular_buffer > > iterator;
  typedef cb_details::iterator< circular_buffer, cb_details::const_traits< circular_buffer > > const_iterator;

  inline circular_buffer() : mSize(0), mCapacity(0), mItems(nullptr), mFirst(nullptr), mLast(nullptr) {}
  inline circular_buffer(ulong count, const T& value) : mSize(int(count)), mCapacity(count), mFirst(nullptr), mLast(nullptr) {
    this->allocate(mItems, count);
    for (ulong i = 0; i < count; ++i) {
      ::new (static_cast< void* >(mItems + i)) T(value);
    }
    mFirst = mItems;
    mLast = mItems + ulong(long(mSize)) % mCapacity;
  }
  inline circular_buffer(const circular_buffer& other)
  : Alloc(other), mSize(other.mSize), mCapacity(other.mCapacity), mFirst(nullptr), mLast(nullptr) {
    if (other.mSize == 0 && other.mCapacity == 0) {
      mItems = nullptr;
      return;
    }
    this->allocate(mItems, mCapacity);
    copy_from(other, mItems);
    mFirst = mItems;
    mLast = mItems + ulong(long(mSize)) % mCapacity;
  }
  inline ~circular_buffer() {
    destroy_all();
    this->deallocate(mItems);
  }
  circular_buffer& operator=(const circular_buffer& other) {
    if (this == &other) {
      return *this;
    }
    clear();
    if (other.mSize == 0) {
      this->deallocate(mItems);
      mSize = 0;
      mCapacity = 0;
      mItems = nullptr;
      mFirst = nullptr;
      mLast = nullptr;
      return *this;
    }
    reserve(ulong(long(other.mSize)));
    copy_from(other, mItems);
    mSize = other.mSize;
    mFirst = mItems;
    mLast = mItems + ulong(long(mSize)) % mCapacity;
    return *this;
  }

  inline int size() const { return mSize; }
  inline bool empty() const { return mSize == 0; }
  inline bool full() const { return mCapacity == ulong(long(mSize)); }
  inline T* storage_begin() { return mItems; }
  inline const T* storage_begin() const { return mItems; }
  inline T* storage_end() { return mItems + mCapacity; }
  inline const T* storage_end() const { return mItems + mCapacity; }
  inline const T* first() const { return mFirst; }
  inline const T* last() const { return mLast; } // behind the last item, that is

  inline iterator begin() { return iterator(this, mSize == 0 ? nullptr : mFirst); }
  inline iterator end() { return iterator(this, nullptr); }
  inline const_iterator begin() const { return const_iterator(this, mSize == 0 ? nullptr : mFirst); }
  inline const_iterator end() const { return const_iterator(this, nullptr); }
  inline T& front() { return *mFirst; }

  inline void clear() {
    destroy_all();
    mSize = 0;
    mFirst = mItems;
    mLast = mItems;
  }
  inline void reserve(ulong capacity) {
    if (mCapacity >= capacity) {
      return;
    }
    T* items;
    this->allocate(items, capacity);
    copy_from(*this, items);
    destroy_all();
    this->deallocate(mItems);
    mItems = items;
    mCapacity = capacity;
    mFirst = items;
    mLast = items + ulong(long(mSize)) % capacity;
  }
  // A full buffer would lose its first item, but it never is.
  inline void push_back(const T& item) {
    const ulong needed = ulong(long(mSize)) + 1;
    if (mCapacity < needed) {
      ulong capacity = mCapacity * 2 == 0 ? 1 : mCapacity * 2;
      while (capacity < needed) {
        capacity *= 2;
      }
      reserve(capacity);
    }
    if (full()) {
      if (mSize == 0) {
        return;
      }
      ::new (static_cast< void* >(mLast)) T(item);
      mLast = next(mLast);
      mFirst = mLast;
    } else {
      ::new (static_cast< void* >(mLast)) T(item);
      mLast = next(mLast);
      ++mSize;
    }
  }
  // It doesn't grow: when it is full the last one goes.
  inline void push_front(const T& item) {
    if (full()) {
      if (mSize == 0) {
        return;
      }
      mFirst = previous(mFirst);
      *mFirst = item;
      mLast = mFirst;
    } else {
      mFirst = previous(mFirst);
      ::new (static_cast< void* >(mFirst)) T(item);
      ++mSize;
    }
  }
  inline void pop_front() {
    mFirst->~T();
    mFirst = next(mFirst);
    --mSize;
  }

private:
  inline T* previous(T* item) { return (item == mItems ? storage_end() : item) - 1; }
  inline T* next(T* item) { return item + 1 == storage_end() ? mItems : item + 1; }
  static inline void copy_from(const circular_buffer& from, T* to) {
    for (const_iterator it = from.begin(); it != from.end(); ++it, ++to) {
      ::new (static_cast< void* >(to)) T(*it);
    }
  }
  inline void destroy_all() {
    for (iterator it = begin(); it != end(); ++it) {
      (*it).~T();
    }
  }

  int mSize;
  ulong mCapacity;
  T* mItems;
  T* mFirst;
  T* mLast;
};

} // namespace rstl

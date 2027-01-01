#pragma once

#include "rstl/new.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

namespace rstl {

namespace cb_details {

template < typename Buffer >
struct const_traits {
  typedef const Buffer buffer_type;
  typedef const typename Buffer::value_type value_type;
};
template < typename Buffer >
struct nonconst_traits {
  typedef Buffer buffer_type;
  typedef typename Buffer::value_type value_type;
};

// Goes around the buffer's end. The one behind the last item has no item.
template < typename Buffer, typename Traits >
class iterator {
public:
  typedef typename Traits::value_type value_type;

  inline iterator(typename Traits::buffer_type* buffer, value_type* item)
  : mBuffer(buffer), mItem(item) {}
  inline iterator(const iterator& other) : mBuffer(other.mBuffer), mItem(other.mItem) {} // so it is returned in memory
  inline iterator& operator=(const iterator& other) = default;

  inline value_type& operator*() const { return *mItem; }
  inline iterator& operator++() {
    value_type* next = mItem + 1;
    if (next == mBuffer->storage_end()) {
      next = mBuffer->storage_begin();
    }
    mItem = next == mBuffer->last() ? nullptr : next;
    return *this;
  }
  // Around the end or the start as well.
  inline iterator operator+(long n) const {
    const long capacity = mBuffer->storage_end() - mBuffer->storage_begin();
    value_type* item = mItem;
    if (n > 0) {
      item += n < mBuffer->storage_end() - item ? n : n - capacity;
      if (item == mBuffer->last()) {
        item = nullptr;
      }
    } else if (n < 0) {
      if (item == nullptr) {
        item = mBuffer->last();
      }
      item -= -n > item - mBuffer->storage_begin() ? -n - capacity : -n;
    }
    return iterator(mBuffer, item);
  }
  inline bool operator==(const iterator& other) const { return mItem == other.mItem; }
  inline bool operator!=(const iterator& other) const { return mItem != other.mItem; }
  // Which comes first in the ring's order.
  inline bool operator<(const iterator& other) const {
    const value_type* const item = mItem != nullptr ? mItem : mBuffer->last();
    const value_type* const otherItem = other.mItem != nullptr ? other.mItem : mBuffer->last();
    const long index = item - mBuffer->first();
    const long otherIndex = otherItem - mBuffer->first();
    const bool wrapped = index < 0 || (index == 0 && mItem == nullptr);
    const bool otherWrapped = otherIndex < 0 || (otherIndex == 0 && other.mItem == nullptr);
    return wrapped == otherWrapped ? item < otherItem : otherWrapped;
  }
  long operator-(const iterator& other) const {
    const value_type* const item = mItem != nullptr ? mItem : mBuffer->last();
    const value_type* const otherItem = other.mItem != nullptr ? other.mItem : mBuffer->last();
    const long index = item - mBuffer->first();
    const long otherIndex = otherItem - mBuffer->first();
    // Whether they are in the part that goes on at the start of the buffer.
    const bool wrapped = index < 0 || (index == 0 && mItem == nullptr);
    const bool otherWrapped = otherIndex < 0 || (otherIndex == 0 && other.mItem == nullptr);
    const long capacity = mBuffer->storage_end() - mBuffer->storage_begin();
    if (item <= otherItem && wrapped && !otherWrapped) {
      return item - otherItem + capacity;
    }
    if (item >= otherItem && !wrapped && otherWrapped) {
      return item - otherItem - capacity;
    }
    return item - otherItem;
  }

private:
  typename Traits::buffer_type* mBuffer;
  value_type* mItem;
};

} // namespace cb_details

// Up to N items in a ring: at either end one can be added or taken away.
template < typename T, int N >
class reserved_circular_buffer {
public:
  typedef T value_type;
  typedef cb_details::iterator< reserved_circular_buffer,
                                cb_details::nonconst_traits< reserved_circular_buffer > >
      iterator;
  typedef cb_details::iterator< reserved_circular_buffer,
                                cb_details::const_traits< reserved_circular_buffer > >
      const_iterator;

  reserved_circular_buffer() = default; // so that new T() clears all of it
  explicit reserved_circular_buffer(ERV_DefaultConstructAll) : mSize(N) {
    for (int i = 0; i < N; ++i) {
      ::new (static_cast< void* >(storage_begin() + i)) T();
    }
  }
  inline explicit reserved_circular_buffer(const T& value) : mSize(N) { // starts full of it
    for (int i = 0; i < N; ++i) {
      ::new (static_cast< void* >(storage_begin() + i)) T(value);
    }
  }
  inline reserved_circular_buffer& operator=(const reserved_circular_buffer& other) {
    if (this != &other) {
      T* out = storage_begin();
      for (const_iterator it = other.begin(); it != other.end(); ++it, ++out) {
        ::new (static_cast< void* >(out)) T(*it);
      }
      mSize = other.mSize;
      mFirst = storage_begin();
      mLast = storage_begin() + mSize % N;
    }
    return *this;
  }

  inline int size() const { return mSize; }
  inline bool empty() const { return mSize == 0; }
  inline bool full() const { return mSize == N; }
  inline T* storage_begin() { return reinterpret_cast< T* >(mData); }
  inline const T* storage_begin() const { return reinterpret_cast< const T* >(mData); }
  inline T* storage_end() { return storage_begin() + N; }
  inline const T* storage_end() const { return storage_begin() + N; }
  inline const T* first() const { return mFirst; }
  inline const T* last() const { return mLast; } // behind the last item, that is
  inline const T& operator[](int i) const { return mFirst[i < storage_end() - mFirst ? i : i - N]; }

  inline const_iterator begin() const { return const_iterator(this, mSize == 0 ? nullptr : mFirst); }
  inline const_iterator end() const { return const_iterator(this, nullptr); }

  // Only buffers of plain values are ever emptied.
  inline void clear() {
    mSize = 0;
    mFirst = storage_begin();
    mLast = storage_begin();
  }
  // A full buffer loses its last item.
  inline void push_front(const T& item) {
    if (mFirst == storage_begin()) {
      mFirst = storage_end();
    }
    --mFirst;
    ::new (static_cast< void* >(mFirst)) T(item);
    if (mSize == N) {
      mLast = mFirst;
    } else {
      ++mSize;
    }
  }

  // A full buffer loses its first item.
  inline void push_back(const T& item) {
    ::new (static_cast< void* >(mLast)) T(item);
    ++mLast;
    if (mLast == storage_end()) {
      mLast = storage_begin();
    }
    if (mSize == N) {
      mFirst = mLast;
    } else {
      ++mSize;
    }
  }
  inline void pop_front() {
    ++mFirst;
    if (mFirst == storage_end()) {
      mFirst = storage_begin();
    }
    --mSize;
  }
  // The items behind it move up; gives the one that is there then.
  iterator erase(iterator at) {
    const iterator first(this, mSize == 0 ? nullptr : mFirst);
    const iterator last(this, nullptr);
    if (at == first && at < last) {
      pop_front();
      return iterator(this, mSize == 0 ? nullptr : mFirst);
    }
    if (!(at < first) && at < last) {
      T* to = &*at;
      T* from = to + 1 == storage_end() ? storage_begin() : to + 1;
      while (from != mLast) {
        *to = *from;
        to = from;
        from = from + 1 == storage_end() ? storage_begin() : from + 1;
      }
      if (mLast == storage_begin()) {
        mLast = storage_end();
      }
      --mLast;
      --mSize;
      if (&*at != mLast) {
        return at;
      }
    }
    return last;
  }

private:
  int mSize = 0;
  char mData[N * sizeof(T)]; // not aligned: pointers in it begin at 4
  T* mFirst = storage_begin();
  T* mLast = storage_begin();
};

} // namespace rstl

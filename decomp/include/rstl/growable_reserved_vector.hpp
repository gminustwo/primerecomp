#pragma once

#include "rstl/construct.hpp"
#include "rstl/iterator.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace rstl {

// Room for N built in; with more, everything moves to the heap and stays there.
template < typename T, int N, typename Alloc = rmemory_allocator >
class growable_reserved_vector {
public:
  typedef T value_type;
  typedef ulong size_type;
  typedef pointer_iterator< T, growable_reserved_vector, Alloc > iterator;
  typedef const_pointer_iterator< T, growable_reserved_vector, Alloc > const_iterator;

  inline growable_reserved_vector()
  : mSize(0), mGrown(false), mData(mReserved.data()) {}
  inline explicit growable_reserved_vector(const Alloc& alloc)
  : mSize(0), mGrown(false), mGrownData(alloc), mData(mReserved.data()) {}
  growable_reserved_vector(ulong count, const T& item) : mSize(0), mGrown(false), mData(mReserved.data()) {
    resize(count, item);
  }
  growable_reserved_vector(const growable_reserved_vector& other)
  : mSize(0), mGrown(false), mGrownData(other.mGrownData.get_allocator()), mData(mReserved.data()) {
    insert(begin(), other.begin(), other.end());
  }
  growable_reserved_vector(growable_reserved_vector&& other)
  : mSize(other.mSize)
  , mGrown(other.mGrown)
  , mReserved(rstl::move(other.mReserved))
  , mGrownData(rstl::move(other.mGrownData)) {
    other.mSize = 0;
    other.mGrown = false;
    mData = mGrown ? mGrownData.data() : mReserved.data();
  }
  ~growable_reserved_vector() {}
  growable_reserved_vector& operator=(const growable_reserved_vector& other) {
    if (this != &other) {
      clear();
      insert(begin(), other.begin(), other.end());
    }
    return *this;
  }
  growable_reserved_vector& operator=(growable_reserved_vector&& other) {
    if (this != &other) {
      mSize = other.mSize;
      mGrown = other.mGrown;
      other.mSize = 0;
      other.mGrown = false;
      mReserved = rstl::move(other.mReserved);
      mGrownData = rstl::move(other.mGrownData);
      mData = mGrown ? mGrownData.data() : mReserved.data();
      other.mData = other.mReserved.data();
      other.mGrown = false;
    }
    return *this;
  }

  inline int size() const { return mSize; }
  inline bool empty() const { return mSize == 0; }
  inline int capacity() const { return mGrown ? int(mGrownData.capacity()) : N; }
  inline T* data() { return mData; }
  inline const T* data() const { return mData; }
  inline T& operator[](int i) { return mData[i]; }
  inline const T& operator[](int i) const { return mData[i]; }
  inline iterator begin() { return iterator(mData); }
  inline iterator end() { return iterator(mData + mSize); }
  inline const_iterator begin() const { return const_iterator(mData); }
  inline const_iterator end() const { return const_iterator(mData + mSize); }
  void resize(ulong count, const T& item) {
    check_overflow(count);
    if (mGrown) {
      mGrownData.resize(count, item);
      mData = mGrownData.data();
    } else {
      mReserved.resize(count, item);
      mData = mReserved.data();
    }
    mSize = int(count);
  }
  inline void clear() {
    mSize = 0;
    mReserved.clear();
    mGrownData.clear();
  }

  void push_back(const T& item) {
    check_overflow(ulong(long(mSize) + 1));
    if (mGrown) {
      mGrownData.push_back(item);
      mData = mGrownData.data();
    } else {
      mReserved.push_back(item);
    }
    ++mSize;
  }
  void push_back(T&& item) {
    check_overflow(ulong(long(mSize) + 1));
    if (mGrown) {
      mGrownData.push_back(rstl::move(item));
      mData = mGrownData.data();
    } else {
      mReserved.emplace_back(rstl::move(item));
    }
    ++mSize;
  }
  template < typename... Args >
  void emplace_back(Args&&... args) {
    check_overflow(ulong(long(mSize) + 1));
    if (mGrown) {
      mGrownData.emplace_back(rstl::forward< Args >(args)...);
      mData = mGrownData.data();
    } else {
      mReserved.emplace_back(rstl::forward< Args >(args)...);
    }
    ++mSize;
  }
  inline void pop_back() {
    --mSize;
    if (mGrown) {
      mGrownData.pop_back();
    } else {
      mReserved.pop_back();
    }
  }
  inline T& back() { return mData[mSize - 1]; }
  inline const T& back() const { return mData[mSize - 1]; }
  template < typename It >
  void insert(iterator at, It first, It last);
  iterator erase(iterator first, iterator last);
  inline void reserve(ulong capacity) {
    check_overflow(capacity);
    if (mGrown) {
      mGrownData.reserve(capacity);
      mData = mGrownData.data();
    }
  }
  // Leaves new items as they are: the name is a guess.
  inline void resize_uninitialized(int count) {
    check_overflow(ulong(long(count)));
    if (mGrown) {
      mGrownData.resize_uninitialized(ulong(long(count)));
      mData = mGrownData.data();
    } else {
      mReserved.resize_uninitialized(count);
    }
    mSize = count;
  }
  // Makes room for one more, twice as much each time.
  void reserve_by_double_for_push_back_if_overflowed();

private:
  // Moves to the heap when this many don't fit.
  void check_overflow(ulong needed);

  int mSize;
  bool mGrown;
  reserved_vector< T, N > mReserved;
  vector< T, Alloc > mGrownData;
  T* mData; // whichever is in use
};

template < typename T, int N, typename Alloc >
void growable_reserved_vector< T, N, Alloc >::check_overflow(ulong needed) {
  if (needed <= ulong(N) || mGrown) {
    return;
  }
  mGrown = true;
  mGrownData.reserve(needed);
  for (T* it = mReserved.begin(); it != mReserved.end(); ++it) {
    mGrownData.push_back(rstl::move(*it));
  }
  mData = mGrownData.data();
}

template < typename T, int N, typename Alloc >
void growable_reserved_vector< T, N, Alloc >::reserve_by_double_for_push_back_if_overflowed() {
  if (mGrown) {
    const ulong needed = ulong(long(mGrownData.size()) + 1);
    if (needed > ulong(long(mGrownData.capacity()))) {
      ulong capacity = ulong(long(mGrownData.capacity() == 0 ? 1 : mGrownData.capacity() * 2));
      while (capacity < needed) {
        capacity *= 2;
      }
      mGrownData.reserve(capacity);
    }
    mData = mGrownData.data();
  } else if (mSize == N) {
    check_overflow(ulong(N) * 2);
  }
}

template < typename T, int N, typename Alloc >
template < typename It >
void growable_reserved_vector< T, N, Alloc >::insert(iterator at, It first, It last) {
  const long index = at.get_pointer() - mData;
  const int count = int(last - first);
  mSize += count;
  check_overflow(ulong(long(mSize)));
  if (mGrown) {
    mGrownData.insert_into(mGrownData.begin() + index, ulong(long(count)), first);
    mData = mGrownData.data();
  } else {
    mReserved.insert(mReserved.begin() + index, first, last);
  }
}

template < typename T, int N, typename Alloc >
typename growable_reserved_vector< T, N, Alloc >::iterator
growable_reserved_vector< T, N, Alloc >::erase(iterator first, iterator last) {
  const long from = first.get_pointer() - mData;
  const long to = last.get_pointer() - mData;
  mSize += int(from - to);
  if (mGrown) {
    T* at = mGrownData.erase(mGrownData.begin() + from, mGrownData.begin() + to).get_pointer();
    mData = mGrownData.data();
    return iterator(at);
  }
  return iterator(mReserved.erase(mReserved.begin() + from, mReserved.begin() + to));
}

} // namespace rstl

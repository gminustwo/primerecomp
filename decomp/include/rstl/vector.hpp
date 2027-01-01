#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/construct.hpp"
#include "rstl/iterator.hpp"
#include "rstl/parameter.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "types.h"

namespace rstl {

// An allocator with something in it comes first, before the count.
template < typename T, typename Alloc = rmemory_allocator >
class vector : private Alloc {
public:
  typedef T value_type;
  typedef ulong size_type;
  typedef pointer_iterator< T, vector, Alloc > iterator;
  typedef const_pointer_iterator< T, vector, Alloc > const_iterator;

  inline vector() : mCount(0), mCapacity(0), mItems(nullptr) {}
  inline explicit vector(const Alloc& alloc)
  : Alloc(alloc), mCount(0), mCapacity(0), mItems(nullptr) {}
  inline explicit vector(ulong count)
  : mCount(int(count)), mCapacity(int(count)), mItems(nullptr) {
    if (mCount > 0) {
      this->allocate(mItems, count);
      for (ulong i = 0; i < count; ++i) {
        ::new (static_cast< void* >(mItems + i)) T();
      }
    }
  }
  inline vector(ulong count, const T& value)
  : mCount(int(count)), mCapacity(int(count)), mItems(nullptr) {
    if (count != 0) {
      this->allocate(mItems, count);
      for (ulong i = 0; i < count; ++i) {
        ::new (static_cast< void* >(mItems + i)) T(value);
      }
    }
  }
  inline explicit vector(CInputStream& in);
  template < typename It >
  inline vector(It first, It last, const Alloc& alloc)
  : Alloc(alloc), mCount(int(last - first)), mCapacity(mCount), mItems(nullptr) {
    if (mCount > 0) {
      this->allocate(mItems, ulong(mCount));
    }
    T* out = mItems;
    for (; first != last; ++first, ++out) {
      ::new (static_cast< void* >(out)) T(*first);
    }
  }
  vector(const vector& other)
  : Alloc(other), mCount(other.mCount), mCapacity(other.mCapacity), mItems(nullptr) {
    if (mCount != 0 || mCapacity != 0) {
      this->allocate(mItems, ulong(mCapacity));
      uninitialized_copy_n(other.mItems, ulong(mCount), mItems);
    }
  }
  inline vector(vector&& other)
  : Alloc(rstl::move(static_cast< Alloc& >(other)))
  , mCount(other.mCount)
  , mCapacity(other.mCapacity)
  , mItems(other.mItems) {
    other.mCount = 0;
    other.mCapacity = 0;
    other.mItems = nullptr;
  }
  ~vector() {
    destroy_n(mItems, ulong(mCount));
    this->deallocate(mItems);
  }
  vector& operator=(const vector& other);
  inline vector& operator=(vector&& other) {
    if (this != &other) {
      clear();
      this->deallocate(mItems);
      static_cast< Alloc& >(*this) = rstl::move(static_cast< Alloc& >(other));
      mCount = other.mCount;
      mCapacity = other.mCapacity;
      mItems = other.mItems;
      other.mCount = 0;
      other.mCapacity = 0;
      other.mItems = nullptr;
    }
    return *this;
  }

  inline const Alloc& get_allocator() const { return *this; }
  inline int size() const { return mCount; }
  inline int capacity() const { return mCapacity; }
  inline bool empty() const { return mCount == 0; }
  inline T* data() { return mItems; }
  inline const T* data() const { return mItems; }
  inline T& operator[](ulong i) { return mItems[i]; }
  inline const T& operator[](ulong i) const { return mItems[i]; }
  inline T& front() { return mItems[0]; }
  inline const T& front() const { return mItems[0]; }
  T& back() { return mItems[mCount - 1]; }
  const T& back() const { return mItems[mCount - 1]; }
  inline iterator begin() { return iterator(mItems); }
  inline iterator end() { return iterator(mItems + mCount); }
  inline const_iterator begin() const { return const_iterator(mItems); }
  inline const_iterator end() const { return const_iterator(mItems + mCount); }

  void reserve(ulong capacity);
  void reserve_back(ulong count) { reserve(ulong(mCount) + count); } // room for so many more
  void resize(ulong count, const T& value);
  void resize(ulong count);
  inline void resize_uninitialized(ulong count) { reserve(count); mCount = int(count); }
  void clear() {
    destroy_n(mItems, ulong(mCount));
    mCount = 0;
  }
  void assign(ulong count, typename value_parameter< T >::type value) {
    clear();
    reserve(count);
    for (ulong i = 0; i < count; ++i) {
      push_back(value);
    }
  }
  template < typename It >
  void assign(It first, It last);

  void push_back(const T& item) {
    grow_for_push_back();
    ::new (static_cast< void* >(mItems + mCount++)) T(item);
  }
  void push_back(T&& item) {
    grow_for_push_back();
    ::new (static_cast< void* >(mItems + mCount++)) T(rstl::move(item));
  }
  template < typename... Args >
  void emplace_back(Args&&... args) {
    grow_for_push_back();
    ::new (static_cast< void* >(mItems + mCount++)) T(rstl::forward< Args >(args)...);
  }
  // Leaves the allocators where they are, so only for those that keep nothing.
  inline void swap(vector& other) {
    const int count = mCount;
    mCount = other.mCount;
    other.mCount = count;
    const int capacity = mCapacity;
    mCapacity = other.mCapacity;
    other.mCapacity = capacity;
    T* const items = mItems;
    mItems = other.mItems;
    other.mItems = items;
  }
  inline void pop_back() {
    --mCount;
    mItems[mCount].~T();
  }
  template < typename... Args >
  iterator emplace(iterator at, Args&&... args);
  inline iterator insert(iterator at, const T& item) { return emplace(at, item); }
  template < typename It >
  void insert_into(iterator at, ulong count, It in);
  inline iterator erase(iterator at) { return erase(at, at + 1); }
  iterator erase(iterator first, iterator last);

  // Adds what a stream holds: a count, then the items; true when they can be read in one go.
  void push_back(CInputStream& in, false_type);
  void push_back(CInputStream& in, true_type);
  void PutTo(COutputStream& out) const;

private:
  inline void grow_for_push_back() {
    if (mCount >= mCapacity) {
      reserve(ulong(mCapacity == 0 ? 4 : mCapacity * 2));
    }
  }

  int mCount;
  int mCapacity;
  T* mItems;
};
CHECK_SIZEOF(vector< int >, 0x10);

template < typename T, typename Alloc >
void vector< T, Alloc >::reserve(ulong capacity) {
  if (ulong(mCapacity) >= capacity) {
    return;
  }
  T* items;
  this->allocate(items, capacity);
  uninitialized_move_n(mItems, ulong(mCount), items);
  destroy_n(mItems, ulong(mCount));
  this->deallocate(mItems);
  mItems = items;
  mCapacity = int(capacity);
}

template < typename T, typename Alloc >
vector< T, Alloc >& vector< T, Alloc >::operator=(const vector& other) {
  if (this == &other) {
    return *this;
  }
  clear();
  const Alloc& otherAlloc = other;
  if (other.mCount == 0) {
    this->deallocate(mItems);
    if (static_cast< const Alloc& >(*this) != otherAlloc) {
      static_cast< Alloc& >(*this) = otherAlloc;
    }
    mCount = 0;
    mCapacity = 0;
    mItems = nullptr;
  } else {
    if (static_cast< const Alloc& >(*this) != otherAlloc) {
      // The block is gone, but the vector still thinks it has it: that is how the game does it.
      this->deallocate(mItems);
      static_cast< Alloc& >(*this) = otherAlloc;
    }
    reserve(ulong(other.mCount));
    uninitialized_copy_n(other.mItems, ulong(other.mCount), mItems);
    mCount = other.mCount;
  }
  return *this;
}

template < typename T, typename Alloc >
void vector< T, Alloc >::resize(ulong count, const T& value) {
  const ulong old = ulong(mCount);
  if (old == count) {
    return;
  }
  if (old > count) {
    destroy_n(mItems + count, old - count);
  } else {
    reserve(count);
    for (ulong i = ulong(mCount); i < count; ++i) {
      ::new (static_cast< void* >(mItems + i)) T(value);
    }
  }
  mCount = int(count);
}

template < typename T, typename Alloc >
void vector< T, Alloc >::resize(ulong count) {
  const ulong old = ulong(mCount);
  if (old == count) {
    return;
  }
  if (old > count) {
    destroy_n(mItems + count, old - count);
  } else {
    reserve(count);
    T* item = mItems + mCount;
    for (ulong left = count - ulong(mCount); left != 0; --left) {
      ::new (static_cast< void* >(item)) T();
      ++item;
    }
  }
  mCount = int(count);
}

template < typename T, typename Alloc >
template < typename It >
void vector< T, Alloc >::assign(It first, It last) {
  clear();
  reserve(ulong(last - first));
  for (; first != last; ++first) {
    push_back(*first);
  }
}

template < typename T, typename Alloc >
template < typename... Args >
typename vector< T, Alloc >::iterator vector< T, Alloc >::emplace(iterator at, Args&&... args) {
  const long index = at.get_pointer() - mItems;
  const long count = mCount;
  if (uint(mCount + 1) > uint(mCapacity)) {
    ulong capacity = ulong(long(mCapacity == 0 ? 1 : mCapacity * 2));
    while (capacity < ulong(count + 1)) {
      capacity *= 2;
    }
    reserve(capacity);
  }
  for (long i = count; i > index; --i) {
    ::new (static_cast< void* >(mItems + i)) T(rstl::move(mItems[i - 1]));
    mItems[i - 1].~T();
  }
  ::new (static_cast< void* >(mItems + index)) T(rstl::forward< Args >(args)...);
  ++mCount;
  return iterator(mItems + index);
}

template < typename T, typename Alloc >
template < typename It >
void vector< T, Alloc >::insert_into(iterator at, ulong count, It in) {
  const long index = at.get_pointer() - mItems;
  const ulong needed = ulong(mCount) + count;
  if (needed > ulong(mCapacity)) {
    ulong capacity = ulong(long(mCapacity == 0 ? 4 : mCapacity * 2));
    while (capacity < needed) {
      capacity *= 2;
    }
    T* items;
    this->allocate(items, capacity);
    ulong out = 0;
    for (; long(out) < index; ++out) {
      ::new (static_cast< void* >(items + out)) T(mItems[out]);
    }
    for (ulong i = 0; i < count; ++i, ++in, ++out) {
      ::new (static_cast< void* >(items + out)) T(*in);
    }
    for (ulong i = ulong(index); i < ulong(mCount); ++i, ++out) {
      ::new (static_cast< void* >(items + out)) T(mItems[i]);
    }
    destroy_n(mItems, ulong(mCount));
    this->deallocate(mItems);
    mItems = items;
    mCapacity = int(capacity);
  } else {
    for (long i = mCount - 1; i >= index; --i) {
      ::new (static_cast< void* >(mItems + i + count)) T(mItems[i]);
      mItems[i].~T();
    }
    uninitialized_copy_n(in, count, mItems + index);
  }
  mCount += int(count);
}

template < typename T, typename Alloc >
typename vector< T, Alloc >::iterator vector< T, Alloc >::erase(iterator first, iterator last) {
  if (first == last) {
    return first;
  }
  for (iterator it = first; it != last; ++it) {
    (*it).~T();
  }
  ulong index = ulong(first - iterator(mItems));
  for (iterator it = last; it != end(); ++it, ++index) {
    ::new (static_cast< void* >(mItems + index)) T(rstl::move(*it));
    (*it).~T();
  }
  mCount = int(index);
  return first;
}

template < typename T, typename Alloc >
void vector< T, Alloc >::push_back(CInputStream& in, false_type) {
  const int count = in.ReadInt32();
  reserve(ulong(long(mCount) + count));
  for (int i = 0; i < count; ++i) {
    push_back(in.Get< T >());
  }
}

template < typename T, typename Alloc >
void vector< T, Alloc >::push_back(CInputStream& in, true_type) {
  const int count = in.ReadInt32();
  const int old = mCount;
  reserve(ulong(long(old) + count));
  T* items = mItems + old;
  mCount = old + count;
  in.ReadBytes(items, ulong(long(count)) * sizeof(T));
}

template < typename T, typename Alloc >
inline vector< T, Alloc >::vector(CInputStream& in) : mCount(0), mCapacity(0), mItems(nullptr) {
  // Bytes are read in one go.
  push_back(in, std::integral_constant< bool, sizeof(T) == 1 && !__is_class(T) >());
}

template < typename T, typename Alloc >
void vector< T, Alloc >::PutTo(COutputStream& out) const {
  out.WriteInt32(mCount);
  for (const_iterator it = begin(); it != end(); ++it) {
    coutput_stream_helper(*it, out);
  }
}

} // namespace rstl

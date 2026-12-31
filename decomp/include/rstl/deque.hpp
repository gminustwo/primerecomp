#pragma once

#include "rstl/construct.hpp"
#include "rstl/iterator.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "types.h"

namespace rstl {

template < typename It >
void destroy_range_helper(It first, It last, false_type) {
  for (; first != last; ++first) {
    destroy(&*first);
  }
}
template < typename It >
inline void destroy_range_helper(It, It, true_type) {}
template < typename It >
inline void destroy_range(It first, It last) {
  typedef typename remove_reference< decltype(*first) >::type item_type;
  destroy_range_helper(first, last, std::integral_constant< bool, __is_trivially_destructible(item_type) >());
}
template < typename It, typename Out >
const Out uninitialized_move(It first, It last, Out out) {
  for (; first != last; ++first, ++out) {
    ::new (static_cast< void* >(out)) typename remove_reference< decltype(*out) >::type(rstl::move(*first));
  }
  return out;
}

// A ring: grows and shrinks at both ends.
template < typename T, typename Alloc = rmemory_allocator >
class deque : private Alloc {
public:
  typedef ulong size_type;
  typedef T value_type;

  // By position, counted from the first item.
  class const_iterator {
  public:
    inline const_iterator(const deque* owner, ulong pos) : mOwner(const_cast< deque* >(owner)), mPos(pos) {}

    inline ulong get_position() const { return mPos; }
    inline const T& operator*() const { return mOwner->at(mPos); }
    inline const T* operator->() const { return &mOwner->at(mPos); }
    inline const_iterator& operator++() {
      ++mPos;
      return *this;
    }
    inline const_iterator& operator--() {
      --mPos;
      return *this;
    }
    inline const_iterator operator+(long n) const { return const_iterator(mOwner, mPos + n); }
    inline long operator-(const const_iterator& other) const { return long(mPos - other.mPos); }
    inline bool operator==(const const_iterator& other) const {
      return mOwner == other.mOwner && mPos == other.mPos;
    }
    inline bool operator!=(const const_iterator& other) const { return !(*this == other); }

  protected:
    deque* mOwner;
    ulong mPos;
  };
  class iterator : public const_iterator {
  public:
    inline iterator(deque* owner, ulong pos) : const_iterator(owner, pos) {}

    inline T& operator*() const { return this->mOwner->at(this->mPos); }
    inline T* operator->() const { return &this->mOwner->at(this->mPos); }
    inline iterator& operator++() {
      ++this->mPos;
      return *this;
    }
    inline iterator operator+(long n) const { return iterator(this->mOwner, this->mPos + n); }
  };

  inline deque() : mItems(nullptr), mFirst(0), mEnd(0), mCapacity(0), mCount(0) {}
  deque(const deque& other) : mItems(nullptr), mFirst(0), mEnd(0), mCapacity(0), mCount(0) {
    reserve(ulong(long(other.mCount)));
    insert_into(mCount, ulong(long(other.mCount)), other.begin());
  }
  inline ~deque() {
    destroy_range(begin(), end());
    mFirst = 0;
    mEnd = 0;
    mCount = 0;
    if (mItems != nullptr) {
      this->deallocate(mItems);
      mItems = nullptr;
    }
    mCapacity = 0;
  }

  // What this one had goes with the other one's ring. The other one keeps nothing.
  inline deque& operator=(deque&& other) {
    if (this != &other) {
      swap(other);
      destroy_range(other.begin(), other.end());
      other.mFirst = 0;
      other.mEnd = 0;
      other.mCount = 0;
      if (other.mItems != nullptr) {
        this->deallocate(other.mItems);
        other.mItems = nullptr;
      }
      other.mCapacity = 0;
    }
    return *this;
  }

  inline int size() const { return mCount; }
  inline int capacity() const { return mCapacity; }
  inline bool empty() const { return mCount == 0; }
  inline T& operator[](ulong i) { return at(i); }
  inline const T& operator[](ulong i) const { return const_cast< deque* >(this)->at(i); }
  inline T& front() { return at(0); }
  inline T& back() { return at(ulong(long(mCount - 1))); }
  inline iterator begin() { return iterator(this, 0); }
  inline iterator end() { return iterator(this, ulong(long(mCount))); }
  inline const_iterator begin() const { return const_iterator(this, 0); }
  inline const_iterator end() const { return const_iterator(this, ulong(long(mCount))); }

  void reserve(ulong capacity);
  inline void push_back(const T& item) { insert_into(mCount, 1, const_counting_iterator< T >(&item, 0)); }
  // Grows by itself first, unlike the others; the name is a guess.
  template < typename... Args >
  inline void emplace_back(Args&&... args) {
    if (mCount == mCapacity) {
      reserve(ulong(long(mCount * 2)));
    }
    const T item(static_cast< Args&& >(args)...);
    insert_into(mCount, 1, const_counting_iterator< T >(&item, 0));
  }
  inline void push_front(const T& item) { insert_into(0, 1, const_counting_iterator< T >(&item, 0)); }
  inline void pop_front() { internal_erase(begin(), 1); }
  inline void pop_back() { internal_erase(iterator(this, ulong(long(mCount - 1))), 1); }
  // For items without a destructor: the first one is in front again. The name is a guess.
  inline void forget_all() {
    mFirst = 0;
    mEnd = 0;
    mCount = 0;
  }
  inline void clear() { internal_erase(begin(), ulong(long(mCount))); }
  inline iterator erase(iterator at) { return internal_erase(at, 1); }
  inline iterator erase(iterator first, iterator last) {
    return first == last ? first : internal_erase(first, ulong(last - first));
  }
  // Leaves the allocators where they are, so only for those that keep nothing.
  inline void swap(deque& other) {
    T* const items = mItems;
    mItems = other.mItems;
    other.mItems = items;
    const ulong first = mFirst;
    mFirst = other.mFirst;
    other.mFirst = first;
    const ulong last = mEnd;
    mEnd = other.mEnd;
    other.mEnd = last;
    const int capacity = mCapacity;
    mCapacity = other.mCapacity;
    other.mCapacity = capacity;
    const int count = mCount;
    mCount = other.mCount;
    other.mCount = count;
  }

  template < typename It >
  void insert_into(long index, ulong count, It in);
  iterator internal_erase(iterator at, ulong count);

private:
  inline ulong wrap(ulong i) const { return i - (i < ulong(long(mCapacity)) ? 0 : ulong(long(mCapacity))); }
  inline T& at(ulong i) { return mItems[wrap(mFirst + i)]; }
  // Also in front of the first item.
  inline T& around(long i) {
    const long pos = long(mFirst) + i;
    return mItems[pos + (pos < 0 ? long(mCapacity) : pos < mCapacity ? 0 : -long(mCapacity))];
  }

  T* mItems;
  ulong mFirst;
  ulong mEnd;
  int mCapacity;
  int mCount;
};
CHECK_SIZEOF(deque< int >, 0x20);

template < typename T, typename Alloc >
void deque< T, Alloc >::reserve(ulong capacity) {
  if (ulong(long(mCapacity)) >= capacity) {
    return;
  }
  T* items;
  this->allocate(items, capacity);
  uninitialized_move(begin(), end(), items);
  destroy_range(begin(), end());
  if (mItems != nullptr) {
    this->deallocate(mItems);
  }
  mItems = items;
  mFirst = 0;
  mCapacity = int(capacity);
  mEnd = wrap(ulong(long(mCount)));
}

template < typename T, typename Alloc >
template < typename It >
void deque< T, Alloc >::insert_into(long index, ulong count, It in) {
  ulong needed = ulong(long(mCount)) + count;
  if (needed >= ulong(long(mCapacity))) {
    needed = needed > 4 ? needed : 4;
    if (needed > ulong(long(mCapacity))) {
      ulong capacity = ulong(long(mCapacity * 2 > 4 ? mCapacity * 2 : 4));
      while (capacity < needed) {
        capacity *= 2;
      }
      reserve(capacity);
    }
  }
  if (index == 0) {
    mFirst = wrap(ulong(long(mCapacity)) - count + mFirst);
    for (ulong i = 0; i < count; ++i, ++in) {
      ::new (static_cast< void* >(&at(i))) T(*in);
    }
  } else if (index == mCount) {
    for (ulong i = 0; i < count; ++i, ++in) {
      ::new (static_cast< void* >(mItems + wrap(mEnd + i))) T(*in);
    }
    mEnd = wrap(mEnd + count);
  } else if (index < mCount / 2) {
    for (long i = 0; i < index; ++i) {
      T& item = at(ulong(i));
      ::new (static_cast< void* >(&around(i - long(count)))) T(item);
      item.~T();
    }
    // Only right for one item: more would have to start further in front.
    for (ulong i = 0; i < count; ++i, ++in) {
      ::new (static_cast< void* >(&around(index - 1 + long(i)))) T(*in);
    }
    mFirst = wrap(ulong(long(mCapacity)) - count + mFirst);
  } else {
    for (long i = mCount - 1; i >= index; --i) {
      T& item = at(ulong(i));
      ::new (static_cast< void* >(&at(ulong(i) + count))) T(item);
      item.~T();
    }
    for (ulong i = 0; i < count; ++i, ++in) {
      ::new (static_cast< void* >(&at(ulong(index) + i))) T(*in);
    }
    mEnd = wrap(mEnd + count);
  }
  mCount += int(count);
}

template < typename T, typename Alloc >
typename deque< T, Alloc >::iterator deque< T, Alloc >::internal_erase(iterator at_, ulong count) {
  const ulong index = at_.get_position();
  for (ulong i = 0; i < count; ++i) {
    at(index + i).~T();
  }
  if (ulong(long(mCount)) - (index + count) > index) {
    for (long i = long(index) - 1; i >= 0; --i) {
      T& item = around(i);
      ::new (static_cast< void* >(&around(long(count) + i))) T(item);
      item.~T();
    }
    mFirst = wrap(mFirst + count);
  } else {
    for (ulong i = index; i < ulong(long(mCount)) - count; ++i) {
      T& item = at(i + count);
      ::new (static_cast< void* >(&at(i))) T(item);
      item.~T();
    }
    mEnd = wrap(ulong(long(mCapacity)) - count + mEnd);
  }
  mCount -= int(count);
  return at_;
}

} // namespace rstl

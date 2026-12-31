#pragma once

#include "rstl/intrusive_list_hook.hpp"
#include "types.h"

namespace rstl {

// Doesn't own its objects. The functions' names are guesses.
template < typename Accessor >
class intrusive_list {
public:
  typedef typename Accessor::value_type value_type;

  inline intrusive_list() : mFirst(nullptr), mLast(nullptr), mCount(0) {}
  inline ~intrusive_list() { clear(); }

  inline ulong size() const { return mCount; }
  inline bool empty() const { return mFirst == nullptr; }
  inline value_type* first() const { return mFirst; }
  inline value_type* last() const { return mLast; }
  static inline value_type* next(const value_type& item) { return Accessor::get(item).mNext; }
  static inline value_type* previous(const value_type& item) { return Accessor::get(item).mPrev; }

  // An object alone in a list looks like one in none, except to the list.
  inline bool contains(const value_type* item) const {
    return mFirst == item || Accessor::get(*item).mNext != nullptr || Accessor::get(*item).mPrev != nullptr;
  }

  inline void push_back(value_type& item) {
    value_type* before = mLast;
    Accessor::get(item).mPrev = before;
    if (before != nullptr) {
      Accessor::get(*before).mNext = &item;
    }
    Accessor::get(item).mNext = nullptr;
    ++mCount;
    if (mFirst == nullptr) {
      mFirst = &item;
    }
    if (mLast == before) {
      mLast = &item;
    }
  }
  inline void push_front(value_type& item) {
    value_type* after = mFirst;
    Accessor::get(item).mPrev = nullptr;
    Accessor::get(item).mNext = after;
    if (after != nullptr) {
      Accessor::get(*after).mPrev = &item;
    }
    ++mCount;
    if (mFirst == after) {
      mFirst = &item;
    }
    if (mLast == nullptr) {
      mLast = &item;
    }
  }
  inline void remove(value_type& item) {
    if (mFirst == &item) {
      mFirst = Accessor::get(item).mNext;
    }
    if (mLast == &item) {
      mLast = Accessor::get(item).mPrev;
    }
    --mCount;
    if (Accessor::get(item).mPrev != nullptr) {
      Accessor::get(*Accessor::get(item).mPrev).mNext = Accessor::get(item).mNext;
    }
    if (Accessor::get(item).mNext != nullptr) {
      Accessor::get(*Accessor::get(item).mNext).mPrev = Accessor::get(item).mPrev;
    }
    Accessor::get(item).mPrev = nullptr;
    Accessor::get(item).mNext = nullptr;
  }
  // The other's objects instead of its own.
  inline void take(intrusive_list& other) {
    mFirst = other.mFirst;
    mLast = other.mLast;
    mCount = other.mCount;
    other.mFirst = nullptr;
    other.mLast = nullptr;
    other.mCount = 0;
  }
  inline void clear() {
    for (value_type* item = mFirst; item != nullptr;) {
      value_type* after = Accessor::get(*item).mNext;
      remove(*item);
      item = after;
    }
  }

private:
  value_type* mFirst;
  value_type* mLast;
  ulong mCount;
};

} // namespace rstl

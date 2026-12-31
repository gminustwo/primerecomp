#pragma once

#include "rstl/construct.hpp"
#include "rstl/new.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "types.h"

namespace rstl {

// A ring of nodes that ends at one stored inside the list.
template < typename T, typename Alloc = rmemory_allocator >
class list : private Alloc {
  struct node_base {
    node_base* mPrev;
    node_base* mNext;
  };
  struct node : node_base {
    T mItem;
  };

public:
  typedef T value_type;

  class iterator {
  public:
    inline iterator() : mNode(nullptr) {}
    inline explicit iterator(node_base* at) : mNode(at) {}

    inline T& operator*() const { return static_cast< node* >(mNode)->mItem; }
    inline T* operator->() const { return &static_cast< node* >(mNode)->mItem; }
    inline iterator& operator++() {
      mNode = mNode->mNext;
      return *this;
    }
    inline iterator& operator--() {
      mNode = mNode->mPrev;
      return *this;
    }
    inline bool operator==(const iterator& other) const { return mNode == other.mNode; }
    inline bool operator!=(const iterator& other) const { return mNode != other.mNode; }

  private:
    node_base* mNode;

    friend class list;
  };

  inline list() : mFirst(&mEndNode), mEnd(&mEndNode), mCount(0) {
    mEndNode.mPrev = &mEndNode;
    mEndNode.mNext = &mEndNode;
  }
  inline explicit list(const Alloc& alloc) : Alloc(alloc), mFirst(&mEndNode), mEnd(&mEndNode), mCount(0) {
    mEndNode.mPrev = &mEndNode;
    mEndNode.mNext = &mEndNode;
  }
  inline list(list&& other)
  : Alloc(static_cast< const Alloc& >(other)), mFirst(other.mFirst), mEnd(&mEndNode), mCount(other.mCount) {
    mEndNode.mPrev = other.mEnd->mPrev;
    mEndNode.mNext = other.mEnd->mNext;
    if (mCount != 0) {
      mEndNode.mNext->mPrev = mEnd;
      mEnd->mPrev->mNext = mEnd;
    } else {
      mFirst = mEnd;
      mEndNode.mPrev = mEnd;
      mEndNode.mNext = mEnd;
    }
    other.mCount = 0;
    other.mFirst = other.mEnd;
    other.mEnd->mNext = other.mEnd;
    other.mEnd->mPrev = other.mEnd;
  }
  inline ~list() {
    for (node_base* it = mFirst; it != mEnd;) {
      node_base* next = it->mNext;
      static_cast< node* >(it)->mItem.~T();
      Alloc::deallocate(static_cast< node* >(it));
      it = next;
    }
    mEndNode.mPrev = nullptr;
    mEndNode.mNext = nullptr;
  }

  inline int size() const { return mCount; }
  inline bool empty() const { return mCount == 0; }
  inline iterator begin() const { return iterator(mFirst); }
  inline iterator end() const { return iterator(mEnd); }
  inline T& front() const { return static_cast< node* >(mFirst)->mItem; }
  inline T& back() const { return static_cast< node* >(mEnd->mPrev)->mItem; }

  // Keeps its own allocator.
  list& operator=(const list& other) {
    if (this != &other) {
      for (iterator it = begin(), last = end(); it != last;) {
        it = erase(it);
      }
      for (iterator it = other.begin(); it != other.end(); ++it) {
        push_back(*it);
      }
    }
    return *this;
  }

  // Lets go of its own, then takes the other's, which is empty afterwards. Keeps its own allocator.
  inline list& operator=(list&& other) {
    if (this != &other) {
      clear();
      mFirst = other.mFirst;
      mEnd->mPrev = other.mEnd->mPrev;
      mEnd->mNext = other.mEnd->mNext;
      mCount = other.mCount;
      if (mCount != 0) {
        mEnd->mNext->mPrev = mEnd;
        mEnd->mPrev->mNext = mEnd;
      } else {
        mFirst = mEnd;
        mEnd->mNext = mEnd;
        mEnd->mPrev = mEnd;
      }
      other.mCount = 0;
      other.mFirst = other.mEnd;
      other.mEnd->mNext = other.mEnd;
      other.mEnd->mPrev = other.mEnd;
    }
    return *this;
  }

  inline iterator insert(iterator before, const T& item) { return insert_into(before, item); }
  inline iterator insert(iterator before, T&& item) { return insert_into(before, rstl::move(item)); }
  inline void clear() {
    for (iterator it = begin(), last = end(); it != last;) {
      it = erase(it);
    }
  }
  template < typename... Args >
  inline iterator emplace_front(Args&&... args) {
    return insert_into(begin(), rstl::forward< Args >(args)...);
  }
  inline iterator push_back(const T& item) { return insert_into(end(), item); }
  inline iterator push_back(T&& item) { return insert_into(end(), rstl::move(item)); }
  inline iterator erase(iterator at) {
    node_base* const old = at.mNode;
    node_base* const next = old->mNext;
    if (mFirst == old) {
      mFirst = next;
    }
    old->mPrev->mNext = old->mNext;
    old->mNext->mPrev = old->mPrev;
    static_cast< node* >(old)->mItem.~T();
    Alloc::deallocate(static_cast< node* >(old));
    --mCount;
    return iterator(next);
  }

  // Changes the places of two, not their contents. The game inlines it; the name is a guess.
  inline void swap_nodes(iterator first, iterator second) {
    node_base* const a = first.mNode;
    node_base* const b = second.mNode;
    if (mFirst == a) {
      mFirst = b;
    } else if (mFirst == b) {
      mFirst = a;
    }
    node_base* const beforeB = b->mPrev;
    node_base* const afterB = b->mNext;
    node_base* const afterA = a->mNext;
    node_base* beforeA = a;
    if (afterB != a) {
      beforeA = a->mPrev;
      afterB->mPrev = a;
      a->mNext = afterB;
    }
    beforeA->mNext = b;
    b->mPrev = beforeA;
    if (beforeB != a) {
      beforeB->mNext = a;
      a->mPrev = beforeB;
      afterA->mPrev = b;
      b->mNext = afterA;
    } else {
      b->mNext = a;
      a->mPrev = b;
    }
  }

private:
  list(const list&) = delete;

  template < typename... Args >
  inline iterator insert_into(iterator before, Args&&... args) {
    node_base* const next = before.mNode;
    node_base* const prev = next->mPrev;
    uchar* memory; // without the padding a node may end with
    Alloc::allocate(memory, sizeof(node_base) + sizeof(T));
    node* const added = reinterpret_cast< node* >(memory);
    added->mPrev = prev;
    added->mNext = next;
    ::new (static_cast< void* >(&added->mItem)) T(rstl::forward< Args >(args)...);
    if (mFirst == next) {
      mFirst = added;
    }
    added->mPrev->mNext = added;
    added->mNext->mPrev = added;
    ++mCount;
    return iterator(added);
  }

  node_base* mFirst;
  node_base* mEnd;
  node_base mEndNode;
  int mCount;
};

} // namespace rstl

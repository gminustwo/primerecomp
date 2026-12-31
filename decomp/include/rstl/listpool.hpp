#pragma once

#include "Kyoto/Alloc/CMemory.hpp"
#include "rstl/construct.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "types.h"

namespace rstl {
// A list whose nodes hold up to N items each.
template < typename T, int N, typename Alloc = rmemory_allocator >
class listpool {
public:
  struct node_base {
    node_base* mPrev;
    node_base* mNext;
    ulong mCount;
  };
  struct node : node_base {
    alignas(T) char mItems[N * sizeof(T)];

    // Signed: with an unsigned one the compiler takes it that no item can lie over mCount, and keeps that in a register.
    inline T* get(ulong i) { return reinterpret_cast< T* >(mItems) + long(i); }
  };

  class iterator {
  public:
    inline iterator(node* n, ulong index) : mNode(n), mIndex(index) {}
    inline T& operator*() const { return *mNode->get(mIndex); }
    inline T* operator->() const { return mNode->get(mIndex); }
    inline iterator& operator++() {
      if (mIndex == mNode->mCount - 1) {
        mNode = static_cast< node* >(mNode->mNext);
        mIndex = 0;
      } else {
        ++mIndex;
      }
      return *this;
    }
    inline bool operator==(const iterator& other) const {
      return mNode == other.mNode && mIndex == other.mIndex;
    }
    inline bool operator!=(const iterator& other) const { return !(*this == other); }

    node* mNode;
    ulong mIndex;
  };

  inline listpool() : mStart(end_node()), mEnd(end_node()), mSize(0) {
    mEmpty.mPrev = end_node();
    mEmpty.mNext = end_node();
    mEmpty.mCount = 0;
  }
  // Every item of the copy gets a node of its own: the end is where they go, and it has no room.
  inline listpool(const listpool& other) : listpool() {
    iterator last(other.mEnd, 0);
    for (iterator it(other.mStart, 0); it != last; ++it) {
      do_insert(end_node(), 0, *it);
    }
  }
  inline ~listpool() {
    node* it = mStart;
    while (it != mEnd) {
      node* next = static_cast< node* >(it->mNext);
      it->mCount = 0;
      Alloc::deallocate(it);
      it = next;
    }
  }

  inline iterator begin() { return iterator(mStart, 0); }
  inline iterator end() { return iterator(mEnd, 0); }
  inline int size() const { return mSize; }
  inline bool empty() const { return mSize == 0; }
  inline const T& back() const {
    node* last = static_cast< node* >(mEnd->mPrev);
    return *last->get(last->mCount - 1);
  }

  inline void push_back(const T& item) {
    node* last = static_cast< node* >(mEnd->mPrev);
    do_insert(last, last->mCount, item);
  }
  // Returns what comes after it.
  inline iterator erase(iterator at) {
    node* n = at.mNode;
    --mSize;
    n->get(at.mIndex)->~T();
    for (ulong i = at.mIndex; i < n->mCount - 1; ++i) {
      ::new (static_cast< void* >(n->get(i))) T(rstl::move(*n->get(i + 1)));
    }
    --n->mCount;
    if (n->mCount == 0) {
      if (mStart == n) {
        mStart = static_cast< node* >(n->mNext);
      }
      n->mPrev->mNext = n->mNext;
      n->mNext->mPrev = n->mPrev;
      node* next = static_cast< node* >(n->mNext);
      Alloc::deallocate(n);
      return iterator(next, 0);
    }
    if (n->mCount == at.mIndex) {
      return iterator(static_cast< node* >(n->mNext), 0);
    }
    return at;
  }
  inline void clear() {
    const iterator last = end();
    for (iterator it = begin(); it != last;) {
      it = erase(it);
    }
  }

private:
  iterator do_insert(node* n, ulong index, const T& item);
  inline node* new_node(node_base* prev, node_base* next) {
    node* n;
    Alloc::allocate(n, 1);
    n->mPrev = prev;
    n->mNext = next;
    n->mCount = 1;
    return n;
  }
  inline node* end_node() { return static_cast< node* >(&mEmpty); }

  node* mStart;
  node* mEnd;
  node_base mEmpty;
  int mSize;
};

template < typename T, int N, typename Alloc >
typename listpool< T, N, Alloc >::iterator
listpool< T, N, Alloc >::do_insert(node* n, ulong index, const T& item) {
  ++mSize;
  if (n != mEnd && n->mCount < ulong(N)) {
    for (ulong i = n->mCount; i != index; --i) {
      ::new (static_cast< void* >(n->get(i))) T(rstl::move(*n->get(i - 1)));
    }
    ::new (static_cast< void* >(n->get(index))) T(item);
    ++n->mCount;
    return iterator(n, index);
  }
  if (index == ulong(N)) {
    node* after = new_node(n, n->mNext);
    ::new (static_cast< void* >(after->get(0))) T(item);
    after->mNext->mPrev = after;
    after->mPrev->mNext = after;
    return iterator(after, 0);
  }
  if (index == 0) {
    node* before = new_node(n->mPrev, n);
    ::new (static_cast< void* >(before->get(0))) T(item);
    if (mStart == n) {
      mStart = before;
    }
    before->mPrev->mNext = before;
    before->mNext->mPrev = before;
    return iterator(before, 0);
  }
  // A full one: its last item goes to a node before it, which is how the game has it.
  node* before = new_node(n->mPrev, n);
  ::new (static_cast< void* >(before->get(0))) T(rstl::move(*n->get(n->mCount - 1)));
  --n->mCount;
  for (ulong i = n->mCount; i != index; --i) {
    ::new (static_cast< void* >(n->get(i))) T(rstl::move(*n->get(i - 1)));
  }
  ::new (static_cast< void* >(n->get(index))) T(item);
  ++n->mCount;
  before->mPrev->mNext = before;
  before->mNext->mPrev = before;
  return iterator(n, index);
}
} // namespace rstl

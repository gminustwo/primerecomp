#pragma once

#include "types.h"

// The game uses Boost's queue. This one is written for this project from how the game's works, and has only
// what the game uses. The names of everything but queue, capacity and do_push are guesses.
namespace boost {
namespace lockfree {

template < size_t N >
struct capacity;

template < typename T, typename... Options >
class queue;

// A linked list whose first node has been taken already. All the nodes are in the queue. Whatever leads
// to one is its index with a count of the changes, so that an old one isn't mistaken for the current one.
template < typename T, size_t N >
class queue< T, capacity< N > > {
public:
  queue() : mHead(0), mTail(0) {
    __atomic_store_n(&mFree, kNone, __ATOMIC_RELAXED);
    for (uint i = 0; i < kNodes; ++i) {
      GetStorage()[i].mNext.mIndex = kNone;
      ReleaseUnsafe(i);
    }
    const uint first = IndexOf(Take());
    if (first != kNone) {
      GetStorage()[first].mNext = SLink(kNone);
    }
    __atomic_store_n(&mHead, first, __ATOMIC_RELAXED);
    __atomic_store_n(&mTail, first, __ATOMIC_RELEASE);
  }

  ~queue() {
    while (PopUnsafe()) {
    }
    ReleaseUnsafe(ushort(__atomic_load_n(&mHead, __ATOMIC_RELAXED)));
  }

  inline bool push(const T& item) { return do_push< false >(item); }

  bool pop(T& item) {
    for (;;) {
      uint head = __atomic_load_n(&mHead, __ATOMIC_ACQUIRE);
      SNode* node = GetNode(head);
      uint tail = __atomic_load_n(&mTail, __ATOMIC_ACQUIRE);
      const uint next = __atomic_load_n(&node->mNext.mBits, __ATOMIC_ACQUIRE);
      SNode* nextNode = GetNode(next);
      if (head != __atomic_load_n(&mHead, __ATOMIC_ACQUIRE)) {
        continue;
      }
      if (ushort(head) == ushort(tail)) {
        if (nextNode == nullptr) {
          return false;
        }
        Exchange(mTail, tail, After(tail, ushort(next)));
      } else if (nextNode != nullptr) {
        const T result = nextNode->mItem;
        if (Exchange(mHead, head, After(head, ushort(next)))) {
          item = result;
          Release(ushort(head));
          return true;
        }
      }
    }
  }

private:
  enum : uint { kNodes = N + 1, kNone = N + 1 };

  union SLink {
    inline SLink() {}
    inline explicit SLink(uint bits) : mBits(bits) {}

    uint mBits; // the count in the upper half
    ushort mIndex;
  };
  struct SNode {
    SLink mNext;
    T mItem;
    uchar mPadding[64 - 8 - sizeof(T)];
  };

  template < bool Bounded >
  bool do_push(const T& item) {
    SNode* node = Take();
    if (node == nullptr) {
      return false;
    }
    node->mItem = item;
    const uint none = After(node->mNext.mBits, kNone);
    __atomic_store_n(&node->mNext.mBits, none, __ATOMIC_RELEASE);
    const uint index = IndexOf(node);
    for (;;) {
      uint tail = __atomic_load_n(&mTail, __ATOMIC_ACQUIRE);
      SNode* last = GetNode(tail);
      uint next = __atomic_load_n(&last->mNext.mBits, __ATOMIC_ACQUIRE);
      SNode* nextNode = GetNode(next);
      if (tail != __atomic_load_n(&mTail, __ATOMIC_ACQUIRE)) {
        continue;
      }
      if (nextNode != nullptr) {
        Exchange(mTail, tail, After(tail, ushort(next)));
      } else if (Exchange(last->mNext.mBits, next, After(next, index))) {
        __atomic_compare_exchange_n(&mTail, &tail, After(tail, index), false, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE);
        return true;
      }
    }
  }

  static inline uint After(uint link, uint index) { return ((link + 0x10000) & 0xffff0000) | index; }
  static inline bool Exchange(uint& link, uint& from, uint to) {
    return __atomic_compare_exchange_n(&link, &from, to, true, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE);
  }

  inline SNode* GetStorage() const { return reinterpret_cast< SNode* >((ulong(mStorage) + 63) & ~63ul); }
  inline SNode* GetNode(uint link) const { return ushort(link) == kNone ? nullptr : GetStorage() + ushort(link); }
  inline uint IndexOf(const SNode* node) const { return node == nullptr ? uint(kNone) : ushort(node - GetStorage()); }

  // One of the free nodes.
  inline SNode* Take() {
    uint free = __atomic_load_n(&mFree, __ATOMIC_ACQUIRE);
    for (;;) {
      SNode* node = GetNode(free);
      if (node == nullptr) {
        return nullptr;
      }
      if (Exchange(mFree, free, After(free, node->mNext.mIndex))) {
        return node;
      }
    }
  }
  inline void Release(uint index) {
    SNode* node = GetStorage() + index;
    uint free = __atomic_load_n(&mFree, __ATOMIC_ACQUIRE);
    do {
      node->mNext.mIndex = ushort(free);
    } while (!Exchange(mFree, free, (free & 0xffff0000) | index));
  }
  // The next two are for when nobody else has the queue.
  inline void ReleaseUnsafe(uint index) {
    const uint free = __atomic_load_n(&mFree, __ATOMIC_ACQUIRE);
    GetStorage()[index].mNext.mIndex = ushort(free);
    __atomic_store_n(&mFree, (free & 0xffff0000) | index, __ATOMIC_RELEASE);
  }
  inline bool PopUnsafe() {
    for (;;) {
      const uint head = __atomic_load_n(&mHead, __ATOMIC_RELAXED);
      const uint tail = __atomic_load_n(&mTail, __ATOMIC_RELAXED);
      const uint next = __atomic_load_n(&GetNode(head)->mNext.mBits, __ATOMIC_RELAXED);
      if (ushort(head) == ushort(tail)) {
        if (ushort(next) == kNone) {
          return false;
        }
        __atomic_store_n(&mTail, After(tail, ushort(next)), __ATOMIC_RELEASE);
      } else if (ushort(next) != kNone) {
        __atomic_store_n(&mHead, After(head, ushort(next)), __ATOMIC_RELEASE);
        ReleaseUnsafe(ushort(head));
        return true;
      }
    }
  }

  uint mHead;
  uchar mPadding0[60];
  uint mTail;
  uchar mPadding1[60];
  uchar mStorage[(kNodes + 1) * sizeof(SNode)];
  uint mFree;
};

} // namespace lockfree
} // namespace boost

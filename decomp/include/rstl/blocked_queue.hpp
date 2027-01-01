#pragma once

#include "Kyoto/Basics/CBasics.hpp"
#include "rstl/allocator_container.hpp"
#include "rstl/construct.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/new.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "types.h"

namespace rstl {

// How many blocks a queue keeps for later. The names of the fields are guesses.
struct blocked_queue_padding_data {
  ulong mAtEachEnd;
  ulong mAtLeast;
  int mCompact; // 1: the elements also move to the start of their first block
};

// How the elements are passed to a queue; the names are guesses. A pointer goes by value, and only so.
template < typename T >
struct blocked_queue_param {
  typedef const T& type;
  typedef T rvalue;
};
template < typename T >
struct blocked_queue_param< T* > {
  typedef T* type;
  struct rvalue {};
};

// A queue in blocks of N elements. A block that runs empty stays in the list; most names inside are
// guesses.
template < typename T, ulong N, typename Alloc = rmemory_allocator >
class blocked_queue : private allocator_container< Alloc, true > {
  struct block : intrusive_list_hook< block, 0, true > {
    inline T* data() { return reinterpret_cast< T* >(mData); }

    alignas(T) char mData[N * sizeof(T)];
  };
  typedef allocator_container< Alloc, true > allocator;
  typedef intrusive_list< intrusive_inheritance_hook_accessor< intrusive_list_hook< block, 0, true > > > block_list;

  // Where an element is.
  struct value_type_index {
    inline value_type_index() : mBlock(nullptr), mIndex(0) {}
    inline value_type_index(block* in, ulong index) : mBlock(in), mIndex(index) {}

    inline bool operator==(const value_type_index& other) const {
      return mBlock == other.mBlock && mIndex == other.mIndex;
    }
    inline value_type_index next() const {
      return mIndex + 1 == N ? value_type_index(mBlock->mNext, 0)
                             : value_type_index(mBlock, mIndex + 1);
    }
    inline T& operator*() const { return mBlock->data()[mIndex]; }

    static void increment_index(value_type_index& at) {
      ++at.mIndex;
      if (at.mIndex == N) {
        at.mBlock = at.mBlock->mNext;
        at.mIndex = 0;
      }
    }
    static void decrement_index(value_type_index& at) {
      if (at.mIndex == 0) {
        at.mBlock = at.mBlock->mPrev;
        at.mIndex = N - 1;
      } else {
        --at.mIndex;
      }
    }

    block* mBlock;
    ulong mIndex;
  };

public:
  class iterator {
  public:
    inline explicit iterator(const value_type_index& at) : mAt(at) {}
    inline T& operator*() const { return *mAt; }
    inline T* operator->() const { return &*mAt; }
    inline iterator& operator++() {
      mAt = mAt.next();
      return *this;
    }
    inline bool operator==(const iterator& other) const { return mAt == other.mAt; }
    inline bool operator!=(const iterator& other) const { return !(mAt == other.mAt); }

  private:
    value_type_index mAt;
  };

  inline blocked_queue() : mSize(0) {}
  inline blocked_queue(blocked_queue&& other) : mFront(other.mFront), mBack(other.mBack), mSize(other.mSize) {
    mBlocks.take(other.mBlocks);
    other.mFront = value_type_index();
    other.mBack = value_type_index();
    other.mSize = 0;
  }
  ~blocked_queue() {
    clear();
    while (!mBlocks.empty()) {
      free_block(mBlocks.first());
    }
  }

  inline int size() const { return mSize; }
  inline bool empty() const { return mSize == 0; }
  inline iterator begin() { return iterator(empty() ? mBack : mFront); }
  inline iterator end() { return iterator(empty() ? mBack : mBack.next()); }

  void push_back(typename blocked_queue_param< T >::type item) {
    push_implementation< const T& >(item, mBack, 0, [](block_list& blocks) -> block& { return *blocks.first(); },
                                    [](block_list& blocks) -> block& { return *blocks.last(); }, &allocate_block_at_end,
                                    &value_type_index::increment_index);
  }
  void push_back(typename blocked_queue_param< T >::rvalue&& item) {
    push_implementation< T&& >(rstl::move(item), mBack, 0, [](block_list& blocks) -> block& { return *blocks.first(); },
                               [](block_list& blocks) -> block& { return *blocks.last(); }, &allocate_block_at_end,
                               &value_type_index::increment_index);
  }
  void push_front(typename blocked_queue_param< T >::type item) {
    push_implementation< const T& >(item, mFront, N - 1, [](block_list& blocks) -> block& { return *blocks.last(); },
                                    [](block_list& blocks) -> block& { return *blocks.first(); }, &allocate_block_at_start,
                                    &value_type_index::decrement_index);
  }
  inline void pop_front() {
    (*mFront).~T();
    --mSize;
    if (mFront == mBack) {
      mFront = mBack = value_type_index();
    } else {
      mFront = mFront.next();
    }
  }
  inline void clear() {
    while (!empty()) {
      pop_front();
    }
  }

  // Frees the empty blocks beyond the padding, or makes those that are missing.
  void shrink_by_block(const blocked_queue_padding_data& padding);

private:
  blocked_queue(const blocked_queue&) = delete;
  blocked_queue& operator=(const blocked_queue&) = delete;

  static inline block* new_block() {
    block* made;
    Alloc::allocate(made, 1);
    made->mPrev = nullptr;
    made->mNext = nullptr;
    return made;
  }
  static void allocate_block_at_start(allocator&, block_list& blocks) { blocks.push_front(*new_block()); }
  static void allocate_block_at_end(allocator&, block_list& blocks) { blocks.push_back(*new_block()); }
  inline void free_block(block* gone) {
    mBlocks.remove(*gone);
    Alloc::deallocate(gone);
  }

  // Puts it after the place, in the direction that the functions say; the index is where a block starts then.
  template < typename Arg >
  void push_implementation(Arg item, value_type_index& place, ulong index, block& (*const& nearest)(block_list&),
                           block& (*const& farthest)(block_list&), void (*const& allocate)(allocator&, block_list&),
                           void (*const& step)(value_type_index&)) {
    if (mBlocks.empty()) {
      allocate_block_at_start(*this, mBlocks);
    }
    if (place.mBlock == nullptr) {
      mBack = value_type_index(&nearest(mBlocks), index);
      mFront = mBack;
    } else {
      value_type_index next = place;
      step(next);
      if (next.mBlock == nullptr) {
        allocate(*this, mBlocks);
        next = value_type_index(&farthest(mBlocks), index);
      }
      place = next;
    }
    ::new (static_cast< void* >(&*place)) T(static_cast< Arg >(item));
    ++mSize;
  }

  // For shrink_by_block, which keeps the blocks it takes out until it knows how many it needs.
  static inline block* reuse_block(block_list& gone) {
    if (gone.empty()) {
      return new_block();
    }
    block* found = gone.first();
    gone.remove(*found);
    return found;
  }

  value_type_index mFront;
  value_type_index mBack;
  block_list mBlocks;
  int mSize;
};

template < typename T, ulong N, typename Alloc >
void blocked_queue< T, N, Alloc >::shrink_by_block(const blocked_queue_padding_data& padding) {
  if (mSize == 0) {
    ulong most = padding.mAtEachEnd * 2;
    if (most < padding.mAtLeast) {
      most = padding.mAtLeast;
    }
    if (most == 0) {
      while (!mBlocks.empty()) {
        free_block(mBlocks.first());
      }
    } else {
      while (mBlocks.size() > most) {
        free_block(mBlocks.last());
      }
      while (mBlocks.size() < most) {
        mBlocks.push_back(*new_block());
      }
    }
    return;
  }

  if (mFront.mIndex != 0 && padding.mCompact == 1) {
    value_type_index from = mFront;
    value_type_index to(mBlocks.first(), 0);
    mFront = to;
    for (int i = 0; i < mSize; ++i) {
      CBasics::FastMemCopy(&*to, &*from, sizeof(T));
      if (mBack == from) {
        break;
      }
      from = from.next();
      to = to.next();
    }
    mBack = to;
  }

  block_list gone;
  while (mBlocks.first() != mFront.mBlock) {
    block* const before = mBlocks.first();
    mBlocks.remove(*before);
    gone.push_back(*before);
  }
  while (mBlocks.last() != mBack.mBlock) {
    block* const after = mBlocks.last();
    mBlocks.remove(*after);
    gone.push_back(*after);
  }
  for (ulong i = 0; i < padding.mAtEachEnd; ++i) {
    mBlocks.push_front(*reuse_block(gone));
  }
  for (ulong i = 0; i < padding.mAtEachEnd; ++i) {
    mBlocks.push_back(*reuse_block(gone));
  }
  if (mBlocks.size() < padding.mAtLeast) {
    ulong missing = padding.mAtLeast - mBlocks.size();
    ulong half = missing / 2;
    for (ulong i = 0; i < half; ++i) {
      mBlocks.push_front(*reuse_block(gone));
    }
    for (ulong i = 0; i < missing - half; ++i) {
      mBlocks.push_back(*reuse_block(gone));
    }
  }
  while (!gone.empty()) {
    Alloc::deallocate(reuse_block(gone));
  }
}

} // namespace rstl

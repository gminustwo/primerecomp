#pragma once

#include "types.h"

namespace rstl {

// Blocks from one piece of memory with room for N of them. A free one begins with a pointer to the next.
template < int N, int Size >
class fixed_allocator {
public:
  struct block { // names are guesses
    block* mNext;
    alignas(8) uchar mData[Size];
  };
  typedef block memory[N];

  // All blocks start out free.
  inline explicit fixed_allocator(memory& blocks) : mBlocks(blocks), mFree(blocks) {
    for (int i = 0; i < N - 1; ++i) {
      blocks[i].mNext = &blocks[i + 1];
    }
    blocks[N - 1].mNext = nullptr;
  }

  template < typename T >
  inline void allocate(T*& out, ulong) {
    static_assert(sizeof(T) <= Size);
    block* taken = mFree;
    mFree = taken->mNext;
    taken->mNext = nullptr;
    out = reinterpret_cast< T* >(taken->mData);
  }
  // Ignores what isn't its own.
  template < typename T >
  inline void deallocate(T* ptr) {
    if (reinterpret_cast< uchar* >(ptr) >= reinterpret_cast< uchar* >(mBlocks) &&
        reinterpret_cast< uchar* >(ptr) < reinterpret_cast< uchar* >(mBlocks + N)) {
      block* freed = reinterpret_cast< block* >(reinterpret_cast< uchar* >(ptr) - __builtin_offsetof(block, mData));
      freed->mNext = mFree;
      mFree = freed;
    }
  }

private:
  block* mBlocks;
  block* mFree;
};

} // namespace rstl

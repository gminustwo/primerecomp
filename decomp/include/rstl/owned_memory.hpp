#pragma once

#include "rstl/initializer_list.hpp"
#include "rstl/rmemory_allocator.hpp"
#include "types.h"

namespace rstl {

// How much room something needs, and how it must be aligned. Member names are guesses.
struct memory_description {
  ulong mAlignment;
  ulong mSize;

  inline memory_description() : mAlignment(1), mSize(0) {}
  inline memory_description(ulong alignment, ulong size) : mAlignment(alignment), mSize(size) {}

  template < typename T >
  static inline memory_description of(ulong count = 1) {
    return memory_description(alignof(T), count * sizeof(T));
  }

  // Both, one after the other. Something empty doesn't even count for the alignment.
  inline memory_description operator+(const memory_description& other) const {
    if (other.mSize == 0) {
      return *this;
    }
    return memory_description(mAlignment > other.mAlignment ? mAlignment : other.mAlignment,
                              ((mSize + other.mAlignment - 1) & -other.mAlignment) + other.mSize);
  }
  inline memory_description& operator+=(const memory_description& other) {
    return *this = *this + other;
  }
};
CHECK_SIZEOF(memory_description, 0x10);

// What all of them take together.
memory_description calc_memory_size(const std::initializer_list< memory_description >& list);

// Hands out one block of memory from front to back and never takes any of it back.
class owned_memory_arena_allocator {
public:
  inline owned_memory_arena_allocator() : mOwnsMemory(false), mMemory(nullptr), mCapacity(0), mUsed(0) {}
  // A block of its own.
  inline explicit owned_memory_arena_allocator(const memory_description& memory)
  : mMemory(static_cast< uchar* >(CMemory::Alloc(memory.mSize, IAllocator::kHI_Aligned, IAllocator::kSC_Default,
                                                 memory.mAlignment, "NA", "uint8")))
  , mCapacity(memory.mSize)
  , mUsed(0) {
    mOwnsMemory = mMemory != nullptr;
  }
  inline owned_memory_arena_allocator(owned_memory_arena_allocator&& other)
  : mOwnsMemory(other.mOwnsMemory), mMemory(other.mMemory), mCapacity(other.mCapacity), mUsed(other.mUsed) {
    other.mOwnsMemory = false;
  }
  inline owned_memory_arena_allocator& operator=(owned_memory_arena_allocator&& other) {
    if (this != &other) {
      if (mOwnsMemory) {
        delete mMemory;
      }
      mOwnsMemory = other.mOwnsMemory;
      mMemory = other.mMemory;
      other.mOwnsMemory = false;
    }
    mCapacity = other.mCapacity;
    mUsed = other.mUsed;
    return *this;
  }
  inline ~owned_memory_arena_allocator() {
    if (mOwnsMemory) {
      delete mMemory;
    }
  }
  inline ulong available() const { return mCapacity - mUsed; }
  // Doesn't check that there is room: ask available() first when that isn't certain.
  template < typename T >
  inline void allocate(T*& out, ulong count) {
    const ulong start = ulong(mMemory) + mUsed;
    const ulong at = (start + alignof(T) - 1) & -ulong(alignof(T));
    mUsed += at - start + count * sizeof(T);
    out = reinterpret_cast< T* >(at);
  }

private:
  bool mOwnsMemory;
  uchar* mMemory;
  ulong mCapacity;
  ulong mUsed;
};

// Takes a container's first block from an arena when that has room, and any other from Fallback.
template < typename Fallback >
class shared_owned_memory_allocator {
public:
  inline shared_owned_memory_allocator() : mArena(nullptr), mOwned(nullptr) {}
  inline explicit shared_owned_memory_allocator(owned_memory_arena_allocator* arena)
  : mArena(arena), mOwned(nullptr) {}
  inline shared_owned_memory_allocator(const shared_owned_memory_allocator& other) {
    copy_from(other);
  }
  inline shared_owned_memory_allocator(shared_owned_memory_allocator&& other) { move_from(other); }
  inline shared_owned_memory_allocator& operator=(const shared_owned_memory_allocator& other) {
    copy_from(other);
    return *this;
  }
  inline shared_owned_memory_allocator& operator=(shared_owned_memory_allocator&& other) {
    move_from(other);
    return *this;
  }
  inline bool operator!=(const shared_owned_memory_allocator& other) const {
    return mArena != other.mArena;
  }

  template < typename T >
  inline void allocate(T*& out, ulong count) {
    if (mOwned == nullptr && mArena != nullptr && mArena->available() >= count * sizeof(T)) {
      mArena->allocate(out, count);
      mOwned = out;
    } else {
      mFallback.allocate(out, count);
    }
  }
  template < typename T >
  inline void deallocate(T* ptr) {
    if (mOwned == ptr) {
      mOwned = this;
    } else {
      mFallback.deallocate(ptr);
    }
  }

private:
  inline void copy_from(const shared_owned_memory_allocator& other) {
    mArena = other.mArena;
    mOwned = nullptr; // before it looks at the other one, which may be itself
    if (other.mOwned != nullptr) {
      mOwned = this;
    }
  }
  inline void move_from(shared_owned_memory_allocator& other) {
    mArena = other.mArena;
    mOwned = other.mOwned == &other ? this : other.mOwned;
    other.mOwned = &other;
  }

  owned_memory_arena_allocator* mArena;
  Fallback mFallback;
  const void* mOwned; // the block from the arena, or this once that has been given back
};
CHECK_SIZEOF(shared_owned_memory_allocator< rmemory_allocator >, 0x18);

} // namespace rstl

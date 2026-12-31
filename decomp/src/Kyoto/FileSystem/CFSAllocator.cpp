#include "Kyoto/FileSystem/CFSAllocator.hpp"

#include "rstl/algorithm.hpp"

CFSAllocatorFixed::CFSAllocatorFixed(void* memory, ulong size, ulong blockSize) : mFree(nullptr) {
  const ulong step = rstl::max_val(blockSize, ulong(sizeof(SFreeBlock)));
  const ulong begin = reinterpret_cast< ulong >(memory);
  for (ulong block = begin + size - step; block >= begin; block -= step) {
    Free(reinterpret_cast< void* >(block));
  }
}

void CFSAllocatorFixed::Free(void* block) {
  SFreeBlock* freed = static_cast< SFreeBlock* >(block);
  freed->mNext = mFree;
  mFree = freed;
}

CFSAllocatorFixed::~CFSAllocatorFixed() {}

void* CFSAllocatorFixed::Alloc() {
  SFreeBlock* block = mFree;
  if (block != nullptr) {
    mFree = block->mNext;
  }
  return block;
}

ulong CFSAllocatorFixed::CountFreeBlocks() const {
  ulong count = 0;
  for (const SFreeBlock* block = mFree; block != nullptr; block = block->mNext) {
    ++count;
  }
  return count;
}

CFSAllocatorStack::CFSAllocatorStack(void* memory, ulong size)
: mBegin(static_cast< uchar* >(memory)), mEnd(mBegin + size), mLower(mBegin), mUpper(mEnd) {}

CFSAllocatorStack::~CFSAllocatorStack() {}

void* CFSAllocatorStack::AllocLower(ulong size, ulong alignment) {
  uchar* block =
      reinterpret_cast< uchar* >((reinterpret_cast< ulong >(mLower) + alignment - 1) & -alignment);
  if (block + size > mUpper) {
    return nullptr;
  }
  mLower = block + size;
  return block;
}

void CFSAllocatorStack::FreeLower() { mLower = mBegin; }

void* CFSAllocatorStack::AllocUpper(ulong size, ulong alignment) {
  uchar* block = reinterpret_cast< uchar* >(reinterpret_cast< ulong >(mUpper - size) & -alignment);
  if (mLower > block) {
    return nullptr;
  }
  mUpper = block;
  return block;
}

void CFSAllocatorStack::FreeUpper() { mUpper = mEnd; }

ulong CFSAllocatorStack::GetAllocatableSize() const { return mUpper - mLower; }

bool CFSAllocatorStack::Contains(const void* ptr) const { return mBegin <= ptr && ptr < mEnd; }

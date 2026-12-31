#pragma once

#include "types.h"

// Blocks of one size.
class CFSAllocatorFixed {
public:
  CFSAllocatorFixed(void* memory, ulong size, ulong blockSize);
  ~CFSAllocatorFixed();
  void Free(void* block);
  void* Alloc(); // null when there are none left
  ulong CountFreeBlocks() const;

private:
  struct SFreeBlock {
    SFreeBlock* mNext;
  };

  SFreeBlock* mFree;
};

// Takes from both ends; each end is freed at once.
class CFSAllocatorStack {
public:
  CFSAllocatorStack(void* memory, ulong size);
  ~CFSAllocatorStack();
  void* AllocLower(ulong size, ulong alignment); // null when it doesn't fit
  void FreeLower();
  void* AllocUpper(ulong size, ulong alignment); // the same
  void FreeUpper();
  ulong GetAllocatableSize() const;
  bool Contains(const void* ptr) const;

private:
  uchar* mBegin;
  uchar* mEnd;
  uchar* mLower;
  uchar* mUpper;
};
CHECK_SIZEOF(CFSAllocatorStack, 0x20);

#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "types.h"

// Quick allocations of a few fixed sizes, for memory that is only held for a short time.
class CMemoryPooled {
public:
  enum EUsageModel {
    kUM_Game = 0, // guesses: a little more memory than the other one
    kUM_Tools = 1,
  };

  struct CPoolInfo {
    char x0_[0x18]; // not set by anything here
    int mNumPools;
    int mNumNodeBlocks;
    int mSize;
    int mUsedSize;
  };

  static bool PrivateInit(EUsageModel model, bool);
  static bool PrivateShutdown();

  // Gives at least len bytes; outLen gets how many.
  static void* AllocPooled(size_t len, bool zero, IAllocator::ECategory category, int* outLen);
  static void FreePooled(void* ptr);

  static int GetNumPools();
  static bool GetPoolInfo(int pool, CPoolInfo& info);
  static bool GetPoolSizes(int pool, int* sizes, int count);
  static bool GetPoolUsage(int pool, int* used, int* total, int count);
  static int GetPoolSizeOfPtr(const void* ptr);
  static bool CheckPtr(const void* ptr);
  static bool HasDebugMemory();
};

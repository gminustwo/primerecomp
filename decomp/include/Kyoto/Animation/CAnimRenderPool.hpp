#pragma once

#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/Threads/CSpinLock.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Blocks of one size. Every block that is in use counts as a user of the pool. The names of the fields are guesses.
class CAnimRenderBlockPool {
public:
  CAnimRenderBlockPool(size_t blockSize);
  ~CAnimRenderBlockPool();
  static CAnimRenderBlockPool* New(size_t blockSize);
  void Release();
  void Lock();
  void Unlock();
  void Delete();
  void* Alloc();
  void Free(void* block);

  inline size_t GetBlockSize() const { return mBlockSize; }

private:
  rstl::vector< void* > mFree;
  size_t mBlockSize;
  CSpinLock mLock;
  int mRefCount;
};
CHECK_SIZEOF(CAnimRenderBlockPool, 0x28);

// Where the bones that a character is drawn with come from. The names of the fields are guesses.
class CAnimRenderPool {
public:
  CAnimRenderPool();
  ~CAnimRenderPool();
  CAnimRenderMem* AllocMem(size_t size);
  CAnimRenderData* AllocData(CAnimRenderMem* memory, int boneCount, int stateWordCount, int dwordCount);

private:
  rstl::vector< CAnimRenderBlockPool* > mMemory; // one for each size
  CAnimRenderBlockPool* mData;
};
CHECK_SIZEOF(CAnimRenderPool, 0x18);

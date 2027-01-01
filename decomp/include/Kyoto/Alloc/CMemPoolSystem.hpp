#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/Alloc/NPool.hpp"
#include "types.h"

// The pools behind CMemoryPooled. One big block is cut into pieces as they're needed; a freed
// piece goes to the pool of its size and never back to the block.
class CMemPoolSystem {
public:
  struct STuneInfo {
    int mNumNodeBlocks; // made at the start
  };

  // One freed piece of memory.
  struct CMemNode {
    uchar* mData;
    CMemNode* mNext;
  };

  struct CMemNodeBlock {
    enum { kNumNodes = 127 };

    static CMemNodeBlock* New(CMemPoolSystem& system);

    void* x0_;
    CMemNodeBlock* mNext;
    CMemNode mNodes[kNumNodes];
  };

  class CMasterBlock {
  public:
    enum { kUnitShift = 5, kUnit = 1 << kUnitShift };

    inline CMasterBlock()
    : mStart(nullptr), mSize(0), mAdjust(0), mPoolIdx(nullptr), mCategories(nullptr) {}

    void Init(CMemPoolSystem& system, int size);
    void Shutdown();
    void TrackAllocation(const uchar* ptr, IAllocator::ECategory category);
    void TrackFree(const uchar* ptr);

    uchar* mStart;
    int mSize;
    int mAdjust; // from the allocation to the aligned start
    uchar* mPoolIdx;    // which pool each 32 bytes belong to
    uchar* mCategories; // never made in this build
  };

  // The parts of the master block, each handing out memory from its front.
  class CMemBlockSet {
  public:
    enum { kNumBlocks = 6 };

    struct SBlock {
      uchar* mStart;
      int mSize;
      int mUsed;
    };

    inline CMemBlockSet() : mBlocks() {}

    void Init(int idx, uchar* start, int size);
    uchar* Alloc(int idx, int size); // the caller holds the lock

    NPool::SLockSet< kNumBlocks > mLocks; // counts the bytes left
    SBlock mBlocks[kNumBlocks];
  };

  // Nodes that hold nothing.
  class CMemNodeAvailSet {
  public:
    enum { kNumLists = 5 };

    CMemNodeAvailSet() : mNodes() {}

    void ReleaseNode(CMemPoolSystem& system, CMemNode* node);
    void AddNodeBlock(CMemPoolSystem& system, CMemNodeBlock* block);
    CMemNode* AddNodeBlockForNode(CMemPoolSystem& system, CMemNodeBlock* block); // keeps the first

    NPool::SLockSet< kNumLists > mLocks;
    CMemNode* mNodes[kNumLists];
  };

  class CMemNodeBlockSet {
  public:
    enum { kNumLists = 5 };

    CMemNodeBlockSet() : mBlocks() {}

    void PushBlock(CMemPoolSystem& system, CMemNodeBlock* block);

    NPool::SLockSet< kNumLists > mLocks;
    CMemNodeBlock* mBlocks[kNumLists];
  };

  // The freed pieces of one size.
  class CMemPoolSet {
  public:
    enum { kNumLists = 4 };

    CMemPoolSet() : mNodes() {}

    void Init(int blockSize);
    uchar* AllocForSet(CMemPoolSystem& system, int poolIdx, IAllocator::ECategory category);
    bool FreeForPool(CMemPoolSystem& system, uchar* ptr);

    NPool::SLockSet< kNumLists > mLocks;
    int mBlockSize;
    CMemNode* mNodes[kNumLists];
  };

  enum { kNumPools = 26 };

  CMemPoolSystem(const char* name, bool internal);
  ~CMemPoolSystem();

  void Init(int size, const STuneInfo& tune);
  void Shutdown();
  uchar* Alloc(int size, IAllocator::ECategory category, int* outSize);
  bool Free(void* ptr);
  int GetPoolIdxByPtr(const void* ptr);
  void TrackAllocation(const uchar* ptr, IAllocator::ECategory category);

  uchar* AllocMem(int size, int poolIdx, IAllocator::ECategory category);
  CMemNode* AllocAvailNode();
  CMemNode* AllocNodeBlock();
  void ReleaseNode(CMemNode* node);
  void InitNodeBlocks(int count);

  void* Malloc(int size);
  void* AllocFailed(int size, IAllocator::ECategory category);
  bool FreeFailed(void* ptr);
  bool FallbackFree(CMemNode* node);
  bool FallbackReleaseNode(CMemNode* node);
  bool FailedAddNodeBlockToAvail(CMemNodeBlock* block);
  bool FailedAddNodeBlock(CMemNodeBlock* block);

  void StatsGetPoolInfo(CMemoryPooled::CPoolInfo& info);
  void StatsGetPoolSizes(int* sizes, int count);
  void StatsGetPoolUsage(int* used, int* total, int count);

private:
  friend class CMemoryPooled;

  // Rounds a size up to its pool's; the pool may not exist. Sizes go 32, 64, 96, 128, 192, 256...
  static inline int GetPoolIdxBySize(int& size) {
    if (size <= 64) {
      const int idx = size > 32;
      size = size > 32 ? 64 : 32;
      return idx;
    }
    const int zeros = __builtin_clz(static_cast< uint >(size));
    int rounded = static_cast< int >(0x80000000u >> zeros);
    const int step = rounded >> 1;
    int idx = 51 - 2 * zeros;
    while (rounded < size) {
      rounded += step;
      ++idx;
    }
    size = rounded;
    return idx;
  }

  inline IAllocator::EHint GetHint() const {
    return static_cast< IAllocator::EHint >(mInternal << 4);
  }

  CMasterBlock mMasterBlock;
  CMemBlockSet mMemBlocks;
  CMemNodeAvailSet mAvailNodes;
  CMemNodeBlockSet mNodeBlocks;
  CMemPoolSet mPools[kNumPools];
  bool mInternal; // allocates with kHI_Internal
  const char* mName;
};
CHECK_SIZEOF(CMemPoolSystem::CMemNodeBlock, 0x800);
CHECK_SIZEOF(CMemPoolSystem::CMasterBlock, 0x20);
CHECK_SIZEOF(CMemPoolSystem::CMemBlockSet, 0x90);
CHECK_SIZEOF(CMemPoolSystem::CMemNodeAvailSet, 0x50);
CHECK_SIZEOF(CMemPoolSystem::CMemNodeBlockSet, 0x50);
CHECK_SIZEOF(CMemPoolSystem::CMemPoolSet, 0x48);
CHECK_SIZEOF(CMemPoolSystem, 0x8b0);

extern CMemPoolSystem sDefault; // what CMemoryPooled uses

#pragma once

#include "Kyoto/Alloc/CAllocatorList.hpp"
#include "Kyoto/Threads/CReaderWriterLock.hpp"
#include "MetroidPrime/NGameMemoryManager.hpp"
#include "rstl/array.hpp"
#include "types.h"

class CGameAllocatorBucket;

// All the memory for areas, cut into buckets when the game starts.
class CGameBucketManager {
public:
  static const ulong skNoCacheId = ~0ul;

  CGameBucketManager();
  ~CGameBucketManager();

  // One that nobody uses, rather than one that is still cached. Null when there is none.
  CGameAllocatorBucket* AcquireBucket(NGameMemoryManager::EMemoryType type);
  bool ReleaseBucket(CGameAllocatorBucket* bucket);
  // Its contents stay for ReacquireBucket until someone else needs it.
  ulong ReleaseAndCacheBucket(CGameAllocatorBucket* bucket);
  CGameAllocatorBucket* ReacquireBucket(ulong cacheId);
  bool ContainsBucket(const CGameAllocatorBucket* bucket) const;
  size_t GetBucketSize(NGameMemoryManager::EMemoryType type) const;
  uint GetTotalBucketCount(NGameMemoryManager::EMemoryType type) const;
  uint GetAvailableBucketCount(NGameMemoryManager::EMemoryType type) const;

  static const char* GetMemoryTypeString(NGameMemoryManager::EMemoryType type);

private:
  bool ContainsInternal(const CGameAllocatorBucket* bucket) const;

  rstl::array< uint, NGameMemoryManager::kMT_Max > mCounts;
  rstl::array< size_t, NGameMemoryManager::kMT_Max > mSizes;
  rstl::array< CAllocatorList, NGameMemoryManager::kMT_Max > mAvailable;
  rstl::array< CAllocatorList, NGameMemoryManager::kMT_Max > mCached;
  void* mMemory;
  void* mBuckets;
  mutable CReaderWriterLock mLock;
};

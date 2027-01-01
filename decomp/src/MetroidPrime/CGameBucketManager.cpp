#include "MetroidPrime/CGameBucketManager.hpp"

#include "Kyoto/Alloc/CAllocatorLayerMappedGraphics.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAllocatorLayerMappedAudioStacks.hpp"
#include "Kyoto/CLooseDataObject.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CGameAllocatorBucket.hpp"
#include "MetroidPrime/ScriptLoader/CScriptLoadContext.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameAreaMemorySetup.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"
#include "rstl/optional_object.hpp"

using NGameMemoryManager::EMemoryType;
using NGameMemoryManager::kMT_Max;

namespace {

const size_t skMegabyte = 1024 * 1024;

// A bucket of the manager's own.
class CManagedBucket : public CGameAllocatorBucket {
public:
  inline CManagedBucket(void* memory, size_t len, size_t extra, EMemoryType type, uint index, CDebugFlags flags)
  : CGameAllocatorBucket(memory, len, extra, type, index, flags), mCacheId(CGameBucketManager::skNoCacheId) {}

  ulong mCacheId; // while it is cached: a running number, with the type in the lowest byte
};
CHECK_SIZEOF(CManagedBucket, 0x2d0);

struct SBucketSetup {
  inline SBucketSetup() : mCount(0), mMegabytes(0) {}
  inline SBucketSetup(uint count, uint megabytes) : mCount(count), mMegabytes(megabytes) {}

  uint mCount;
  uint mMegabytes;
};

typedef rstl::array< SBucketSetup, kMT_Max > CBucketSetups;

ulong sNextCacheId = 1;

inline rstl::optional_object< TToken< CLooseDataObject > > GetFile(const char* name) {
  if (gpResourceFactoryImpl == nullptr) {
    return rstl::optional_object< TToken< CLooseDataObject > >();
  }
  const CObjectTag* tag = gpResourceFactoryImpl->GetResourceIdByName(name);
  if (tag == nullptr || tag->GetId() == gkInvalidAssetId) {
    return rstl::optional_object< TToken< CLooseDataObject > >();
  }
  return TToken< CLooseDataObject >(gpResourceStore->GetObj(*tag));
}

inline void LoadSetups(CBucketSetups& setups) {
  rstl::optional_object< TToken< CLooseDataObject > > file = GetFile("GameAreaMemorySetupPromoted");
  if (file.valid()) {
    file->Lock();
    const rstl::auto_ptr< CInputStream > in = file->GetT()->GetInputStream();
    SLdrGameAreaMemorySetup setup;
    CScriptLoadContext context(nullptr, nullptr);
    SLdrGameAreaMemorySetup::Load(setup, *in, context);
    setups[NGameMemoryManager::kMT_Area] = SBucketSetup(setup.x10_, setup.x14_);
    setups[NGameMemoryManager::kMT_ZoneOrFrontEnd] = SBucketSetup(setup.x8_, setup.xc_);
    setups[NGameMemoryManager::kMT_Universe] = SBucketSetup(1, setup.x4_);
    setups[NGameMemoryManager::kMT_HUD] = SBucketSetup(setup.x18_, setup.x1c_);
    setups[NGameMemoryManager::kMT_PauseMenu] = SBucketSetup(setup.x20_, setup.x24_);
    setups[NGameMemoryManager::kMT_Kernel] = SBucketSetup(1, setup.x28_);
    setups[NGameMemoryManager::kMT_Hallway] = SBucketSetup(setup.x2c_, setup.x30_);
    setups[NGameMemoryManager::kMT_Hub] = SBucketSetup(setup.x34_, setup.x38_);
    setups[NGameMemoryManager::kMT_Level] = SBucketSetup(setup.x3c_, setup.x40_);
    setups[NGameMemoryManager::kMT_Preload] = SBucketSetup(1, setup.x0_);
  } else {
    setups[NGameMemoryManager::kMT_Area] = SBucketSetup(7, 200);
    setups[NGameMemoryManager::kMT_ZoneOrFrontEnd] = SBucketSetup(1, 1);
    setups[NGameMemoryManager::kMT_Universe] = SBucketSetup(1, 1);
    setups[NGameMemoryManager::kMT_HUD] = SBucketSetup(1, 10);
    setups[NGameMemoryManager::kMT_PauseMenu] = SBucketSetup(1, 10);
    setups[NGameMemoryManager::kMT_Kernel] = SBucketSetup(1, 1);
    setups[NGameMemoryManager::kMT_Hallway] = SBucketSetup(1, 0);
    setups[NGameMemoryManager::kMT_Hub] = SBucketSetup(1, 5);
    setups[NGameMemoryManager::kMT_Level] = SBucketSetup(1, 0);
    setups[NGameMemoryManager::kMT_Preload] = SBucketSetup(1, 0);
  }
}

inline size_t RoundUp(size_t len, size_t unit) { return (len + (unit - 1)) & ~(unit - 1); }

inline void DestroyAll(CAllocatorList& list) {
  while (SAllocatorNode* node = list.PopFront()) {
    static_cast< CGameAllocatorBucket* >(node)->~CGameAllocatorBucket();
  }
}

} // namespace

CGameAllocatorBucket::CGameAllocatorBucket(void* memory, size_t len, size_t extra, EMemoryType type, uint index,
                                           CDebugFlags flags)
: CGameAllocatorStack(memory, len, flags)
, SAllocatorNode(this)
, mExtraSize(extra)
, mType(type)
, mIndex(index) {}

CGameBucketManager::CGameBucketManager()
: mCounts(), mSizes(), mAvailable(), mCached(), mMemory(nullptr), mBuckets(nullptr) {
  CBucketSetups setups;
  LoadSetups(setups);

  const size_t alignment = rstl::max_val(rstl::max_val(CAllocatorLayerMappedAudioStacks::GetAlignment(),
                                                       CAllocatorLayerMappedGraphics::GetAlignment()),
                                         skMegabyte);
  const size_t unit = rstl::max_val(rstl::max_val(CAllocatorLayerMappedAudioStacks::GetGranularity(),
                                                  CAllocatorLayerMappedGraphics::GetGranularity()),
                                    skMegabyte);
  size_t total = 0;
  uint count = 0;
  for (int i = 0; i < kMT_Max; ++i) {
    const size_t size = RoundUp(setups[i].mMegabytes * skMegabyte, unit);
    const uint buckets = size == 0 ? 0 : setups[i].mCount;
    mSizes[i] = size;
    mCounts[i] = buckets;
    total += size * buckets;
    count += buckets;
  }
  mMemory = CMemory::Alloc(total, IAllocator::EHint(3), IAllocator::EScope(1), alignment, "NA", "uint8");
  mBuckets = CMemory::Alloc(count * sizeof(CManagedBucket), IAllocator::EHint(2), IAllocator::EScope(1), 8, "NA",
                            "uint8");

  uchar* memory = static_cast< uchar* >(mMemory);
  CManagedBucket* bucket = static_cast< CManagedBucket* >(mBuckets);
  for (int i = 0; i < kMT_Max; ++i) {
    const uint buckets = mCounts[i];
    if (buckets == 0) {
      continue;
    }
    const size_t size = mSizes[i];
    const size_t extra = size - RoundUp(setups[i].mMegabytes * skMegabyte, unit);
    for (uint j = 0; j < buckets; ++j) {
      new (bucket) CManagedBucket(memory, size, extra, EMemoryType(i), j, CGameAllocatorStack::skDefaultDebugFlags);
      mAvailable[i].PushBack(*bucket);
      memory += size;
      ++bucket;
    }
  }
}

CGameBucketManager::~CGameBucketManager() {
  for (int i = 0; i < kMT_Max; ++i) {
    DestroyAll(mAvailable[i]);
  }
  for (int i = 0; i < kMT_Max; ++i) {
    DestroyAll(mCached[i]);
  }
  CMemory::Free(mBuckets);
  CMemory::Free(mMemory);
}

CGameAllocatorBucket* CGameBucketManager::AcquireBucket(EMemoryType type) {
  CGameAllocatorBucket* result = nullptr;
  mLock.AcquireWriterLock();
  if (type < kMT_Max) {
    if (SAllocatorNode* available = mAvailable[type].PopFront()) {
      result = static_cast< CManagedBucket* >(available);
    } else {
      CManagedBucket* cached = static_cast< CManagedBucket* >(mCached[type].PopFront());
      if (cached != nullptr) {
        cached->mCacheId = skNoCacheId;
      }
      result = cached;
    }
  }
  mLock.ReleaseWriterLock();
  return result;
}

bool CGameBucketManager::ReleaseBucket(CGameAllocatorBucket* bucket) {
  mLock.AcquireWriterLock();
  const EMemoryType type = bucket->GetMemoryType();
  const bool ours = type < kMT_Max;
  if (ours) {
    mAvailable[type].PushBack(*bucket);
  }
  mLock.ReleaseWriterLock();
  return ours;
}

ulong CGameBucketManager::ReleaseAndCacheBucket(CGameAllocatorBucket* bucket) {
  ulong result = skNoCacheId;
  mLock.AcquireWriterLock();
  const EMemoryType type = bucket->GetMemoryType();
  if (type < kMT_Max) {
    CManagedBucket* managed = static_cast< CManagedBucket* >(bucket);
    if (sNextCacheId < skNoCacheId >> 8) {
      managed->mCacheId = type | sNextCacheId << 8;
      ++sNextCacheId;
      mCached[type].PushBack(*bucket);
      result = managed->mCacheId;
    } else {
      // no numbers left
      managed->mCacheId = skNoCacheId;
      mAvailable[type].PushBack(*bucket);
      result = 0;
    }
  }
  mLock.ReleaseWriterLock();
  return result;
}

static bool HasCacheId(const IAllocator* allocator, void* cacheId) {
  return *static_cast< const ulong* >(cacheId) == static_cast< const CManagedBucket* >(allocator)->mCacheId;
}

CGameAllocatorBucket* CGameBucketManager::ReacquireBucket(ulong cacheId) {
  CManagedBucket* result = nullptr;
  mLock.AcquireWriterLock();
  if (cacheId != skNoCacheId) {
    const uchar type = uchar(cacheId);
    if (type < kMT_Max) {
      result = static_cast< CManagedBucket* >(mCached[type].RemoveIf(HasCacheId, &cacheId));
      if (result != nullptr) {
        result->mCacheId = skNoCacheId;
      }
    }
  }
  mLock.ReleaseWriterLock();
  return result;
}

bool CGameBucketManager::ContainsBucket(const CGameAllocatorBucket* bucket) const {
  mLock.AcquireReaderLock();
  const bool result = ContainsInternal(bucket);
  mLock.ReleaseReaderLock();
  return result;
}

bool CGameBucketManager::ContainsInternal(const CGameAllocatorBucket* bucket) const {
  uint count = 0;
  for (uint buckets : mCounts) {
    count += buckets;
  }
  const CManagedBucket* first = static_cast< const CManagedBucket* >(mBuckets);
  return bucket >= first && bucket < first + count;
}

size_t CGameBucketManager::GetBucketSize(EMemoryType type) const {
  mLock.AcquireReaderLock();
  const size_t result = type < kMT_Max ? mSizes[type] : 0;
  mLock.ReleaseReaderLock();
  return result;
}

uint CGameBucketManager::GetTotalBucketCount(EMemoryType type) const {
  mLock.AcquireReaderLock();
  const uint result = type < kMT_Max ? mCounts[type] : 0;
  mLock.ReleaseReaderLock();
  return result;
}

uint CGameBucketManager::GetAvailableBucketCount(EMemoryType type) const {
  uint result = 0;
  mLock.AcquireReaderLock();
  if (type < kMT_Max) {
    const uint available = mAvailable[type].GetCount();
    result = mCached[type].GetCount() + available;
  }
  mLock.ReleaseReaderLock();
  return result;
}

const char* CGameBucketManager::GetMemoryTypeString(EMemoryType type) {
  static const char* const skNames[kMT_Max] = {
      "Area", "ZoneOrFrontEnd", "Universe", "HUD", "PauseMenu", "Kernel", "Hallway", "Hub", "Level", "Preload",
  };
  return type < kMT_Max ? skNames[type] : "Invalid";
}

CGameAllocatorBucket::~CGameAllocatorBucket() {}

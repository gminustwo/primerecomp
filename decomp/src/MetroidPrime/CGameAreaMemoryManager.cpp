#include "MetroidPrime/CGameAreaMemoryManager.hpp"

#include "Kyoto/Alloc/TAllocatorLock.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Basics/CSystemTime.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "Kyoto/Threads/CSpinLock.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "MetroidPrime/CGameAssetAllocator.hpp"
#include "MetroidPrime/CGameBucketManager.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/reserve_more.hpp"

// By the room's type. The name is a guess.
static const NGameMemoryManager::EMemoryType skMemoryTypes[NGameArea::kRT_Max] = {
    NGameMemoryManager::kMT_Area,      NGameMemoryManager::kMT_ZoneOrFrontEnd, NGameMemoryManager::kMT_Universe,
    NGameMemoryManager::kMT_HUD,       NGameMemoryManager::kMT_PauseMenu,      NGameMemoryManager::kMT_ZoneOrFrontEnd,
    NGameMemoryManager::kMT_Kernel,    NGameMemoryManager::kMT_Hallway,        NGameMemoryManager::kMT_Hub,
    NGameMemoryManager::kMT_Level};

// Deletes the allocators of areas that are gone, for a millisecond at a time. The names are guesses.
class CGameAreaMemoryManager::CDeleteAllocatorsJob final : public NJobSystem::CJob {
public:
  inline CDeleteAllocatorsJob() : CJob(NJobSystem::EJobClass(2), 0, 0), mQueued(false), mLock(32) {}
  ~CDeleteAllocatorsJob() override {}
  NJobSystem::EJobResult PerformJob() override;
  void PostPerformJob(NJobSystem::CJobManager& manager) override;

  inline bool IsQueued() const { return __atomic_load_n(&mQueued, __ATOMIC_ACQUIRE); }
  inline void Add(CGameAssetAllocator* allocator) {
    if (allocator != nullptr) {
      mLock.Lock();
      rstl::reserve_more(mAllocators, 1);
      mAllocators.push_back(allocator);
      mLock.Unlock();
    }
    if (!IsQueued()) {
      __atomic_store_n(&mQueued, true, __ATOMIC_RELEASE);
      NJobSystem::default_priority_manager().ResetAndEnqueue(*this);
    }
  }

private:
  bool mQueued;
  CSpinLock mLock;
  rstl::growable_reserved_vector< CGameAssetAllocator*, 4 > mAllocators;
};

NJobSystem::EJobResult CGameAreaMemoryManager::CDeleteAllocatorsJob::PerformJob() {
  const long start = CStopwatch::Now();
  mLock.Lock();
  while (CStopwatch::ToSeconds(CStopwatch::Now() - start) < 0.001f && !mAllocators.empty()) {
    CGameAssetAllocator* const allocator = mAllocators.back();
    mAllocators.pop_back();
    mLock.Unlock();
    delete allocator;
    mLock.Lock();
  }
  const bool done = mAllocators.empty();
  mLock.Unlock();
  return done ? NJobSystem::kJR_Done : NJobSystem::kJR_Again;
}

void CGameAreaMemoryManager::CDeleteAllocatorsJob::PostPerformJob(NJobSystem::CJobManager& manager) {
  CJob::PostPerformJob(manager);
  __atomic_store_n(&mQueued, false, __ATOMIC_RELEASE);
}

CGameAreaMemoryManager::SRoomAllocatorData::SRoomAllocatorData(CGameAssetAllocator* allocator,
                                                               NGameArea::ERoomType type, const CObjectId& area,
                                                               const CObjectId& parent)
: mAllocator(allocator), mType(type), mArea(area), mParent(parent), mUnloading(false), mReferenceCount(1) {}

CGameAreaMemoryManager::SRoomAllocatorData::~SRoomAllocatorData() {}

CGameAreaMemoryManager::SRoomAllocatorData::SRoomAllocatorData(SRoomAllocatorData&& other)
: mAllocator(other.mAllocator)
, mType(other.mType)
, mArea(other.mArea)
, mParent(other.mParent)
, mCache(rstl::move(other.mCache))
, mUnloading(other.mUnloading)
, mReferenceCount(other.mReferenceCount) {}

CGameAreaMemoryManager::SRoomAllocatorData&
CGameAreaMemoryManager::SRoomAllocatorData::operator=(SRoomAllocatorData&& other) {
  mAllocator = other.mAllocator;
  mType = other.mType;
  mArea = other.mArea;
  mParent = other.mParent;
  if (this != &other) {
    if (other.mCache.valid()) {
      mCache.assign(rstl::move(*other.mCache));
    } else {
      mCache.clear();
    }
  }
  mUnloading = other.mUnloading;
  mReferenceCount = other.mReferenceCount;
  return *this;
}

CGameAreaMemoryManager::CGameAreaMemoryManager()
: mLock(CLightMutex::kR_No)
, mDeleteJob(static_cast< rstl::strong_ptr< CDeleteAllocatorsJob >&& >(
      rstl::make_strong< CDeleteAllocatorsJob, CDeleteAllocatorsJob >())) {}

CGameAreaMemoryManager::~CGameAreaMemoryManager() {
  while (mDeleteJob->IsQueued()) {
    CThread::YieldCurrentThread();
  }
}

uint CGameAreaMemoryManager::GetTotalBucketCountForRoomType(NGameArea::ERoomType type) const {
  return CGameGlobalObjects::GetGameBucketManager().GetTotalBucketCount(skMemoryTypes[type]);
}

// The last one takes its place.
inline CGameAreaMemoryManager::TRooms::iterator CGameAreaMemoryManager::EraseRoom(TRooms::iterator at) {
  if (at != mRooms.end()) {
    *at = rstl::move(mRooms.back());
    mRooms.pop_back();
  }
  return at;
}

IAllocator* CGameAreaMemoryManager::RequestAllocator(NGameArea::ERoomType type, uint buckets, const CObjectId& area,
                                                     const CObjectId& parent, NGameArea::SGameAreaCacheData& data,
                                                     ulong& size) {
  CScopedLightMutexLock lock(mLock);
  for (TRooms::iterator it = mRooms.begin(); it != mRooms.end();) {
    if (it->mUnloading && !HasAllocations(*it, kTT_No)) {
      ShutdownAllocatorDataForRoom(*it);
      it = EraseRoom(it);
    } else {
      ++it;
    }
  }
  for (SRoomAllocatorData& room : mRooms) {
    if (room.mArea == area) {
      if (room.mUnloading) {
        return nullptr;
      }
      if (room.mCache.valid()) {
        data = rstl::move(*room.mCache);
        room.mCache.clear();
      }
      size = room.mAllocator->GetBuckets().GetMemorySize();
      ++room.mReferenceCount;
      return room.mAllocator;
    }
  }
  const NGameMemoryManager::EMemoryType memory = skMemoryTypes[type];
  const uint available = CGameGlobalObjects::GetGameBucketManager().GetAvailableBucketCount(memory);
  if (available < buckets) {
    // There will be enough when some have been unloaded.
    int missing = int(buckets - available);
    for (const SRoomAllocatorData& room : mRooms) {
      if (skMemoryTypes[room.mType] == memory && room.mUnloading) {
        missing -= room.mAllocator->GetBuckets().GetNumBucketsStandard();
      }
    }
    if (missing > 0) {
      for (SRoomAllocatorData& room : mRooms) {
        if (skMemoryTypes[room.mType] == memory && !room.mUnloading && room.mCache.valid() &&
            room.mReferenceCount == 0) {
          UnloadCache(room);
          missing -= room.mAllocator->GetBuckets().GetNumBucketsStandard();
          if (missing <= 0) {
            break;
          }
        }
      }
    }
    return nullptr;
  }
  CGameAssetAllocator* const allocator =
      NEW CGameAssetAllocator(memory, buckets, CGameAssetAllocator::skDefaultDebugFlags, nullptr);
  allocator->Initialize();
  allocator->Startup();
  mRooms.emplace_back(allocator, type, area, parent);
  size = allocator->GetBuckets().GetMemorySize();
  return allocator;
}

bool CGameAreaMemoryManager::HasAllocations(const SRoomAllocatorData& room, ETickTimeout) const {
  room.mAllocator->Think(0.f);
  return room.mAllocator->HasAllocations();
}

void CGameAreaMemoryManager::ShutdownAllocatorDataForRoom(SRoomAllocatorData& room) {
  room.mAllocator->ReleaseAll();
  room.mAllocator->Shutdown();
  mDeleteJob->Add(room.mAllocator);
  room.mAllocator = nullptr;
  room.mReferenceCount = 0;
}

void CGameAreaMemoryManager::UnloadCache(SRoomAllocatorData& room) {
  for (SRoomAllocatorData& child : mRooms) {
    if (child.mParent == room.mArea) {
      UnloadCache(child);
    }
  }
  if (room.mCache.valid()) {
    room.mCache.assign(NGameArea::SGameAreaCacheData());
    room.mUnloading = true;
  }
}

bool CGameAreaMemoryManager::AllocatorIsEmpty(const CObjectId& area) const {
  CScopedLightMutexLock lock(mLock);
  return AllocatorIsEmptyRecursive(area, kTT_No);
}

bool CGameAreaMemoryManager::AllocatorIsEmptyRecursive(const CObjectId& area, ETickTimeout timeout) const {
  for (const SRoomAllocatorData& room : mRooms) {
    if (room.mParent == area && !AllocatorIsEmptyRecursive(room.mArea, timeout)) {
      return false;
    }
  }
  for (const SRoomAllocatorData& room : mRooms) {
    if (room.mArea == area && HasAllocations(room, timeout)) {
      return false;
    }
  }
  return true;
}

bool CGameAreaMemoryManager::ReleaseAllocatorIfEmpty(const CObjectId& area) {
  CScopedLightMutexLock lock(mLock);
  return ReleaseAllocatorIfEmptyRecursive(area, kTT_No);
}

bool CGameAreaMemoryManager::ReleaseAllocatorIfEmptyRecursive(const CObjectId& area, ETickTimeout timeout) {
  for (const SRoomAllocatorData& room : mRooms) {
    if (room.mParent == area) {
      // One at a time, from the innermost.
      ReleaseAllocatorIfEmptyRecursive(room.mArea, timeout);
      return false;
    }
  }
  for (TRooms::iterator it = mRooms.begin(); it != mRooms.end(); ++it) {
    if (it->mArea == area) {
      if (HasAllocations(*it, timeout)) {
        return false;
      }
      ShutdownAllocatorDataForRoom(*it);
      EraseRoom(it);
      return true;
    }
  }
  return true;
}

uchar CGameAreaMemoryManager::GetAllocatorReferenceCount(const CObjectId& area) const {
  for (const SRoomAllocatorData& room : mRooms) {
    if (room.mArea == area) {
      return room.mReferenceCount;
    }
  }
  return 0;
}

void CGameAreaMemoryManager::DereferenceAllocator(const CObjectId& area) {
  for (SRoomAllocatorData& room : mRooms) {
    if (room.mArea == area) {
      --room.mReferenceCount;
      break;
    }
  }
}

void CGameAreaMemoryManager::ReleaseAllocatorAndCacheAreaData(const CObjectId& area,
                                                              NGameArea::SGameAreaCacheData&& data) {
  CScopedLightMutexLock lock(mLock);
  for (SRoomAllocatorData& room : mRooms) {
    if (room.mArea != area) {
      continue;
    }
    room.mCache.assign(rstl::move(data));
    // Only what is in the area's own memory.
    rstl::vector< CToken >& tokens = room.mCache->mTokens;
    for (rstl::vector< CToken >::iterator it = tokens.begin(); it != tokens.end();) {
      if (it->HasReference() && it->GetObjectTag().GetRequester() != area) {
        *it = rstl::move(tokens.back());
        tokens.pop_back();
      } else {
        ++it;
      }
    }
    --room.mReferenceCount;
    break;
  }
}

IAllocator* CGameAreaMemoryManager::GetAllocatorForArea(const CObjectId& area) const {
  CScopedLightMutexLock lock(mLock);
  for (const SRoomAllocatorData& room : mRooms) {
    if (room.mArea == area && !room.mCache.valid()) {
      return room.mAllocator;
    }
  }
  return nullptr;
}

void CGameAreaMemoryManager::ReleaseCachedGameAreaResourceToken(const CObjectId& area) {
  for (SRoomAllocatorData& room : mRooms) {
    if (room.mArea != area || !room.mCache.valid()) {
      continue;
    }
    rstl::vector< CToken >& tokens = room.mCache->mTokens;
    rstl::vector< CToken >::iterator it = tokens.begin();
    for (; it != tokens.end(); ++it) {
      if (it->GetObjectTag().GetId() == room.mArea) {
        break;
      }
    }
    if (it != tokens.end()) {
      *it = rstl::move(tokens.back());
      tokens.pop_back();
    }
  }
}

bool CGameAreaMemoryManager::GetAllocatorQueryDataByIndex(uint index, SAllocatorQueryData& data) const {
  CScopedLightMutexLock lock(mLock);
  if (index >= uint(mRooms.size()) || mRooms[index].mCache.valid()) {
    return false;
  }
  data.mAllocator = mRooms[index].mAllocator;
  data.mArea = mRooms[index].mArea;
  return true;
}

void CGameAreaMemoryManager::Debug_DumpResourcesForArea(const CObjectId& area) const {
  CScopedLightMutexLock lock(mLock);
  Debug_DumpResourcesForAreaRecursive(area, CSystemTime::GetCurrentTime());
}

// This build only makes the names.
void CGameAreaMemoryManager::Debug_DumpResourcesForAreaRecursive(const CObjectId& area, const CSystemTime& time) const {
  for (const SRoomAllocatorData& room : mRooms) {
    if (room.mArea == area) {
      char text[37];
      CObjectTag::Id2Text(text, sizeof(text), room.mArea);
    } else if (room.mParent == area) {
      Debug_DumpResourcesForAreaRecursive(room.mArea, time);
    }
  }
}

// The name is a guess.
static inline bool AreSame(const rstl::vector< CGuid >& a, const rstl::vector< CGuid >& b) {
  if (a.size() != b.size()) {
    return false;
  }
  for (int i = 0; i < a.size(); ++i) {
    if (a[i] != b[i]) {
      return false;
    }
  }
  return true;
}

bool CGameAreaMemoryManager::TryGetIsCachedDataValidForRoom(const CObjectId& area,
                                                            const rstl::vector< CGuid >& loadUnits,
                                                            bool& valid) const {
  CScopedLightMutexLock lock(mLock);
  for (const SRoomAllocatorData& room : mRooms) {
    if (room.mArea != area) {
      continue;
    }
    if (!room.mCache.valid()) {
      break;
    }
    valid = AreSame(room.mCache->mLoadUnits, loadUnits);
    return true;
  }
  return false;
}

void CGameAreaMemoryManager::ClearCachedDataForRoom(const CObjectId& area) {
  CScopedLightMutexLock lock(mLock);
  for (SRoomAllocatorData& room : mRooms) {
    if (area == CObjectId::Invalid() || room.mArea == area || room.mParent == area) {
      UnloadCache(room);
    }
  }
}

bool CGameAreaMemoryManager::ClearCachedDataAndReleaseAllocators() {
  CScopedLightMutexLock lock(mLock);
  bool done = true;
  for (TRooms::iterator it = mRooms.begin(); it != mRooms.end();) {
    if (it->mUnloading) {
      if (!HasAllocations(*it, kTT_No)) {
        ShutdownAllocatorDataForRoom(*it);
        it = EraseRoom(it);
        continue;
      }
      done = false;
    } else if (it->mCache.valid()) {
      UnloadCache(*it);
      done = false;
    }
    ++it;
  }
  return done;
}

#pragma once

#include "types.h"

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "MetroidPrime/SGameAreaCacheData.hpp"
#include "MetroidPrime/SGameAreaHeader.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/vector.hpp"

class CGameAssetAllocator;
class CSystemTime;
class IAllocator;

// The memory of each area that is loaded, and what is kept of areas that aren't until somebody needs the memory.
// The names of the fields are guesses.
class CGameAreaMemoryManager {
public:
  struct SAllocatorQueryData {
    IAllocator* mAllocator;
    CObjectId mArea;
  };

  CGameAreaMemoryManager();
  ~CGameAreaMemoryManager();

  IAllocator* GetAllocatorForArea(const CObjectId& area) const;
  uchar GetAllocatorReferenceCount(const CObjectId& area) const;
  void DereferenceAllocator(const CObjectId& area);
  uint GetTotalBucketCountForRoomType(NGameArea::ERoomType type) const;
  // Null when there is no room now.
  IAllocator* RequestAllocator(NGameArea::ERoomType type, uint buckets, const CObjectId& area, const CObjectId& parent,
                               NGameArea::SGameAreaCacheData& data, ulong& size);
  bool AllocatorIsEmpty(const CObjectId& area) const;
  // False when nothing is kept of the area.
  bool TryGetIsCachedDataValidForRoom(const CObjectId& area, const rstl::vector< CGuid >& loadUnits, bool& valid) const;
  bool ReleaseAllocatorIfEmpty(const CObjectId& area);
  void ReleaseAllocatorAndCacheAreaData(const CObjectId& area, NGameArea::SGameAreaCacheData&& data);
  void ReleaseCachedGameAreaResourceToken(const CObjectId& area);
  void ClearCachedDataForRoom(const CObjectId& area); // every room's when it is the invalid one
  bool ClearCachedDataAndReleaseAllocators();         // whether none is left
  bool GetAllocatorQueryDataByIndex(uint index, SAllocatorQueryData& data) const;
  void Debug_DumpResourcesForArea(const CObjectId& area) const;

private:
  enum ETickTimeout { kTT_No }; // nothing asks for it

  struct SRoomAllocatorData {
    SRoomAllocatorData(CGameAssetAllocator* allocator, NGameArea::ERoomType type, const CObjectId& area,
                       const CObjectId& parent);
    SRoomAllocatorData(SRoomAllocatorData&& other);
    ~SRoomAllocatorData();
    SRoomAllocatorData& operator=(SRoomAllocatorData&& other);

    CGameAssetAllocator* mAllocator;
    NGameArea::ERoomType mType;
    CObjectId mArea;
    CObjectId mParent;
    rstl::optional_object< NGameArea::SGameAreaCacheData > mCache; // when the area itself is gone
    bool mUnloading;                                               // goes as soon as it is empty
    uchar mReferenceCount;
  };
  CHECK_SIZEOF(SRoomAllocatorData, 0x60);

  typedef rstl::reserved_vector< SRoomAllocatorData, 32 > TRooms;

  class CDeleteAllocatorsJob;

  bool HasAllocations(const SRoomAllocatorData& room, ETickTimeout timeout) const;
  bool AllocatorIsEmptyRecursive(const CObjectId& area, ETickTimeout timeout) const;
  bool ReleaseAllocatorIfEmptyRecursive(const CObjectId& area, ETickTimeout timeout);
  void ShutdownAllocatorDataForRoom(SRoomAllocatorData& room);
  void UnloadCache(SRoomAllocatorData& room);
  void Debug_DumpResourcesForAreaRecursive(const CObjectId& area, const CSystemTime& time) const;
  // The name is a guess: the game inlines it.
  inline TRooms::iterator EraseRoom(TRooms::iterator at);

  TRooms mRooms;
  mutable CLightMutex mLock;
  rstl::strong_ptr< CDeleteAllocatorsJob > mDeleteJob;
};
CHECK_SIZEOF(CGameAreaMemoryManager, 0xc38);

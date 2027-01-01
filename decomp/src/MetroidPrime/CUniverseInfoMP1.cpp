#include "MetroidPrime/CUniverseInfoMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/Player/CRedundantHintManagerMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/functional.hpp"

struct SUniverseInfoMP1Check {
  CHECK_OFFSETOF(CUniverseInfoMP1, mWorldInfos, 0x8);
  CHECK_OFFSETOF(CUniverseInfoMP1, mScanInfos, 0x490);
  CHECK_OFFSETOF(CUniverseInfoMP1, mScanCounts, 0x4a0);
  CHECK_OFFSETOF(CUniverseInfoMP1, mMappableObjects, 0x4c0);
};
CHECK_SIZEOF(CUniverseInfoMP1::SWorldInfoMP1, 0x38);
CHECK_SIZEOF(CUniverseInfoMP1::SMappableObjectInfoMP1, 0x48);

typedef rstl::pair_sorter_finder< CUniverseInfoMP1::TWorldInfo, rstl::less< CObjectId > >
    TWorldInfoFinder;
typedef rstl::pair_sorter_finder< CUniverseInfoMP1::TScanInfo, rstl::less< CObjectId > >
    TScanInfoFinder;

static const CObjectTag skRedundantHintSet(
    'LUHR', CObjectId(CGuid("52b2711b-7d11-4ebc-9d68-ff0ddf63b49a")), CObjectId::Invalid(),
    nullptr);

// Doubles what there is room for when it is full.
template < typename T, typename Alloc >
static inline void make_room_for_one(rstl::vector< T, Alloc >& items) {
  const ulong needed = ulong(long(items.size()) + 1);
  if (needed > ulong(long(items.capacity()))) {
    ulong capacity = ulong(long(items.capacity() == 0 ? 1 : items.capacity() * 2));
    while (capacity < needed) {
      capacity *= 2;
    }
    items.reserve(capacity);
  }
}

// Spelled out so that the checker knows their parameters.
typedef rstl::vector< CUniverseInfoMP1::TMappableObjects > TMappableObjectLists;
template void
TMappableObjectLists::insert_into(TMappableObjectLists::iterator, ulong,
                                  rstl::const_counting_iterator< CUniverseInfoMP1::TMappableObjects >);
template void rstl::sort(CUniverseInfoMP1::TScanInfos::iterator,
                         CUniverseInfoMP1::TScanInfos::iterator, const TScanInfoFinder&);
template void rstl::__insertion_sort(CUniverseInfoMP1::TScanInfos::iterator,
                                     CUniverseInfoMP1::TScanInfos::iterator,
                                     const TScanInfoFinder&);
template void rstl::__sort3(CUniverseInfoMP1::TScanInfo&, CUniverseInfoMP1::TScanInfo&,
                            CUniverseInfoMP1::TScanInfo&, const TScanInfoFinder&);

// The abbreviated name is the last text of three.
static inline CUniverseInfoMP1::SWorldInfoMP1 make_world_info(const CAreaInfo& world) {
  const int areaCount = world.GetChildren().size();
  CUniverseInfoMP1::SWorldInfoMP1 info = {world.GetName(), world.GetName(), areaCount};
  info.mAbbreviatedName.replace(info.mAbbreviatedName.size() - 1, 1, 1, '3');
  return info;
}

CUniverseInfoMP1::CUniverseInfoMP1() : mScanCounts(6, 0) {}

CUniverseInfoMP1::~CUniverseInfoMP1() {}

bool CUniverseInfoMP1::CheckLoadComplete() {
  if (mRedundantHintSet.get() == nullptr) {
    mRedundantHintSet.reset(
        NEW TCachedToken< CRedundantHintSetMP1 >(gpResourceStore->GetObj(skRedundantHintSet)));
    mRedundantHintSet->Lock();
  }
  return mRedundantHintSet->GetLast() != nullptr || mRedundantHintSet->HasLoaded();
}

bool CUniverseInfoMP1::DoesWorldExist(CObjectId world) const {
  return rstl::binary_find(mWorldInfos.begin(), mWorldInfos.end(), world,
                           TWorldInfoFinder()) !=
         mWorldInfos.end();
}

const CUniverseInfoMP1::SWorldInfoMP1& CUniverseInfoMP1::GetWorldInfo(CObjectId world) const {
  return rstl::binary_find(mWorldInfos.begin(), mWorldInfos.end(), world,
                           TWorldInfoFinder())
      ->second;
}

const CUniverseInfoMP1::TMappableObjects*
CUniverseInfoMP1::GetMappableObjects(CObjectId area) const {
  return mMappableObjects.find_sorted(area);
}

const CRedundantHintSetMP1& CUniverseInfoMP1::GetRedundantHintSet() const {
  if (mRedundantHintSet.get() != nullptr && mRedundantHintSet->TryToCache()) {
    return *mRedundantHintSet->GetLast();
  }
  return CRedundantHintSetMP1::EmptyHints();
}

void CUniverseInfoMP1::Initialize(const CGameState& state) {
  const rstl::ncrc_ptr< CUniverseInfo >& universe = state.GetUniverseInfo();
  for (const CAreaInfo& area : universe->GetAreaInfos()) {
    if (area.GetType() != CAreaInfo::kT_World) {
      continue;
    }
    const CAreaInfoMP1 areaInfo = ReadAreaInfoMP1(area.GetMetaData());
    const CObjectId world(area.GetId());
    const TWorldInfos::iterator at =
        rstl::lower_bound(mWorldInfos.begin(), mWorldInfos.end(), world,
                          TWorldInfoFinder());
    if (at != mWorldInfos.end() && at->first == world) {
      continue;
    }

    mWorldInfos.insert(at, TWorldInfo(world, make_world_info(area)));

    const int missing =
        mMappableObjects.size() - mMappableObjects.keys().capacity() + area.GetChildren().size();
    if (missing > 0) {
      mMappableObjects.reserve(ulong(long(mMappableObjects.size())) + uint(missing));
    }
    for (const CGuid& id : area.GetChildren()) {
      const CAreaInfo* child = universe->GetAreaInfo(id);
      if (child == nullptr) {
        continue;
      }
      const CAreaInfoMP1 childInfo = ReadAreaInfoMP1(child->GetMetaData());
      for (const TScanInfo& scan : childInfo.GetScanInfos()) {
        if (rstl::find(mScanInfos.begin(), mScanInfos.end(), scan) == mScanInfos.end()) {
          make_room_for_one(mScanInfos);
          mScanInfos.push_back(scan);
          ++mScanCounts[scan.second];
        }
      }
      mMappableObjects.insert_sorted(CObjectId(id), childInfo.GetMappableObjects());
    }
  }
  rstl::sort(mScanInfos.begin(), mScanInfos.end(), TScanInfoFinder());
}

CUniverseInfoMP1::CAreaInfoMP1
CUniverseInfoMP1::ReadAreaInfoMP1(const CAreaInfo::TMetaData& data) {
  if (data.empty()) {
    return CAreaInfoMP1();
  }
  CMemoryInStream in(data.data(), ulong(long(data.size())));
  return CAreaInfoMP1(in);
}

CUniverseInfoMP1::CAreaInfoMP1::CAreaInfoMP1() {}

CUniverseInfoMP1::CAreaInfoMP1::CAreaInfoMP1(CInputStream& in)
: mScanInfos(in), mMappableObjects(in) {}

CUniverseInfoMP1::SMappableObjectInfoMP1::SMappableObjectInfoMP1(CInputStream& in)
: mId(in), mType(in.ReadUint32()), mVisibility(in.ReadUint32()), mTransform(in) {}

const char16_t* CUniverseInfoMP1::SWorldInfoMP1::GetWorldName() const {
  return CMessageTableManager::Instance()->GetString(mName.c_str()).c_str();
}

const char16_t* CUniverseInfoMP1::SWorldInfoMP1::GetAbbreviatedWorldName() const {
  return CMessageTableManager::Instance()->GetString(mAbbreviatedName.c_str()).c_str();
}

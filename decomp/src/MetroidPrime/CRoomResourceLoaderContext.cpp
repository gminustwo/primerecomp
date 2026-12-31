#include "MetroidPrime/CRoomResourceLoaderContext.hpp"

#include "MetroidPrime/CGameAreaManager.hpp"

CRoomResourceLoaderContext::CRoomResourceLoaderContext(
    const CObjectId& area, CLayerManager& layers, CLoadUnitManager& loadUnits, CGameAreaDockManager& docks,
    CGameAreaBakedLightingManager& bakedLighting, CPerformanceGroupManager& performanceGroups, TIdManager& ids,
    NGameArea::SGameAreaCacheData& cache)
: x14_(0)
, mMaxLoads(CGameAreaManager::skMaxConcurrentLoads)
, mLoads(0)
, x20_(0)
, mArea(area)
, mAllocator(nullptr)
, mTask(kT_None)
, mCache(cache)
, mSeconds(0.005f)
, mLayerSeconds(0.005f)
, mLayers(layers)
, mLoadUnits(loadUnits)
, mDocks(docks)
, mBakedLighting(bakedLighting)
, mPerformanceGroups(performanceGroups)
, mIds(ids)
, mAreas(nullptr)
, mUniverse(nullptr) {}

CRoomResourceLoaderContext::~CRoomResourceLoaderContext() {}

int CRoomResourceLoaderContext::SetMaxLoads(int most) {
  __atomic_store_n(&mMaxLoads, most, __ATOMIC_RELEASE);
  const int left = most - __atomic_load_n(&mLoads, __ATOMIC_ACQUIRE);
  return left > 0 ? left : 0;
}

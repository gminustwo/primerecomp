#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "MetroidPrime/CLayerManager.hpp"
#include "MetroidPrime/CScriptLoadUnit.hpp"
#include "MetroidPrime/SGameAreaHeader.hpp"
#include "MetroidPrime/SMetaData.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameAreaBakedLightingManager;
class CGameAreaDockManager;
class CGameAreaManager;
class CGameAreaResource;
class CLoadUnitManager;
class CPerformanceGroupManager;
class CUniverseStateManager;
class IAllocator;
template < typename Id, uint Count >
class CValueVersionIdManagerProxy;

namespace NGameArea {
struct SGameAreaCacheData;
} // namespace NGameArea

// What the job that loads an area needs, and what comes out of it. The names of the fields are guesses.
class CRoomResourceLoaderContext {
public:
  typedef CValueVersionIdManagerProxy< TUniqueId, 65534 > TIdManager;
  // What the job does next.
  enum ETask : uchar {
    kT_None,
    kT_LoadAreaToken,
    kT_EvaluateLoadUnits,
    kT_InitializeUsingAreaData,
    kT_LoadLoadUnits,
    kT_LoadLayers
  };

  CRoomResourceLoaderContext(const CObjectId& area, CLayerManager& layers, CLoadUnitManager& loadUnits,
                             CGameAreaDockManager& docks, CGameAreaBakedLightingManager& bakedLighting,
                             CPerformanceGroupManager& performanceGroups, TIdManager& ids,
                             NGameArea::SGameAreaCacheData& cache);
  ~CRoomResourceLoaderContext();

  int SetMaxLoads(int most); // returns how many of them are free

  // The names of these are guesses; the job runs on another thread.
  inline int GetMaxLoads() const { return __atomic_load_n(&mMaxLoads, __ATOMIC_ACQUIRE); }
  inline void SetLoads(int loads) { __atomic_store_n(&mLoads, loads, __ATOMIC_RELEASE); }

  rstl::optional_object< TToken< CGameAreaResource > > mResource;
  int x14_;
  int mMaxLoads;
  int mLoads;
  ulong x20_; // CGameAreaMemoryManager's
  CObjectId mArea;
  IAllocator* mAllocator;
  ETask mTask;
  NGameArea::SGameAreaCacheData& mCache;
  NGameArea::SGameAreaHeader mHeader;
  NGameArea::SMetaData mMetaData;
  float mSeconds; // for one step
  float mLayerSeconds;
  rstl::vector< CGuid > mInitialLoadUnits;
  rstl::vector< rstl::pair< CGuid, CScriptLoadUnit::TFlags > > mLoadUnitFlags;
  rstl::vector< CGuid > mLayersToLoad;
  rstl::vector< CGuid > mLoadedLayers;
  CLayerManager::TGuidIterator mNextLayer; // in mLayersToLoad, as the next one
  CLayerManager::TGuidIterator mNextUnregisteredLayer;
  rstl::vector< TUniqueId > mObjects;
  CLayerManager& mLayers;
  CLoadUnitManager& mLoadUnits;
  CGameAreaDockManager& mDocks;
  CGameAreaBakedLightingManager& mBakedLighting;
  CPerformanceGroupManager& mPerformanceGroups;
  TIdManager& mIds;
  const CGameAreaManager* mAreas;
  CUniverseStateManager* mUniverse;
};
CHECK_SIZEOF(CRoomResourceLoaderContext, 0x208);
CHECK_OFFSETOF(CRoomResourceLoaderContext, mHeader, 0x50);
CHECK_OFFSETOF(CRoomResourceLoaderContext, mObjects, 0x1b8);
CHECK_OFFSETOF(CRoomResourceLoaderContext, mIds, 0x1f0);

// Does the parts of loading an area that don't need the game to wait.
class CRoomResourceLoaderJob final : public NJobSystem::CJob {
public:
  explicit CRoomResourceLoaderJob(CRoomResourceLoaderContext* context);
  NJobSystem::EJobResult PerformJob() override;

  // The name is a guess.
  inline CRoomResourceLoaderContext& Context() { return *mContext; }

private:
  bool PerformJobForState();
  bool ShouldResetAndRequeueAfterRun() const;
  bool LockAndLoadAreaToken(); // whether it is there
  void EvaluateLoadUnits();
  void InitializeUsingAreaData();
  bool LoadInitialLayers(float seconds); // whether that was all
  int GetOrCreateLoadUnitEnvironmentVar(const CGuid& id, bool on);
  void InitializeLoadUnits();

  CRoomResourceLoaderContext* mContext;
};
CHECK_SIZEOF(CRoomResourceLoaderJob, 0x48);

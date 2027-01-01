#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "MetroidPrime/CRoomResourceLoaderContext.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameAreaObject;
class CSceneProxy;
class CStateManager;

// Loads an area, a step at a time. The names of the fields are guesses.
class CGameAreaLoader {
public:
  enum EResult { kR_Busy, kR_Canceled, kR_Preloaded, kR_Done };
  enum EStep {
    kS_Start,
    kS_RequestPak,
    kS_WaitForPak,
    kS_WaitForParent,
    kS_StartEvaluatingLoadUnits,
    kS_WaitForLoadUnitEvaluation,
    kS_WaitForEmptyMemory,
    kS_RequestMemory,
    kS_StartLoadingAreaToken,
    kS_WaitForAreaToken,
    kS_WaitForAreaData,
    kS_BeginArea,
    kS_StartLoadUnits,
    kS_BeginContent,
    kS_WaitForContent,
    kS_BuildPromotedTokens,
    kS_ReleaseCachedTokens,
    kS_InitializePerformanceGroups,
    kS_Preloaded, // waits here until the area is wanted
    kS_WaitForLayers,
    kS_ProcessComponents,
    kS_QueueObjects,
    kS_AddObjects,
    kS_ProcessMessages,
    kS_Done
  };

  CGameAreaLoader(TAreaId id, const CObjectId& asset, CLoadUnitManager& loadUnits, CLayerManager& layers,
                  CPerformanceGroupManager& performanceGroups, CGameAreaDockManager& docks,
                  CGameAreaBakedLightingManager& bakedLighting, CRoomResourceLoaderContext::TIdManager& ids,
                  NGameArea::SGameAreaCacheData& cache, CGameAreaObject& objects, CSceneProxy& scene);
  ~CGameAreaLoader();

  EResult ContinueLoad(CStateManager& mgr, float dt, int& budget);
  void AddObjects(CStateManager& mgr, const rstl::memory_array< const TUniqueId >& ids);

  // The game inlines these; the names are guesses.
  inline bool IsPreloaded() const { return mPreloaded; }
  inline EStep GetStep() const { return mStep; }
  inline const rstl::optional_object< TToken< CGameAreaResource > >& GetResource() const { return mContext.mResource; }
  inline const NGameArea::SGameAreaHeader& GetHeader() const { return mContext.mHeader; }
  inline NGameArea::ERoomType GetRoomType() const { return mContext.mMetaData.mRoomType; }

private:
  bool ShouldCancelLoad(const CStateManager& mgr) const;
  bool ProcessUnregisteredComponents(CStateManager& mgr, float seconds);

  bool mPreloaded;
  EStep mStep;
  TAreaId mId;
  CObjectId mAssetId;
  rstl::vector< TUniqueId > mNewObjects; // that came while it was loading
  CGameAreaObject& mObjects;
  CSceneProxy& mScene;
  rstl::optional_object< CToken > mOcclusion;
  rstl::strong_ptr< NJobSystem::CJob > mJob;
  CRoomResourceLoaderContext mContext;
};
CHECK_SIZEOF(CGameAreaLoader, 0x270);

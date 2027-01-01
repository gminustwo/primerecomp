#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/shared_ptr.hpp"
#include "types.h"

class CEffectsManager;
class CGameAreaBakedLightingManager;
class CGameAreaDockManager;
class CGameAreaObject;
class CGameAreaResource;
class CLayerManager;
class CLoadUnitManager;
class CStateManager;
class IAreaGameLogic;

namespace NGameArea {
struct SGameAreaCacheData;
} // namespace NGameArea

// The names of the fields are guesses.
class CRoomResourceUnloaderContext {
public:
  explicit CRoomResourceUnloaderContext(CLoadUnitManager& loadUnits);
  ~CRoomResourceUnloaderContext();

  bool mRunning; // cleared by the job when it is done
  CLoadUnitManager& mLoadUnits;
  float mSeconds; // for one run of the job
};
CHECK_SIZEOF(CRoomResourceUnloaderContext, 0x18);

// Lets go of what the load units held, a little at a time.
class CRoomResourceUnloaderJob final : public NJobSystem::CJob {
public:
  explicit CRoomResourceUnloaderJob(CRoomResourceUnloaderContext* context);
  NJobSystem::EJobResult PerformJob() override;

  // The name is a guess.
  inline CRoomResourceUnloaderContext& Context() { return *mContext; }

private:
  NJobSystem::EJobResult PerformJobForState();
  bool ShouldResetAndRequeueAfterRun() const;
  bool ClearLoadUnitTokens(float seconds); // whether that was all

  CRoomResourceUnloaderContext* mContext;
};
CHECK_SIZEOF(CRoomResourceUnloaderJob, 0x48);

// Takes an area apart, a step at a time. The names of the fields are guesses.
class CGameAreaUnloader {
public:
  CGameAreaUnloader(const TAreaId& id, const CObjectId& asset,
                    const rstl::optional_object< TToken< CGameAreaResource > >& resource, CGameAreaObject& objects,
                    CLoadUnitManager& loadUnits, CLayerManager& layers, CEffectsManager& effects,
                    CGameAreaBakedLightingManager& bakedLighting, CGameAreaDockManager& docks,
                    NGameArea::SGameAreaCacheData& cache, rstl::ncrc_ptr< IAreaGameLogic >& gameLogic);
  ~CGameAreaUnloader();

  bool ContinueUnload(CStateManager& mgr, float dt); // whether it is done

private:
  enum EStep {
    kS_CacheTokens,
    kS_WaitForChildren,
    kS_StopSounds,
    kS_BeginContent,
    kS_UnloadLayers,
    kS_DeleteObjects,
    kS_WaitForObjects,
    kS_WaitForSounds,
    kS_StartJob,
    kS_WaitForJob,
    kS_WaitForContent,
    kS_WaitForGraveyard,
    kS_ReleaseMemory,
    kS_UnloadPak,
    kS_Done
  };

  EStep mStep;
  TAreaId mId;
  CObjectId mAssetId;
  rstl::optional_object< TToken< CGameAreaResource > > mResource;
  CGameAreaObject& mObjects;
  CLoadUnitManager& mLoadUnits;
  CLayerManager& mLayers;
  CEffectsManager& mEffects;
  CGameAreaBakedLightingManager& mBakedLighting;
  CGameAreaDockManager& mDocks;
  NGameArea::SGameAreaCacheData& mCache;
  rstl::ncrc_ptr< IAreaGameLogic > mGameLogic;
  bool mCached; // something was put into mCache
  rstl::strong_ptr< NJobSystem::CJob > mJob;
  CRoomResourceUnloaderContext mContext;
};
CHECK_SIZEOF(CGameAreaUnloader, 0xa8);

#include "MetroidPrime/CGameAreaUnloader.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CAreaPakManager.hpp"
#include "MetroidPrime/CEffectsManager.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaBakedLightingManager.hpp"
#include "MetroidPrime/CGameAreaDockManager.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameAreaMemoryManager.hpp"
#include "MetroidPrime/CGameAreaObject.hpp"
#include "MetroidPrime/CGameAreaResource.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CGameOcclusionManager.hpp"
#include "MetroidPrime/CLayerManager.hpp"
#include "MetroidPrime/CLoadUnitManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CVertexBlendPaletteManager.hpp"
#include "MetroidPrime/IAreaGameLogic.hpp"
#include "MetroidPrime/SGameAreaCacheData.hpp"

CGameAreaUnloader::CGameAreaUnloader(const TAreaId& id, const CObjectId& asset,
                                     const rstl::optional_object< TToken< CGameAreaResource > >& resource,
                                     CGameAreaObject& objects, CLoadUnitManager& loadUnits, CLayerManager& layers,
                                     CEffectsManager& effects, CGameAreaBakedLightingManager& bakedLighting,
                                     CGameAreaDockManager& docks, NGameArea::SGameAreaCacheData& cache,
                                     rstl::ncrc_ptr< IAreaGameLogic >& gameLogic)
: mStep(kS_CacheTokens)
, mId(id)
, mAssetId(asset)
, mResource(resource)
, mObjects(objects)
, mLoadUnits(loadUnits)
, mLayers(layers)
, mEffects(effects)
, mBakedLighting(bakedLighting)
, mDocks(docks)
, mCache(cache)
, mGameLogic(gameLogic)
, mCached(false)
, mJob(rstl::make_strong< CRoomResourceUnloaderJob, CRoomResourceUnloaderJob >(&mContext))
, mContext(loadUnits) {}

CGameAreaUnloader::~CGameAreaUnloader() {}

bool CGameAreaUnloader::ContinueUnload(CStateManager& mgr, float dt) {
  CRoomResourceUnloaderJob* const job = static_cast< CRoomResourceUnloaderJob* >(mJob.get());
  switch (mStep) {
  case kS_CacheTokens:
    mCached = true;
    mLoadUnits.CopyTokenList(mCache.mLoadUnits, mCache.mTokens);
    if (mGameLogic.get() != nullptr) {
      mGameLogic->CacheTokenList(mCache.mTokens);
    }
    if (mResource.valid()) {
      mCache.mTokens.reserve(ulong(long(mCache.mTokens.size()) + 1));
      mCache.mTokens.push_back(*mResource);
    }
    mStep = EStep(mStep + 1);
    // fall through
  case kS_WaitForChildren:
    if (mgr.AreaManager()->HasAnyActiveChildAreas(mAssetId)) {
      break;
    }
    mStep = EStep(mStep + 1);
    break;
  case kS_StopSounds:
    CAudioManager::StopAllSounds(mAssetId);
    mStep = EStep(mStep + 1);
    break;
  case kS_BeginContent:
    if (mgr.OcclusionManager() != nullptr) {
      mgr.OcclusionManager()->RemoveOcclusionArea(mId);
    }
    if (mgr.BlendPaletteManager() != nullptr) {
      mgr.BlendPaletteManager()->RemovePalette(mAssetId);
    }
    mBakedLighting.Shutdown();
    mDocks.Clear();
    if (mGameLogic.get() != nullptr) {
      mGameLogic->BeginUnloadingContent();
    }
    mStep = EStep(mStep + 1);
    break;
  case kS_UnloadLayers: {
    rstl::vector< CGuid > layers;
    mLayers.GetLayerList(layers);
    if (mLayers.UnloadLayersIfLoaded(mgr, layers)) {
      mStep = EStep(mStep + 1);
    }
    break;
  }
  case kS_DeleteObjects:
    mObjects.DeleteAllObjectsRequest(mgr);
    mEffects.Clear();
    mStep = EStep(mStep + 1);
    break;
  case kS_WaitForObjects: {
    const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(mId);
    if ((area.get() == nullptr || !area->HasPendingAreaScriptMessages()) && short(mObjects.GetObjectCount()) < 1) {
      mStep = EStep(mStep + 1);
    }
    break;
  }
  case kS_WaitForSounds:
    if (CAudioManager::WaitingForStoppedAreaSounds(mAssetId)) {
      break;
    }
    mStep = EStep(mStep + 1);
    break;
  case kS_StartJob:
    if (mLoadUnits.ProcessUnloads()) {
      break;
    }
    job->Context().mRunning = true;
    if (mgr.GetShutdownPhase() != CStateManager::kSP_Start) {
      job->Context().mSeconds = 1.f; // nobody plays any more
    }
    NJobSystem::default_priority_manager().ResetAndEnqueue(*mJob);
    mStep = kS_WaitForJob;
    break;
  case kS_WaitForJob:
    if (!job->IsComplete()) {
      break;
    }
    mStep = EStep(mStep + 1);
    break;
  case kS_WaitForContent:
    if (mGameLogic.get() != nullptr && mGameLogic->UpdateUnloadingContent()) {
      break;
    }
    mStep = EStep(mStep + 1);
    break;
  case kS_WaitForGraveyard:
    if (!mgr.ObjectManager().IsGraveyardJobComplete()) {
      break;
    }
    mResource.clear();
    mStep = EStep(mStep + 1);
    break;
  case kS_ReleaseMemory: {
    const uchar references = CGameGlobalObjects::GameAreaMemoryManager().GetAllocatorReferenceCount(mAssetId);
    if (references != 0) {
      if (references != 1) {
        CGameGlobalObjects::GameAreaMemoryManager().DereferenceAllocator(mAssetId);
      } else if (mCached) {
        CGameGlobalObjects::GameAreaMemoryManager().ReleaseAllocatorAndCacheAreaData(mAssetId, rstl::move(mCache));
      } else {
        CGameGlobalObjects::GameAreaMemoryManager().ClearCachedDataForRoom(mAssetId);
        if (!CGameGlobalObjects::GameAreaMemoryManager().ReleaseAllocatorIfEmpty(mAssetId)) {
          break;
        }
      }
    }
    gpResourceStore->RemoveHierarchyPairs(mAssetId);
    mStep = EStep(mStep + 1);
    break;
  }
  case kS_UnloadPak:
    gpAreaPakManager->RequestUnloadWorldPakByResourceId(mAssetId);
    mStep = EStep(mStep + 1);
    break;
  case kS_Done:
    break;
  }
  return mStep == kS_Done;
}

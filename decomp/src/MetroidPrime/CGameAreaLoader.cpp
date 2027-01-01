#include "MetroidPrime/CGameAreaLoader.hpp"

#include "Kyoto/COcclusionResourceData.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CAreaPakManager.hpp"
#include "MetroidPrime/CDependencyGroupManager.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameAreaMemoryManager.hpp"
#include "MetroidPrime/CGameAreaObject.hpp"
#include "MetroidPrime/CGameAreaResource.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CGameOcclusionManager.hpp"
#include "MetroidPrime/CGamePreloadIOWin.hpp"
#include "MetroidPrime/CLayerManager.hpp"
#include "MetroidPrime/CLoadUnitManager.hpp"
#include "MetroidPrime/CPerformanceGroupManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CVertexBlendPaletteManager.hpp"
#include "MetroidPrime/IAreaGameLogic.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/SAreaInfoContext.hpp"
#include "MetroidPrime/SGameAreaCacheData.hpp"

CGameAreaLoader::CGameAreaLoader(TAreaId id, const CObjectId& asset, CLoadUnitManager& loadUnits,
                                 CLayerManager& layers, CPerformanceGroupManager& performanceGroups,
                                 CGameAreaDockManager& docks, CGameAreaBakedLightingManager& bakedLighting,
                                 CRoomResourceLoaderContext::TIdManager& ids, NGameArea::SGameAreaCacheData& cache,
                                 CGameAreaObject& objects, CSceneProxy& scene)
: mPreloaded(false)
, mStep(kS_Start)
, mId(id)
, mAssetId(asset)
, mObjects(objects)
, mScene(scene)
, mJob(rstl::make_strong< CRoomResourceLoaderJob, CRoomResourceLoaderJob >(&mContext))
, mContext(asset, layers, loadUnits, docks, bakedLighting, performanceGroups, ids, cache) {}

CGameAreaLoader::~CGameAreaLoader() {}

CGameAreaLoader::EResult CGameAreaLoader::ContinueLoad(CStateManager& mgr, float dt, int& budget) {
  CRoomResourceLoaderJob* const job = static_cast< CRoomResourceLoaderJob* >(mJob.get());
  NGameArea::SMetaData& meta = mContext.mMetaData;
  switch (mStep) {
  case kS_Start: {
    if (!gpAreaPakManager->GetMetaDataByAreaId(mAssetId, meta)) {
      break;
    }
    mContext.mHeader.mParentAssetId = meta.mParentAssetId;
    if (mAssetId != NGameArea::GetGlobalAreaAssetId(mgr.GetType()) &&
        mContext.mHeader.mParentAssetId == CObjectId::Invalid()) {
      mContext.mHeader.mParentAssetId = NGameArea::GetGlobalAreaAssetId(mgr.GetType());
      meta.mParentAssetId = mContext.mHeader.mParentAssetId;
    }
    CGameAreaManager& areas = *mgr.AreaManager();
    if (meta.mParentAssetId != CObjectId::Invalid()) {
      const rstl::ncrc_ptr< const CGameArea > parent = areas.GetLoadedAreaByAssetId(meta.mParentAssetId);
      if (parent.get() == nullptr) {
        areas.BeginAreaLoad(meta.mParentAssetId, areas.GetArea(mId)->GetLoadType() != kALT_Preload ? kALT_Load : kALT_Preload);
      }
    }
    const SAreaInfoContext info(mAssetId, meta.mParentAssetId, meta.mRoomType);
    mgr.GameState().ConstructAreaStatesIfRequired(info);
    mStep = kS_RequestPak;
    // fall through
  }
  case kS_RequestPak:
    gpAreaPakManager->RequestLoadWorldPakByResourceId(mAssetId, CAreaPakManager::kIP_No);
    mStep = kS_WaitForPak;
    break;
  case kS_WaitForPak:
    if (!gpAreaPakManager->CheckWorldPakFullyLoaded(mAssetId, CAreaPakManager::kIP_No)) {
      break;
    }
    mStep = kS_WaitForParent;
    break;
  case kS_WaitForParent:
    if (meta.mParentAssetId != CObjectId::Invalid()) {
      CGameAreaManager& areas = *mgr.AreaManager();
      const rstl::ncrc_ptr< const CGameArea > loading = areas.GetLoadingAreaByAssetId(meta.mParentAssetId);
      const rstl::ncrc_ptr< const CGameArea > mine = mgr.AreaManager()->GetLoadingAreaByAssetId(mAssetId);
      const bool preloading = mine.get() != nullptr && mine->GetLoadType() == kALT_Preload;
      if (loading.get() == nullptr || (preloading && loading->IsPreloaded())) {
        const rstl::ncrc_ptr< const CGameArea > parent = areas.LoadedAreaByAssetId(meta.mParentAssetId);
        if (parent.get() == nullptr) {
          areas.BeginAreaLoad(meta.mParentAssetId, kALT_Load);
        } else {
          mStep = kS_StartEvaluatingLoadUnits;
        }
      }
    } else {
      mStep = kS_StartEvaluatingLoadUnits;
    }
    break;
  case kS_StartEvaluatingLoadUnits:
    mContext.mSeconds = dt;
    mContext.mAreas = mgr.AreaManager();
    mContext.mUniverse = &mgr.GameState().UniverseState();
    job->Context().mTask = CRoomResourceLoaderContext::kT_EvaluateLoadUnits;
    NJobSystem::default_priority_manager().ResetAndEnqueue(*mJob);
    mStep = kS_WaitForLoadUnitEvaluation;
    // fall through
  case kS_WaitForLoadUnitEvaluation: {
    if (!job->IsComplete()) {
      break;
    }
    // What is kept from the last time is of no use with other load units.
    CGameAreaMemoryManager& memory = CGameGlobalObjects::GameAreaMemoryManager();
    bool valid = false;
    if (memory.TryGetIsCachedDataValidForRoom(mAssetId, mContext.mInitialLoadUnits, valid) && !valid) {
      memory.ClearCachedDataForRoom(mAssetId);
      mStep = kS_WaitForEmptyMemory;
    } else {
      mStep = kS_RequestMemory;
    }
    break;
  }
  case kS_WaitForEmptyMemory:
    if (!CGameGlobalObjects::GetGameAreaMemoryManager().AllocatorIsEmpty(mAssetId)) {
      break;
    }
    mStep = kS_RequestMemory;
    // fall through
  case kS_RequestMemory: {
    if (ShouldCancelLoad(mgr)) {
      return kR_Canceled;
    }
    CGameAreaMemoryManager& memory = CGameGlobalObjects::GameAreaMemoryManager();
    const uint most = memory.GetTotalBucketCountForRoomType(meta.mRoomType);
    const uint buckets = meta.mMemoryBuckets != 0 ? rstl::min_val< uint >(meta.mMemoryBuckets, most) : most;
    mContext.mAllocator =
        memory.RequestAllocator(meta.mRoomType, buckets, mAssetId, meta.mParentAssetId, mContext.mCache, mContext.x20_);
    if (mContext.mAllocator == nullptr) {
      break;
    }
    if (meta.mParentAssetId != CObjectId::Invalid()) {
      const IObjectStore::SRequesterHierarchyPair pair = {mAssetId, meta.mParentAssetId};
      gpResourceStore->AddRequesterHierarchyPair(pair);
    }
    mStep = kS_StartLoadingAreaToken;
    break;
  }
  case kS_StartLoadingAreaToken:
    if (!CGamePreloadIOWin::ArePreloadsLoaded()) {
      break;
    }
    job->Context().mTask = CRoomResourceLoaderContext::kT_LoadAreaToken;
    NJobSystem::default_priority_manager().ResetAndEnqueue(*mJob);
    mStep = kS_WaitForAreaToken;
    break;
  case kS_WaitForAreaToken: {
    if (!job->IsComplete() || !mContext.mResource.valid() || !mContext.mResource->HasLoaded()) {
      break;
    }
    const CGameAreaResource& resource = *mContext.mResource->GetT();
    mContext.mHeader = resource.mHeader;
    mContext.mHeader.mParentAssetId = meta.mParentAssetId;
    mContext.mPerformanceGroups.InitializeFromResourceData(resource.mPerformanceGroups);
    job->Context().mTask = CRoomResourceLoaderContext::kT_InitializeUsingAreaData;
    NJobSystem::default_priority_manager().ResetAndEnqueue(*mJob);
    mStep = kS_WaitForAreaData;
    // fall through
  }
  case kS_WaitForAreaData:
    if (!job->IsComplete()) {
      break;
    }
    mStep = kS_BeginArea;
    break;
  case kS_BeginArea: {
    if (mContext.mCache.mPromotedContent.get() == nullptr) {
      const CObjectTag* const promoted = gpAreaPakManager->GetPromotedAssetsDependencyGroup(mAssetId);
      if (promoted != nullptr) {
        TToken< CDependencyGroup > group(
            gpResourceStore->GetObj(CObjectTag(promoted->GetType(), promoted->GetId(), mAssetId, mContext.mAllocator)));
        group.Lock();
        mContext.mCache.mPromotedContent.reset(NEW CDependencyGroupManager(group));
      }
    }
    mgr.AreaManager()->NotifyBeginAreaLoading(mgr, mAssetId, mId);
    switch (meta.mRoomType) {
    case NGameArea::kRT_Room:
    case NGameArea::kRT_Ui3:
    case NGameArea::kRT_Ui4:
    case NGameArea::kRT_Ui5:
    case NGameArea::kRT_Room7:
    case NGameArea::kRT_Unknown8:
      mScene.RequestGroupIdFromParent();
      break;
    default:
      break;
    }
    const NGameArea::SGameAreaHeader& header = mContext.mResource->GetT()->mHeader;
    if (header.mOcclusionId != gkInvalidAssetId) {
      mOcclusion.assign(gpResourceStore->GetObj(
          CObjectTag(COcclusionResourceData::ResType(), header.mOcclusionId, mAssetId, mContext.mAllocator)));
    }
    mgr.BlendPaletteManager()->InitializeForArea(gpResourceStore, mContext.mAllocator, mAssetId,
                                                 header.mBlendPaletteIds[0], header.mBlendPaletteIds[1],
                                                 header.mBlendPaletteIds[2]);
    mStep = EStep(mStep + 1);
    // fall through
  }
  case kS_StartLoadUnits:
    mContext.mLoadUnits.SetupInitialLoadUnits(
        mgr.GetGameState(),
        NProductionWorkStages::EProductionWorkStage(int(mContext.mHeader.mWorkStages.mProductionWorkStageEnum)),
        mContext.mInitialLoadUnits);
    mContext.SetMaxLoads(budget);
    budget = 0;
    job->Context().mTask = CRoomResourceLoaderContext::kT_LoadLoadUnits;
    NJobSystem::default_priority_manager().ResetAndEnqueue(*mJob);
    mStep = kS_BeginContent;
    // fall through
  case kS_BeginContent: {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(mId);
    rstl::ncrc_ptr< IAreaGameLogic >(area->GameLogic())->BeginLoadingContent();
    mStep = kS_WaitForContent;
    break;
  }
  case kS_WaitForContent:
    if (job->IsComplete()) {
      const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(mId);
      bool wait = false;
      if (mOcclusion.valid()) {
        if (!mOcclusion->IsLocked()) {
          mOcclusion->Lock();
        }
        wait = !mOcclusion->HasLoaded();
      }
      wait |= mgr.BlendPaletteManager()->WaitForLoad(mgr);
      wait |= rstl::ncrc_ptr< IAreaGameLogic >(area->GameLogic())->UpdateLoadingContent();
      if (!wait) {
        mStep = mContext.mCache.mPromotedContent.get() != nullptr ? kS_BuildPromotedTokens : kS_ReleaseCachedTokens;
      }
    } else {
      budget = mContext.SetMaxLoads(budget);
    }
    break;
  case kS_BuildPromotedTokens:
    if (mContext.mCache.mPromotedContent.get() != nullptr &&
        !mContext.mCache.mPromotedContent->BuildTokenList(*gpResourceStore)) {
      break;
    }
    mStep = kS_ReleaseCachedTokens;
    break;
  case kS_ReleaseCachedTokens: {
    rstl::vector< CToken > tokens;
    tokens.swap(mContext.mCache.mTokens);
    mStep = kS_InitializePerformanceGroups;
    // fall through
  }
  case kS_InitializePerformanceGroups: {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(mId);
    mContext.mPerformanceGroups.InitializeLayerStateFromPerformanceGroups(mgr, *area, mContext.mLayers);
    mStep = kS_Preloaded;
    break;
  }
  case kS_Preloaded: {
    mPreloaded = true;
    const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->Area(mId);
    if (area->GetLoadType() != kALT_Preload) {
      const NGameArea::SGameAreaHeader& header = mContext.mResource->GetT()->mHeader;
      if (header.mHasOcclusion) {
        mgr.OcclusionManager()->AddOcclusionArea(mgr, mId, mAssetId, header.mOcclusionId, mOcclusion);
      }
      mStep = kS_WaitForLayers;
      mContext.mLayerSeconds = 0.003f;
      job->Context().mTask = CRoomResourceLoaderContext::kT_LoadLayers;
      NJobSystem::default_priority_manager().ResetAndEnqueue(*mJob);
    }
    break;
  }
  case kS_WaitForLayers:
    if (!job->IsComplete()) {
      break;
    }
    mStep = kS_ProcessComponents;
    // fall through
  case kS_ProcessComponents:
    if (!ProcessUnregisteredComponents(mgr, dt)) {
      break;
    }
    mStep = kS_QueueObjects;
    break;
  case kS_QueueObjects:
    mObjects.AddObjectsOverTime_AddObjectList(rstl::move(mContext.mObjects), rstl::move(mNewObjects));
    mStep = kS_AddObjects;
    break;
  case kS_AddObjects: {
    const bool allowed = mgr.GetScriptMsgsAllowed();
    mgr.SetScriptMsgsAllowed(true);
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(mId);
    const bool done = mObjects.AddObjectsOverTime_Process(mgr, *area, dt);
    mgr.SetScriptMsgsAllowed(allowed);
    if (done) {
      rstl::ncrc_ptr< IAreaGameLogic >(area->GameLogic())->SetObjectsLoaded(true);
      mStep = kS_ProcessMessages;
    }
    break;
  }
  case kS_ProcessMessages: {
    const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(mId);
    if (area->ProcessAreaScriptMessages(mgr)) {
      mStep = kS_Done;
      NGameFile::clean();
    }
    break;
  }
  case kS_Done:
    break;
  }
  return mStep == kS_Done ? kR_Done : mPreloaded ? kR_Preloaded : kR_Busy;
}

bool CGameAreaLoader::ShouldCancelLoad(const CStateManager& mgr) const {
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(mId);
  return area.get() != nullptr && area->GetUnloadWhenLoadComplete();
}

bool CGameAreaLoader::ProcessUnregisteredComponents(CStateManager& mgr, float seconds) {
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->Area(mId);
  mContext.mNextUnregisteredLayer = mContext.mLayers.ProcessUnregisteredLayerComponents(
      mgr, *area, mContext.mNextUnregisteredLayer, mContext.mLayersToLoad.end(), seconds);
  if (CLayerManager::TGuidIterator(mContext.mLayersToLoad.end()) == mContext.mNextUnregisteredLayer) {
    mContext.mLayers.BuildLoadedEntityList(mNewObjects, mContext.mLayersToLoad.begin(), mContext.mLayersToLoad.end());
  }
  return CLayerManager::TGuidIterator(mContext.mLayersToLoad.end()) == mContext.mNextUnregisteredLayer;
}

void CGameAreaLoader::AddObjects(CStateManager& mgr, const rstl::memory_array< const TUniqueId >& ids) {
  mObjects.AddObjects(mgr, *mgr.AreaManager()->Area(mId), ids);
}

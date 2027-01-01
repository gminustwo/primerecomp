#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "MetroidPrime/CGameAreaBakedLightingManager.hpp"
#include "MetroidPrime/CGameAreaDockManager.hpp"
#include "MetroidPrime/CGameAreaResource.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CLayerManager.hpp"
#include "MetroidPrime/CLoadUnitManager.hpp"
#include "MetroidPrime/CRoomResourceLoaderContext.hpp"
#include "MetroidPrime/CScriptLayer.hpp"
#include "MetroidPrime/CUniverseStateManager.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NScriptLoadUnitUtils.hpp"
#include "MetroidPrime/SGameAreaCacheData.hpp"

CRoomResourceLoaderJob::CRoomResourceLoaderJob(CRoomResourceLoaderContext* context)
: CJob(NJobSystem::EJobClass(2), 0, 0), mContext(context) {}

NJobSystem::EJobResult CRoomResourceLoaderJob::PerformJob() {
  PerformJobForState();
  return ShouldResetAndRequeueAfterRun() ? NJobSystem::kJR_ResetAndAgain : NJobSystem::kJR_Done;
}

bool CRoomResourceLoaderJob::PerformJobForState() {
  switch (mContext->mTask) {
  case CRoomResourceLoaderContext::kT_LoadAreaToken:
    if (!LockAndLoadAreaToken()) {
      return true;
    }
    break;
  case CRoomResourceLoaderContext::kT_EvaluateLoadUnits:
    EvaluateLoadUnits();
    break;
  case CRoomResourceLoaderContext::kT_InitializeUsingAreaData:
    InitializeUsingAreaData();
    break;
  case CRoomResourceLoaderContext::kT_LoadLoadUnits: {
    int loads = 0;
    if (mContext->mLoadUnits.ProcessLoads(mContext->GetMaxLoads(), loads)) {
      mContext->SetLoads(loads);
      return true;
    }
    break;
  }
  case CRoomResourceLoaderContext::kT_LoadLayers: {
    if (!LoadInitialLayers(mContext->mLayerSeconds)) {
      return true;
    }
    mContext->mNextUnregisteredLayer = mContext->mLayersToLoad.begin();
    ulong count = 0;
    for (const CGuid& id : mContext->mLayersToLoad) {
      const CScriptLayer* const layer = mContext->mLayers.GetLayer(id);
      if (layer != nullptr) {
        count += ulong(long(layer->GetUnregistered().size()));
      }
    }
    mContext->mObjects.clear();
    mContext->mObjects.reserve(count);
    for (const CGuid& id : mContext->mLayersToLoad) {
      const CScriptLayer* const layer = mContext->mLayers.GetLayer(id);
      if (layer != nullptr) {
        for (const CGameObjectComponent* object : layer->GetUnregistered()) {
          mContext->mObjects.push_back(object->GetUniqueId());
        }
      }
    }
    break;
  }
  case CRoomResourceLoaderContext::kT_None:
    break;
  }
  mContext->mTask = CRoomResourceLoaderContext::kT_None;
  return true;
}

bool CRoomResourceLoaderJob::ShouldResetAndRequeueAfterRun() const {
  switch (mContext->mTask) {
  case CRoomResourceLoaderContext::kT_LoadAreaToken:
  case CRoomResourceLoaderContext::kT_LoadLoadUnits:
  case CRoomResourceLoaderContext::kT_LoadLayers:
    return true;
  default:
    return false;
  }
}

bool CRoomResourceLoaderJob::LockAndLoadAreaToken() {
  if (mContext->mResource.valid()) {
    return mContext->mResource->HasLoaded();
  }
  CToken token = gpResourceStore->GetObj(CObjectTag('ROOM', mContext->mArea, mContext->mArea, mContext->mAllocator));
  token.Lock();
  mContext->mResource.assign(TToken< CGameAreaResource >(token));
  return false;
}

void CRoomResourceLoaderJob::EvaluateLoadUnits() {
  CAreaState* const state = mContext->mUniverse->AreaState(mContext->mArea);
  if (state != nullptr) {
    state->EnvironmentVars().AddMissingVariables(mContext->mMetaData.mEnvironmentVars);
  }
  const NGameArea::SMetaData::TLoadUnits* const units = mContext->mMetaData.mLoadUnits.get();
  if (units == nullptr || units->empty()) {
    return;
  }

  mContext->mInitialLoadUnits.reserve(ulong(long(units->size())));
  mContext->mLoadUnitFlags.reserve(ulong(long(units->size())));
  for (const NGameArea::SScriptLoadUnitMetaData& unit : *units) {
    CScriptLoadUnit::TFlags flags = unit.mFlags;
    const int value = GetOrCreateLoadUnitEnvironmentVar(unit.GetVariableId(), flags.Has(CScriptLoadUnit::kLUF_Unknown0));
    // 1: on, 2: on whatever its logic says
    flags.Set(CScriptLoadUnit::kLUF_Unknown0, value == 1 || value == 2);
    if (unit.mLogic.get() != nullptr) {
      CMemoryInStream in(unit.mLogic->data(), ulong(long(unit.mLogic->size())));
      const bool wanted = NScriptLoadUnitUtils::EvaluateLoadUnitLogic(in, *mContext->mUniverse, *mContext->mAreas,
                                                                      mContext->mArea, mContext->mHeader.mParentAssetId);
      flags.Set(CScriptLoadUnit::kLUF_ForGameMode, wanted || value == 2);
    } else {
      flags.Set(CScriptLoadUnit::kLUF_ForGameMode, true);
    }
    if (flags.Has(CScriptLoadUnit::kLUF_Unknown0) && flags.Has(CScriptLoadUnit::kLUF_ForGameMode)) {
      mContext->mInitialLoadUnits.push_back(unit.mId);
    }
    mContext->mLoadUnitFlags.push_back(rstl::pair< CGuid, CScriptLoadUnit::TFlags >(unit.mId, flags));
  }
}

void CRoomResourceLoaderJob::InitializeUsingAreaData() {
  const CGameAreaResource& resource = *mContext->mResource->GetT();
  mContext->mDocks.SetResource(*mContext->mResource);
  mContext->mBakedLighting.SetResource(*mContext->mResource);
  mContext->mBakedLighting.SetBakedLightingTextureTokenId(resource.mBakedLightingTexture, mContext->mArea);
  mContext->mBakedLighting.SetBakedLightingProbeTokenId(resource.mBakedLightingProbes, mContext->mArea);
  InitializeLoadUnits();
  mContext->mLayers.ConstructLayers(mContext->mArea, *mContext->mResource);
}

bool CRoomResourceLoaderJob::LoadInitialLayers(float seconds) {
  if (mContext->mLayersToLoad.empty()) {
    rstl::vector< CGuid > layers;
    mContext->mLayers.GetLayerList(layers);
    mContext->mLayersToLoad.reserve(ulong(long(layers.size())));
    for (const CGuid& id : layers) {
      if (NGameArea::should_layer_be_loaded(id, mContext->mLayers, mContext->mLoadUnits)) {
        mContext->mLayersToLoad.push_back(id);
      }
    }
    mContext->mNextLayer = mContext->mLayersToLoad.begin();
  }
  mContext->mNextLayer = mContext->mLayers.LoadLayersIfUnloaded_MaxTime(
      mContext->mArea, mContext->mIds, mContext->mNextLayer, mContext->mLayersToLoad.end(), seconds,
      mContext->mLoadedLayers);
  return CLayerManager::TGuidIterator(mContext->mLayersToLoad.end()) == mContext->mNextLayer;
}

int CRoomResourceLoaderJob::GetOrCreateLoadUnitEnvironmentVar(const CGuid& id, bool on) {
  if (id == CGuid::skInvalidGuidBase) {
    return 1;
  }
  return mContext->mUniverse->GetOrCreateEnvironmentVar(mContext->mArea, id, on, CScriptLoadUnit::skLoadUnitEnvVarName,
                                                        0, 1, 0, 2);
}

void CRoomResourceLoaderJob::InitializeLoadUnits() {
  const CGameAreaResource& resource = *mContext->mResource->GetT();
  for (const CScriptLoadUnitResourceData& data : resource.mLoadUnits) {
    CScriptLoadUnit::TFlags flags = data.mFlags;
    const bool preload = flags.Has(CScriptLoadUnit::kLUF_Unknown0);
    for (const rstl::pair< CGuid, CScriptLoadUnit::TFlags >& known : mContext->mLoadUnitFlags) {
      if (known.first == data.mId) {
        flags = known.second;
        break;
      }
    }
    rstl::vector< CToken > tokens;
    tokens.reserve(ulong(long(data.mAssets.size())));
    for (const CObjectId& asset : data.mAssets) {
      tokens.push_back(gpResourceStore->GetObj(
          CObjectTag(gpResourceFactory->GetTypeById(asset), asset, mContext->mArea, mContext->mAllocator)));
    }
    mContext->mLoadUnits.AddLoadUnit(rstl::make_ncrc_ptr< CScriptLoadUnit >(data, flags, tokens, preload));
  }
}

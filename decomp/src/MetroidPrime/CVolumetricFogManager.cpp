#include "MetroidPrime/CVolumetricFogManager.hpp"

#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CWindManager.hpp"
#include "MetroidPrime/Components/CVolumetricFogGOC.hpp"
#include "MetroidPrime/Components/CVolumetricFogHintGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIVolumetricFogInterpolation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVolumetricFog.hpp"

CVolumetricFogManager::CVolumetricFogManager() {}

CVolumetricFogManager::~CVolumetricFogManager() {}

const SLdrVolumetricFog* CVolumetricFogManager::GetCurrentHintScriptData(const CStateManager& mgr) const {
  const CGameObjectComponent* hint = mgr.GetObjectManager().GetComponentById(mHintManager.GetCurrentHintId());
  if (hint == nullptr || hint->EntityGOC() == nullptr) {
    return nullptr;
  }
  const CVolumetricFogGOC* fog = FindComponent< CVolumetricFogGOC >(mgr, *hint->EntityGOC(), 0x1b9cd84f);
  return fog != nullptr ? fog->GetData() : nullptr;
}

void CVolumetricFogManager::Update(CStateManager& mgr, float dt) {
  mHintManager.Update(mgr, dt, CAreaPrioritizedGameHintManager::THintChangedCallback(
                                   this, &CVolumetricFogManager::OnHintChangedCallback));
  UpdateSceneNode(mgr, dt);
}

void CVolumetricFogManager::OnHintChangedCallback(CStateManager& mgr, const IGameHintGOC* hint,
                                                  const IGameHintGOC* oldHint,
                                                  CAreaPrioritizedGameHintManager::EChangeType change) {
  if (mgr.GetFrameCount() == 0) {
    mInterpolation = rstl::auto_ptr< IVolumetricFogInterpolation >();
    return;
  }
  rstl::rc_ptr< SLdrIVolumetricFogInterpolation > data;
  if (change == CAreaPrioritizedGameHintManager::kCT_End) {
    if (const CVolumetricFogHintGOC* fogHint = CVolumetricFogHintGOC::CastToConstPtr(oldHint)) {
      data = rstl::static_pointer_cast< SLdrIVolumetricFogInterpolation >(fogHint->GetData().x20_);
    }
  } else if (change == CAreaPrioritizedGameHintManager::kCT_Begin) {
    if (const CVolumetricFogHintGOC* fogHint = CVolumetricFogHintGOC::CastToConstPtr(hint)) {
      data = rstl::static_pointer_cast< SLdrIVolumetricFogInterpolation >(fogHint->GetData().x10_);
    }
  }
  data = IVolumetricFogInterpolation::DeepCopyScriptData(data);
  mInterpolation = IVolumetricFogInterpolation::BuildFromScriptData(data);
  if (mInterpolation.get() != nullptr) {
    const SVolumetricFogDynamicData& fog = VolumetricFogSceneNodeProxy(mgr)->GetDynamicData();
    mInterpolationData.mStart = fog;
    mInterpolationData.mCurrent = fog;
    mInterpolationData.mDone = false;
  }
}

void CVolumetricFogManager::UpdateSceneNode(CStateManager& mgr, float dt) {
  CVolumetricFogSceneNodeProxy* node = VolumetricFogSceneNodeProxy(mgr);
  if (node == nullptr) {
    return;
  }
  SVolumetricFogDynamicData& current = node->DynamicData();
  const float time = current.mTime;
  SVolumetricFogDynamicData fog = NVolumetricFogInterpolation::compute_empty_volumetric_fog(current);
  bool active = false;
  if (const SLdrVolumetricFog* data = GetCurrentHintScriptData(mgr)) {
    fog = CVolumetricFogGOC::BuildDynamicData(*data);
    if (!data->mVolumetricFogWind.xc_) {
      fog.mWind = current.mWind;
    }
    active = true;
  }
  if (mInterpolation.get() != nullptr) {
    mInterpolation->UpdateInterpolation(mgr, dt, fog, mInterpolationData);
    current = mInterpolationData.mCurrent;
    active = true;
    if (mInterpolationData.mDone) {
      mInterpolation = rstl::auto_ptr< IVolumetricFogInterpolation >();
    }
  } else {
    current = fog;
  }
  current.mTime = time + dt;
  node->SetActive(active);
}

void CVolumetricFogManager::UpdateRenderState(const CStateManager& mgr) {}

CVolumetricFogSceneNodeProxy* CVolumetricFogManager::VolumetricFogSceneNodeProxy(CStateManager& mgr) {
  if (mNode.get() == nullptr) {
    RebuildSceneNode(mgr);
    ConnectNotifyWindVelocityFunctor(mgr);
  }
  return mNode.get();
}

HINT_MANAGER_REQUESTS(CVolumetricFogManager, CVolumetricFogHintGOC)

void CVolumetricFogManager::ConnectNotifyWindVelocityFunctor(CStateManager& mgr) {
  mWindSlot = mgr.GameData()->WindManager()->ConnectNotifyWindVelocitySignal(
      CWindManager::TNotifyWindVelocityCallback(this, &CVolumetricFogManager::NotifyWindVelocityFunctor));
}

void CVolumetricFogManager::NotifyWindVelocityFunctor(CStateManager& mgr, CVector3f wind) {
  const SLdrVolumetricFog* data = GetCurrentHintScriptData(mgr);
  if (data != nullptr && !data->mVolumetricFogWind.xc_) {
    if (CVolumetricFogSceneNodeProxy* node = VolumetricFogSceneNodeProxy(mgr)) {
      node->DynamicData().mWind = wind;
    }
  }
}

void CVolumetricFogManager::RebuildSceneNode(CStateManager& mgr) {
  mNode.reset();
  const CVolumetricFogSceneNodeCreateData createData("");
  const SVolumetricFogDynamicData fog;
  mNode.reset(CVolumetricFogSceneNodeProxy::Build(mgr.SceneManager()->GetMasterScene(), createData, fog, false));
}

uint CVolumetricFogManager::AddRegion(CStateManager& mgr, const SVolumetricFogCreateState& createState,
                                      const SVolumetricFogRegionState& state) {
  CVolumetricFogSceneNodeProxy* node = VolumetricFogSceneNodeProxy(mgr);
  return node != nullptr ? node->AddRegion(createState, state) : uint(-1);
}

void CVolumetricFogManager::RemoveRegion(uint handle) {
  if (mNode.get() != nullptr) {
    mNode->RemoveRegion(handle);
  }
}

void CVolumetricFogManager::UpdateRegionRenderState(uint handle, const SVolumetricFogRegionState& state) const {
  if (mNode.get() != nullptr) {
    mNode->ChangeRegion(handle, state);
  }
}

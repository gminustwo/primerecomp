#include "MetroidPrime/CHeatDistortionHintManager.hpp"

#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NRenderLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseData.hpp"

SHeatDistortionHint::SHeatDistortionHint() : mPriority(10), mStrength(0.f), mArea(gkInvalidAssetId) {}

SHeatDistortionHint::SHeatDistortionHint(uint priority, float strength)
: mPriority(priority), mStrength(strength), mArea(gkInvalidAssetId) {}

CHeatDistortionHintManager::CHeatDistortionHintManager(const rstl::ncrc_ptr< CSceneProxy >& scene)
: mStrength(0.f), mTargetStrength(0.f), mSpeed(0.f, 0.f), mScene(scene) {}

CHeatDistortionHintManager::~CHeatDistortionHintManager() { mNode.reset(); }

void CHeatDistortionHintManager::AddHeatDistortionHint(SHeatDistortionHint& hint) { mHints.push_back(hint); }

void CHeatDistortionHintManager::RemoveHeatDistortionHint(SHeatDistortionHint& hint) {
  if (mHints.contains(&hint)) {
    mHints.remove(hint);
  }
}

void CHeatDistortionHintManager::Update(const CStateManager& mgr, float dt) {
  if (!RebuildSceneNodeIfNecessary(mgr, mScene)) {
    return;
  }
  const CGameAreaManager& areas = *mgr.AreaManager();
  const CObjectId current = areas.GetCurrentAreaAssetId();
  uint priority = 0;
  for (const SHeatDistortionHint* hint = mHints.first(); hint != nullptr; hint = mHints.next(*hint)) {
    if ((hint->mArea == gkInvalidAssetId || areas.IsOrParentOfComparisonAreaAssetId(current, hint->mArea)) &&
        hint->mPriority > priority) {
      priority = hint->mPriority;
    }
  }
  mTargetStrength = 0.f;
  for (const SHeatDistortionHint* hint = mHints.first(); hint != nullptr; hint = mHints.next(*hint)) {
    if ((hint->mArea == gkInvalidAssetId || areas.IsOrParentOfComparisonAreaAssetId(current, hint->mArea)) &&
        hint->mPriority == priority) {
      mTargetStrength += hint->mStrength;
    }
  }
  mTargetStrength = CMath::FastMin(mTargetStrength, 1.f);
  if (mStrength < mTargetStrength) {
    mStrength = CMath::FastMin(mTargetStrength, mStrength + 0.002f);
  } else if (mStrength > mTargetStrength) {
    mStrength = CMath::FastMax(mTargetStrength, mStrength - 0.001f);
  }
  SHeatDistortionData& distortion = mNode->HeatDistortionData();
  distortion.mOffset.SetX(distortion.mOffset.GetX() + mSpeed.GetX() * dt);
  distortion.mOffset.SetY(distortion.mOffset.GetY() + mSpeed.GetY() * dt);
  // The strength of the frame before.
  mNode->SetActive(!(__builtin_fabsf(distortion.mScale.GetY()) < 0.00001f));
  mNode->HeatDistortionData().mDebug = false;
  mNode->HeatDistortionData().mScale.SetY(mStrength);
}

bool CHeatDistortionHintManager::RebuildSceneNodeIfNecessary(const CStateManager& mgr,
                                                             const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mNode.get() != nullptr) {
    return true;
  }
  SLdrRenderLooseData data;
  if (NRenderLooseData::load_render_data(data, *gpResourceFactoryImpl, *gpResourceStore)) {
    const CHeatDistortionContextSceneNodeCreateData createData(CContextSceneNodeCreateData("HeatDistortion"));
    mNode.reset(CHeatDistortionContextSceneNodeProxy::Build(scene, false, 11, createData));
    mNode->HeatDistortionData().mScale.SetX(data.mHeatDistortionLooseData.mScale);
    mNode->HeatDistortionData().mDebug = false;
    mNode->HeatDistortionData().mTexture.assign(gpResourceStore->GetObj(
        NTextureFormat::build_texture_tag(data.mHeatDistortionLooseData.mTexture, CObjectId::Invalid())));
    mSpeed = CVector2f(data.mHeatDistortionLooseData.mSpeedX, data.mHeatDistortionLooseData.mSpeedY);
  }
  return mNode.get() != nullptr;
}

void CHeatDistortionHintManager::UpdateForShutdown() { mNode.reset(); }

bool CHeatDistortionHintManager::ContainsHint(const SHeatDistortionHint& hint) const {
  for (const SHeatDistortionHint* other = mHints.first(); other != nullptr; other = mHints.next(*other)) {
    if (other == &hint) {
      return true;
    }
  }
  return false;
}

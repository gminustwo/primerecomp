#include "MetroidPrime/CXRayHintManager.hpp"

#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CXRayHintMP1GOC.hpp"

CXRayHintManager::CXRayHintManager() {}

CXRayHintManager::CXRayHintManager(const rstl::ncrc_ptr< CSceneProxy >& scene) : mScene(scene) {}

CXRayHintManager::~CXRayHintManager() {}

void CXRayHintManager::Initialize(CStateManager& mgr) { mScene = mgr.SceneManager()->MasterScene(); }

void CXRayHintManager::Update(CStateManager& mgr, float dt) {
  mHintManager.Update(mgr, dt, CAreaPrioritizedGameHintManager::THintChangedCallback(
                                   this, &CXRayHintManager::OnHintChangedCallback));
  UpdateTransition(mgr, dt);
  UpdateXRay(mgr);
}

void CXRayHintManager::OnHintChangedCallback(CStateManager& mgr, const IGameHintGOC* hint, const IGameHintGOC* oldHint,
                                             CAreaPrioritizedGameHintManager::EChangeType change) {
  const CXRayHintMP1GOC* newXRay = CXRayHintMP1GOC::CastToConstPtr(hint);
  const CXRayHintMP1GOC* oldXRay = CXRayHintMP1GOC::CastToConstPtr(oldHint);
  if (newXRay != nullptr) {
    const SLdrXRayHintMP1& data = newXRay->GetData();
    const SXRay to(data.xc_, data.x10_, data.x14_, data.x18_);
    if (!(data.x1c_ <= 0.f)) {
      mTransition = STimedTransition< SXRay >(mCurrent, to, data.x1c_);
    } else {
      mCurrent = to;
      mTransition.clear();
    }
  } else if (oldXRay != nullptr) {
    const float duration = oldXRay->GetData().x20_;
    const SXRay to;
    if (duration > 0.f) {
      mTransition = STimedTransition< SXRay >(mCurrent, to, duration);
    } else {
      mCurrent = to;
      mTransition.clear();
    }
  }
}

void CXRayHintManager::UpdateTransition(const CStateManager& mgr, float dt) {
  if (mTransition.valid()) {
    mTransition->mElapsed += dt;
    if (mTransition->mElapsed >= mTransition->mDuration) {
      mCurrent = mTransition->mTo;
      mTransition.clear();
    } else {
      const SXRay& from = mTransition->mFrom;
      const SXRay& to = mTransition->mTo;
      const float t = mTransition->mElapsed / mTransition->mDuration;
      mCurrent.mDepthHigh = from.mDepthHigh + t * (to.mDepthHigh - from.mDepthHigh);
      mCurrent.mBackgroundGamma = from.mBackgroundGamma + t * (to.mBackgroundGamma - from.mBackgroundGamma);
      mCurrent.mDepthLow = from.mDepthLow + t * (to.mDepthLow - from.mDepthLow);
      mCurrent.mShadowMod = from.mShadowMod + t * (to.mShadowMod - from.mShadowMod);
    }
    return;
  }
  const CXRayHintMP1GOC* xray =
      CXRayHintMP1GOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mHintManager.GetCurrentHintId()));
  if (xray != nullptr) {
    mCurrent.mDepthHigh = xray->GetData().xc_;
    mCurrent.mDepthLow = xray->GetData().x10_;
    mCurrent.mBackgroundGamma = xray->GetData().x14_;
    mCurrent.mShadowMod = xray->GetData().x18_;
  } else {
    mCurrent = SXRay();
  }
}

void CXRayHintManager::UpdateXRay(const CStateManager& mgr) {
  BuildNodeIfNecessary();
  if (mNode.get() == nullptr) {
    return;
  }
  mNode->SetActive(true);
  const SXRay current = mCurrent;
  SXRayData data;
  data.mDepthHigh = current.mDepthHigh / NRenderDebugDefaults::skXRayUIConst;
  data.mDepthLow = current.mDepthLow / NRenderDebugDefaults::skXRayUIConst;
  data.mBackgroundGamma = current.mBackgroundGamma;
  data.mShadowMod = current.mShadowMod;
  mNode->XRayData() = data;
}

HINT_MANAGER_REQUESTS(CXRayHintManager, CXRayHintMP1GOC)

void CXRayHintManager::BuildNodeIfNecessary() {
  if (mScene && mNode.get() == nullptr) {
    const CXRayContextSceneNodeCreateData createData(CContextSceneNodeCreateData("XRay Node"));
    mNode.reset(CXRayContextSceneNodeProxy::Build(mScene, true, 16, createData));
  }
}

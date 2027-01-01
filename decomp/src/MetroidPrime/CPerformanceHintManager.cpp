#include "MetroidPrime/CPerformanceHintManager.hpp"

#include "Kyoto/Graphics/CDynamicResolutionContextSceneNode.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CGameGraphics.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"

CPerformanceHintManager::CPerformanceHintManager() {}

CPerformanceHintManager::~CPerformanceHintManager() { mSceneNodeProxy.reset(); }

void CPerformanceHintManager::AddPerformanceHint(SPerformanceHint& hint) { mHints.push_back(hint); }

void CPerformanceHintManager::RemovePerformanceHint(SPerformanceHint& hint) {
  if (mHints.contains(&hint)) {
    mHints.remove(hint);
  }
}

void CPerformanceHintManager::Update(CStateManager& mgr) {
  if (mSceneNodeProxy.get() == nullptr) {
    RebuildSceneNode(mgr);
    if (mSceneNodeProxy.get() == nullptr) {
      return;
    }
  }
  static const NDynamicResolution::SDesc skDefault;
  const NDynamicResolution::SDesc* best = nullptr;
  NDynamicResolution::EMode mode = NDynamicResolution::kM_Off;
  int priority = -1;
  int count = 0;
  for (const SPerformanceHint* hint = mHints.first(); hint != nullptr; hint = mHints.next(*hint)) {
    if (hint->mPriority > priority) {
      count = 1;
      best = &hint->mDynamicResolution;
      priority = hint->mPriority;
      mode = best->mMode;
    } else if (hint->mPriority == priority) {
      ++count;
      if (hint->mDynamicResolution.mMode > mode) {
        best = &hint->mDynamicResolution;
        mode = best->mMode;
      }
    }
  }
  NDynamicResolution::SDesc& desc = mSceneNodeProxy->Desc();
  if (best == nullptr) {
    desc = skDefault;
  } else if (mode == NDynamicResolution::kM_Off || count == 1) {
    desc = *best;
  } else {
    // All of the same importance and mode count together.
    desc = *best;
    for (const SPerformanceHint* hint = mHints.first(); hint != nullptr; hint = mHints.next(*hint)) {
      const NDynamicResolution::SDesc& other = hint->mDynamicResolution;
      if (&other == best || hint->mPriority != priority || other.mMode != mode) {
        continue;
      }
      if (desc.mMode == NDynamicResolution::kM_Monitor) {
        desc.mMonitor.mScale *= other.mMonitor.mScale;
        desc.mMonitor.x8_ *= other.mMonitor.x8_;
        desc.mMonitor.x0_ = CMath::FastMax(other.mMonitor.x0_, desc.mMonitor.x0_);
        desc.mMonitor.xc_ = CMath::FastMax(other.mMonitor.xc_, desc.mMonitor.xc_);
        desc.mMonitor.x10_ = CMath::FastMax(other.mMonitor.x10_, desc.mMonitor.x10_);
      } else if (desc.mMode == NDynamicResolution::kM_Explicit) {
        desc.mExplicit.mScale *= other.mExplicit.mScale;
        desc.mExplicit.mTransition = other.mExplicit.mTransition != 0 ? desc.mExplicit.mTransition : 0;
      }
      desc.x20_ &= other.x20_;
    }
  }
  gpGameGraphics->SetX10(mSceneNodeProxy->Desc().x20_);
}

CSceneNodeProxy* CPerformanceHintManager::SceneNodeProxy(CStateManager& mgr) {
  if (mSceneNodeProxy.get() == nullptr) {
    RebuildSceneNode(mgr);
  }
  return mSceneNodeProxy.get();
}

const NDynamicResolution::SDesc* CPerformanceHintManager::GetActiveHintDesc() const {
  return mSceneNodeProxy.get() != nullptr ? &mSceneNodeProxy->Desc() : nullptr;
}

CSceneNodeProxy* CPerformanceHintManager::GetSceneNodeProxy() const { return mSceneNodeProxy.get(); }

void CPerformanceHintManager::RebuildSceneNode(CStateManager& mgr) {
  mSceneNodeProxy.reset();
  mSceneNodeProxy.reset(CDynamicResolutionContextSceneNodeProxy::Build(
      mgr.SceneManager()->GetMasterScene(), true, 15, CDynamicResolutionContextSceneNodeCreateData("Dynamic Resolution")));
}

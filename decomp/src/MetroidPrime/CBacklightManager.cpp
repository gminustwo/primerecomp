#include "MetroidPrime/CBacklightManager.hpp"

#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CBacklightGOC.hpp"

CBacklightManager::CBacklightManager() {}

CBacklightManager::~CBacklightManager() {}

void CBacklightManager::Update(CStateManager& mgr, float dt) {
  mHintManager.Update(mgr, dt, CAreaPrioritizedGameHintManager::THintChangedCallback(
                                   this, &CBacklightManager::OnHintChangedCallback));
  UpdateTransition(mgr, dt);
  UpdateBacklight(mgr);
}

void CBacklightManager::OnHintChangedCallback(CStateManager& mgr, const IGameHintGOC* hint,
                                              const IGameHintGOC* oldHint,
                                              CAreaPrioritizedGameHintManager::EChangeType change) {
  const CBacklightGOC* newBacklight = CBacklightGOC::CastToConstPtr(hint);
  const CBacklightGOC* oldBacklight = CBacklightGOC::CastToConstPtr(oldHint);
  if (newBacklight != nullptr && oldBacklight == nullptr) {
    mCurrent = SCoefficients(newBacklight->GetData().x14_, newBacklight->GetData().x18_);
    mTransition.clear();
  } else if (newBacklight != nullptr && oldBacklight != nullptr) {
    const float duration = newBacklight->GetData().xc_;
    if (!(duration <= 0.f)) {
      const SCoefficients to(newBacklight->GetData().x14_, newBacklight->GetData().x18_);
      mTransition = STimedTransition< SCoefficients >(mCurrent, to, duration);
    } else {
      // The game takes the first number for both. UpdateTransition corrects it.
      mCurrent = SCoefficients(newBacklight->GetData().x14_, newBacklight->GetData().x14_);
      mTransition.clear();
    }
  } else if (newBacklight == nullptr && oldBacklight != nullptr) {
    const float duration = oldBacklight->GetData().x10_;
    if (duration > 0.f) {
      mTransition = STimedTransition< SCoefficients >(mCurrent, SCoefficients(), duration);
    } else {
      mCurrent = SCoefficients();
      mTransition.clear();
    }
  }
}

void CBacklightManager::UpdateTransition(const CStateManager& mgr, float dt) {
  if (mTransition.valid()) {
    mTransition->mElapsed += dt;
    if (mTransition->mElapsed >= mTransition->mDuration) {
      mCurrent = mTransition->mTo;
      mTransition.clear();
    } else {
      const float t = mTransition->mElapsed / mTransition->mDuration;
      mCurrent.mTop = mTransition->mFrom.mTop + t * (mTransition->mTo.mTop - mTransition->mFrom.mTop);
      mCurrent.mBack = mTransition->mFrom.mBack + t * (mTransition->mTo.mBack - mTransition->mFrom.mBack);
    }
    return;
  }
  const CBacklightGOC* backlight =
      CBacklightGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mHintManager.GetCurrentHintId()));
  if (backlight != nullptr) {
    mCurrent.mTop = backlight->GetData().x14_;
    mCurrent.mBack = backlight->GetData().x18_;
  } else {
    mCurrent = SCoefficients();
  }
}

void CBacklightManager::UpdateBacklight(const CStateManager& mgr) {
  if (mNode.get() == nullptr) {
    const CBacklightContextSceneNodeCreateData createData("BacklightManager", 1.f, 1.f);
    mNode.reset(
        CBacklightContextSceneNodeProxy::Build(mgr.SceneManager()->GetMasterScene(), true, createData, 13));
  }
  mNode->SetBackCoeff(mCurrent.mBack);
  mNode->SetTopCoeff(mCurrent.mTop);
}

HINT_MANAGER_REQUESTS(CBacklightManager, CBacklightGOC)

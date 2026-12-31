#include "MetroidPrime/CChromaticAberrationManager.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CChromaticAberrationGOC.hpp"

inline CChromaticAberrationManager::SAberration::SAberration(const CChromaticAberrationGOC& hint)
: mHint(hint.GetUniqueId())
, mEnabled(hint.GetData().x61_)
, mIntensity(hint.GetIntensity(0.f))
, mFadeStart(hint.GetData().x4c_)
, mFadeWidth(hint.GetData().x50_)
, mFadeMin(hint.GetData().x54_)
, mTime(0.f) {}

static inline float IntensityById(const CStateManager& mgr, TUniqueId hint, float time) {
  const CChromaticAberrationGOC* aberration =
      CChromaticAberrationGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(hint));
  return aberration != nullptr ? aberration->GetIntensity(time) : 0.f;
}

CChromaticAberrationManager::CChromaticAberrationManager(const rstl::ncrc_ptr< CSceneProxy >& scene)
: mScene(scene) {}

CChromaticAberrationManager::~CChromaticAberrationManager() {}

void CChromaticAberrationManager::Update(CStateManager& mgr, float dt) {
  mHintManager.Update(mgr, dt, CAreaPrioritizedGameHintManager::THintChangedCallback(
                                   this, &CChromaticAberrationManager::OnHintChangedCallback));
  UpdateTransition(mgr, dt);
  UpdateAberration(mgr);
}

void CChromaticAberrationManager::OnHintChangedCallback(CStateManager& mgr, const IGameHintGOC* hint,
                                                        const IGameHintGOC* oldHint,
                                                        CAreaPrioritizedGameHintManager::EChangeType change) {
  const CChromaticAberrationGOC* newAberration = CChromaticAberrationGOC::CastToConstPtr(hint);
  const CChromaticAberrationGOC* oldAberration = CChromaticAberrationGOC::CastToConstPtr(oldHint);
  if (newAberration != nullptr && oldAberration == nullptr) {
    mCurrent = SAberration(*newAberration);
    mTransition.clear();
  } else if (newAberration != nullptr && oldAberration != nullptr) {
    const float duration = newAberration->GetData().x58_;
    const SAberration to(*newAberration);
    if (!(duration <= 0.f)) {
      mTransition = STimedTransition< SAberration >(mCurrent, to, duration);
    } else {
      mCurrent = to;
      mTransition.clear();
    }
  } else if (newAberration == nullptr && oldAberration != nullptr) {
    const float duration = oldAberration->GetData().x5c_;
    const SAberration to;
    if (duration > 0.f) {
      mTransition = STimedTransition< SAberration >(mCurrent, to, duration);
    } else {
      mCurrent = to;
      mTransition.clear();
    }
  }
}

void CChromaticAberrationManager::UpdateTransition(const CStateManager& mgr, float dt) {
  if (mTransition.valid()) {
    mTransition->mElapsed += dt;
    if (mTransition->mElapsed >= mTransition->mDuration) {
      mCurrent = mTransition->mTo;
      mTransition.clear();
    } else {
      SAberration& from = mTransition->mFrom;
      SAberration& to = mTransition->mTo;
      from.mTime += dt;
      to.mTime += dt;
      from.mIntensity = IntensityById(mgr, from.mHint, from.mTime);
      to.mIntensity = IntensityById(mgr, to.mHint, to.mTime);
      const float t = mTransition->mElapsed / mTransition->mDuration;
      mCurrent.mIntensity = from.mIntensity + t * (to.mIntensity - from.mIntensity);
      mCurrent.mFadeStart = from.mFadeStart + t * (to.mFadeStart - from.mFadeStart);
      mCurrent.mFadeWidth = from.mFadeWidth + t * (to.mFadeWidth - from.mFadeWidth);
      mCurrent.mFadeMin = from.mFadeMin + t * (to.mFadeMin - from.mFadeMin);
      mCurrent.mEnabled = true;
    }
    return;
  }
  const CChromaticAberrationGOC* aberration = CChromaticAberrationGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(mHintManager.GetCurrentHintId()));
  if (aberration != nullptr) {
    mCurrent.mTime += dt;
    mCurrent.mEnabled = aberration->GetData().x61_;
    mCurrent.mIntensity = aberration->GetIntensity(mCurrent.mTime);
    mCurrent.mFadeStart = aberration->GetData().x4c_;
    mCurrent.mFadeWidth = aberration->GetData().x50_;
    mCurrent.mFadeMin = aberration->GetData().x54_;
  } else {
    mCurrent = SAberration();
  }
}

void CChromaticAberrationManager::UpdateAberration(const CStateManager& mgr) {
  if (mCurrent.mEnabled) {
    BuildNodeIfNecessary();
    mNode->SetActive(true);
    mNode->Params() = SChromaticAberrationParams(mCurrent.mIntensity, mCurrent.mFadeStart, mCurrent.mFadeWidth,
                                                 mCurrent.mFadeMin);
  } else if (mNode.get() != nullptr) {
    mNode->SetActive(false);
  }
}

HINT_MANAGER_REQUESTS(CChromaticAberrationManager, CChromaticAberrationGOC)

float CChromaticAberrationManager::GetIntensity(const CStateManager& mgr, const CChromaticAberrationGOC& hint,
                                                float time) const {
  return hint.GetIntensity(time);
}

void CChromaticAberrationManager::BuildNodeIfNecessary() {
  if (mNode.get() == nullptr) {
    mNode.reset(CChromaticAberrationContextSceneNodeProxy::Build(
        mScene, true, 14, CChromaticAberrationContextSceneNodeCreateData("Chromatic Aberration Node")));
  }
}

float CChromaticAberrationManager::GetIntensity(const CStateManager& mgr, TUniqueId hint, float time) const {
  return IntensityById(mgr, hint, time);
}

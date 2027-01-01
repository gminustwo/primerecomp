#include "MetroidPrime/CBloomEffectManager.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CBloomEffectGOC.hpp"
#include "MetroidPrime/Components/CBloomEffectHintGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/Typedefs/BloomEffectInterpolation/CBloomEffectInterpolation_Time.hpp"

static const uint skBloomEffectType = 0x7dcaf170;

// What AccumulateBloomData is given.
struct SBloomAccumulation {
  SBloomData* mBloom;
  const CStateManager* mMgr;
};

// Kept whole, as in the game, so that it can be compared on its own.
[[gnu::noinline, gnu::used]] static void AddBloom(SBloomData& bloom, const CBloomEffectGOC& effect) {
  const float weight = effect.GetWeight();
  if (weight < 1.1920929e-7f) {
    return;
  }
  const SLdrBloomEffect& data = effect.GetData();
  bloom.mThreshold += weight * data.x30_;
  for (int i = 0; i < 5; ++i) {
    bloom.mColors[i] = CColor4f::Add(bloom.mColors[i], CColor4f::Scale(data.x8_[i], weight));
  }
}

CBloomEffectManager::CBloomEffectManager(const rstl::ncrc_ptr< CSceneProxy >& scene) : mVisorEffectScale(1.f) {
  mNode.reset(CBloomContextSceneNodeProxy::Build(scene, "BloomEffectMgr Bloom Node", false, 1));
}

CBloomEffectManager::~CBloomEffectManager() {}

void CBloomEffectManager::Update(CStateManager& mgr, float dt) {
  mHintManager.Update(mgr, dt, CAreaPrioritizedGameHintManager::THintChangedCallback(
                                   this, &CBloomEffectManager::OnHintChangedCallback));
  UpdateTransition(mgr, dt);
  UpdateBloomEffect(mgr);
}

void CBloomEffectManager::OnHintChangedCallback(CStateManager& mgr, const IGameHintGOC* hint,
                                                const IGameHintGOC* oldHint,
                                                CAreaPrioritizedGameHintManager::EChangeType change) {
  const CBloomEffectHintGOC* newBloomHint = CBloomEffectHintGOC::CastToConstPtr(hint);
  const CBloomEffectHintGOC* oldBloomHint = CBloomEffectHintGOC::CastToConstPtr(oldHint);
  CBloomEffectGOC* newBloom = BloomEffectFromHint(mgr, newBloomHint);
  CBloomEffectGOC* oldBloom = BloomEffectFromHint(mgr, oldBloomHint);
  if (newBloom != nullptr && oldBloom == nullptr) {
    newBloom->SetWeight(1.f);
  } else if (newBloom != nullptr && oldBloom != nullptr) {
    const SLdrBloomEffectHint& data = newBloomHint->GetData();
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties =
        change == CAreaPrioritizedGameHintManager::kCT_Begin ? data.x10_ : data.x20_;
    const rstl::auto_ptr< IBloomEffectInterpolation > interpolation = IBloomEffectInterpolation::BuildFromScriptData(
        reinterpret_cast< const rstl::rc_ptr< SLdrIBloomEffectInterpolation >& >(properties));
    if (interpolation.get() != nullptr &&
        interpolation->GetTypedefInterfaceType() == ETypedefInterfaceType(0xf1be1936)) {
      const float duration = static_cast< const CBloomEffectInterpolation_Time* >(interpolation.get())->GetDuration();
      if (!(duration <= 0.f)) {
        mTransitions.AddTransition(newBloom->GetUniqueId(), oldBloom->GetUniqueId(), duration);
        return;
      }
    }
    newBloom->SetWeight(1.f);
  }
}

void CBloomEffectManager::UpdateTransition(CStateManager& mgr, float dt) {
  mTransitions.EnumerateActiveTransitions(CTransitionTree::TTransitionCallback(&ClearBloomEffectWeight), &mgr);
  mTransitions.Update(dt, &AccumulateBloomEffectWeight, &mgr);
}

void CBloomEffectManager::UpdateBloomEffect(const CStateManager& mgr) {
  SBloomData bloom(CColor4f(0.f, 0.f, 0.f, 1.f));
  if (mTransitions.HasActiveTransition()) {
    SBloomAccumulation accumulation = {&bloom, &mgr};
    mTransitions.EnumerateActiveTransitions(
        CTransitionTree::TTransitionCallback(this, &CBloomEffectManager::AccumulateBloomData), &accumulation);
    mNode->SetActive(true);
  } else if (mHintManager.GetCurrentHintId() != kInvalidUniqueId) {
    const CBloomEffectHintGOC* hint =
        CBloomEffectHintGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mHintManager.GetCurrentHintId()));
    if (const CBloomEffectGOC* effect = GetBloomEffectFromHint(mgr, hint)) {
      mNode->SetActive(true);
      AddBloom(bloom, *effect);
    }
  } else {
    mNode->SetActive(false);
  }
  if (mNode->IsActive()) {
    const float threshold = mVisorEffectScale * bloom.mThreshold;
    bloom.mThreshold = threshold <= 0.f ? 0.f : threshold;
    mNode->BloomData() = bloom;
  }
}

HINT_MANAGER_REQUESTS(CBloomEffectManager, CBloomEffectHintGOC)

CBloomEffectGOC* CBloomEffectManager::BloomEffectFromHint(CStateManager& mgr, const CBloomEffectHintGOC* hint) {
  return hint != nullptr ? FindComponent< CBloomEffectGOC >(mgr, *hint->EntityGOC(), skBloomEffectType) : nullptr;
}

const CBloomEffectGOC* CBloomEffectManager::GetBloomEffectFromHint(const CStateManager& mgr,
                                                                   const CBloomEffectHintGOC* hint) const {
  return hint != nullptr ? FindComponent< CBloomEffectGOC >(mgr, *hint->EntityGOC(), skBloomEffectType) : nullptr;
}

void CBloomEffectManager::ClearBloomEffectWeight(const STransition& transition, void* user) {
  CStateManager& mgr = *static_cast< CStateManager* >(user);
  const TUniqueId to = transition.mTo;
  if (CBloomEffectGOC* effect = CBloomEffectGOC::CastToPtr(mgr.ObjectManager().ComponentById(transition.mFrom))) {
    effect->SetWeight(0.f);
  }
  if (CBloomEffectGOC* effect = CBloomEffectGOC::CastToPtr(mgr.ObjectManager().ComponentById(to))) {
    effect->SetWeight(0.f);
  }
}

void CBloomEffectManager::AccumulateBloomEffectWeight(TUniqueId id, float weight, void* user) {
  CStateManager& mgr = *static_cast< CStateManager* >(user);
  if (CBloomEffectGOC* effect = CBloomEffectGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
    effect->SetWeight(effect->GetWeight() + weight);
  }
}

void CBloomEffectManager::AccumulateBloomData(const STransition& transition, void* user) {
  const SBloomAccumulation& accumulation = *static_cast< const SBloomAccumulation* >(user);
  SBloomData& bloom = *accumulation.mBloom;
  const CStateManager& mgr = *accumulation.mMgr;
  const TUniqueId to = transition.mTo;
  if (const CBloomEffectGOC* effect =
          CBloomEffectGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(transition.mFrom))) {
    AddBloom(bloom, *effect);
  }
  if (const CBloomEffectGOC* effect = CBloomEffectGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(to))) {
    AddBloom(bloom, *effect);
  }
}

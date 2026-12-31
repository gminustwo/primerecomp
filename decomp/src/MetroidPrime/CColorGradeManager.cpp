#include "MetroidPrime/CColorGradeManager.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CColorGradeGOC.hpp"
#include "MetroidPrime/Components/CColorGradeHintGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"

static const uint skColorGradeType = 0x6b091e44;

CColorGradeManager::CColorGradeManager() {}

CColorGradeManager::~CColorGradeManager() {}

void CColorGradeManager::Update(CStateManager& mgr, float dt) {
  mHintManager.Update(mgr, dt, CAreaPrioritizedGameHintManager::THintChangedCallback(
                                   this, &CColorGradeManager::OnHintChangedCallback));
  UpdateTransition(mgr, dt);
}

void CColorGradeManager::OnHintChangedCallback(CStateManager& mgr, const IGameHintGOC* hint,
                                               const IGameHintGOC* oldHint,
                                               CAreaPrioritizedGameHintManager::EChangeType change) {
  const CColorGradeHintGOC* newGradeHint = CColorGradeHintGOC::CastToConstPtr(hint);
  const CColorGradeHintGOC* oldGradeHint = CColorGradeHintGOC::CastToConstPtr(oldHint);
  CColorGradeGOC* newGrade = ColorGradeFromHint(mgr, newGradeHint);
  CColorGradeGOC* oldGrade = ColorGradeFromHint(mgr, oldGradeHint);
  if (newGrade == nullptr) {
    return;
  }
  if (oldGrade != nullptr) {
    const float duration = change == CAreaPrioritizedGameHintManager::kCT_Begin ? newGradeHint->GetData().xc_
                                                                                : oldGradeHint->GetData().x10_;
    if (!(duration <= 0.f)) {
      mTransitions.AddTransition(newGrade->GetUniqueId(), oldGrade->GetUniqueId(), duration);
      return;
    }
  }
  if (CColorGradeContextSceneNodeProxy* proxy = newGrade->ColorGradeProxy()) {
    proxy->SetInfluenceWeight(1.f);
  }
}

void CColorGradeManager::UpdateTransition(CStateManager& mgr, float dt) {
  mTransitions.EnumerateActiveTransitions(CTransitionTree::TTransitionCallback(&ClearColorGradeWeight), &mgr);
  mTransitions.Update(dt, &AccumulateColorGradeWeight, &mgr);
}

static inline CColorGradeContextSceneNodeProxy* ProxyById(CStateManager& mgr, TUniqueId id) {
  CColorGradeGOC* grade = CColorGradeGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
  return grade != nullptr ? grade->ColorGradeProxy() : nullptr;
}

void CColorGradeManager::ClearColorGradeWeight(const STransition& transition, void* user) {
  CStateManager& mgr = *static_cast< CStateManager* >(user);
  const TUniqueId to = transition.mTo;
  if (CColorGradeContextSceneNodeProxy* proxy = ProxyById(mgr, transition.mFrom)) {
    proxy->SetInfluenceWeight(0.f);
  }
  if (CColorGradeContextSceneNodeProxy* proxy = ProxyById(mgr, to)) {
    proxy->SetInfluenceWeight(0.f);
  }
}

void CColorGradeManager::AccumulateColorGradeWeight(TUniqueId id, float weight, void* user) {
  if (CColorGradeContextSceneNodeProxy* proxy = ProxyById(*static_cast< CStateManager* >(user), id)) {
    proxy->SetInfluenceWeight(proxy->GetInfluenceWeight() + weight);
  }
}

CColorGradeGOC* CColorGradeManager::ColorGradeFromHint(CStateManager& mgr, const CColorGradeHintGOC* hint) {
  return hint != nullptr ? FindComponent< CColorGradeGOC >(mgr, *hint->EntityGOC(), skColorGradeType) : nullptr;
}

const CColorGradeGOC* CColorGradeManager::GetColorGradeFromHint(const CStateManager& mgr,
                                                                const CColorGradeHintGOC* hint) const {
  return hint != nullptr ? FindComponent< CColorGradeGOC >(mgr, *hint->EntityGOC(), skColorGradeType) : nullptr;
}

HINT_MANAGER_REQUESTS(CColorGradeManager, CColorGradeHintGOC)

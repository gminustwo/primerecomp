#include "MetroidPrime/CAreaPrioritizedGameHintManager.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/IGameHintGOC.hpp"

CAreaPrioritizedGameHintManager::CAreaPrioritizedGameHintManager()
: mHintManagers(), mCurrentHintId(kInvalidUniqueId) {}

CAreaPrioritizedGameHintManager::~CAreaPrioritizedGameHintManager() {}

void CAreaPrioritizedGameHintManager::Update(CStateManager& mgr, float dt,
                                             const THintChangedCallback& callback) {
  for (ulong i = 0; i < mHintManagers.size(); ++i) {
    mHintManagers[i].UpdateHints(dt, mgr);
  }

  // The nearest one around the player
  TUniqueId id = kInvalidUniqueId;
  const CGameArea* area = mgr.AreaManager()->GetCurrentArea().get();
  while (area != nullptr && id == kInvalidUniqueId) {
    id = mHintManagers[area->GetId().Value()].GetCurrentHintId();
    area = area->GetParentArea(mgr);
  }
  if (id == mCurrentHintId) {
    return;
  }

  IGameHintGOC* const before = IGameHintGOC::CastInterface(mgr.ObjectManager().ComponentById(mCurrentHintId));
  IGameHintGOC* const now = IGameHintGOC::CastInterface(mgr.ObjectManager().ComponentById(id));
  if (now != nullptr) {
    mCurrentHintId = now->GetUniqueId();
    now->NotifyHintActive(mgr);
  } else {
    mCurrentHintId = kInvalidUniqueId;
  }
  if (before != nullptr && before != now) {
    before->NotifyHintInactive(mgr);
  }

  if (callback) {
    EChangeType type = kCT_End;
    if (now != nullptr) {
      type = kCT_Begin;
      if (before != nullptr && !HintManager(*now).WasHintAddedThisFrame(now->GetUniqueId()) &&
          mgr.AreaManager()->IsOrParentOfComparisonAreaAssetId(now->EntityGOC()->GetAreaAssetId(),
                                                               before->EntityGOC()->GetAreaAssetId())) {
        type = kCT_End;
      }
    }
    callback(mgr, now, before, type);
  }
}

const CGameHintManager& CAreaPrioritizedGameHintManager::GetHintManager(const IGameHintGOC& hint) const {
  return mHintManagers[hint.EntityGOC()->GetAreaId().Value()];
}

void CAreaPrioritizedGameHintManager::AddHintRequest(CStateManager& mgr, const IGameHintGOC& hint,
                                                     TUniqueId sender) {
  HintManager(hint).AddScriptHint(hint.GetUniqueId(), sender, mgr);
}

CGameHintManager& CAreaPrioritizedGameHintManager::HintManager(const IGameHintGOC& hint) {
  return mHintManagers[hint.EntityGOC()->GetAreaId().Value()];
}

void CAreaPrioritizedGameHintManager::RemoveHintRequest(CStateManager& mgr, const IGameHintGOC& hint,
                                                        TUniqueId sender) {
  HintManager(hint).DeleteScriptHint(hint.GetUniqueId(), sender, mgr);
}

void CAreaPrioritizedGameHintManager::ReallyRemoveHint(CStateManager& mgr, const IGameHintGOC& hint,
                                                       TUniqueId sender) {
  HintManager(hint).ReallyRemoveScriptHint(hint.GetUniqueId(), mgr, sender);
}

TUniqueId CAreaPrioritizedGameHintManager::GetCurrentHintId() const { return mCurrentHintId; }

void CAreaPrioritizedGameHintManager::GetActiveHintIds(const CStateManager& mgr,
                                                       rstl::vector< TUniqueId >& ids) const {
  ids.clear();
  const TUniqueId id = kInvalidUniqueId; // never found: it goes through all of the areas
  const CGameArea* area = mgr.AreaManager()->GetCurrentArea().get();
  while (area != nullptr && id == kInvalidUniqueId) {
    rstl::vector< TUniqueId > found;
    mHintManagers[area->GetId().Value()].GetActiveHintIds(found);
    ids.insert_into(ids.end(), ulong(found.size()), found.begin());
    area = area->GetParentArea(mgr);
  }
}

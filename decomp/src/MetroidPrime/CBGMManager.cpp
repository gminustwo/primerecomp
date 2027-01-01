#include "MetroidPrime/CBGMManager.hpp"

#include "MetroidPrime/Components/CBGMHintGOC.hpp"

CBGMManager::CBGMManager() {}

CBGMManager::~CBGMManager() {}

void CBGMManager::Update(CStateManager& mgr, float dt) { mHintManager.UpdateHints(dt, mgr); }

void CBGMManager::AddBGMHintRequest(CStateManager& mgr, const CBGMHintGOC& hint, TUniqueId sender) {
  mHintManager.AddScriptHint(hint.GetUniqueId(), sender, mgr);
}

void CBGMManager::RemoveBGMHintRequest(CStateManager& mgr, const CBGMHintGOC& hint, TUniqueId sender) {
  mHintManager.DeleteScriptHint(hint.GetUniqueId(), sender, mgr);
}

void CBGMManager::ReallyRemoveBGMHint(CStateManager& mgr, const CBGMHintGOC& hint, TUniqueId sender) {
  mHintManager.ReallyRemoveScriptHint(hint.GetUniqueId(), mgr, sender);
}

TUniqueId CBGMManager::GetCurrentBGMHintId() const { return mHintManager.GetCurrentHintId(); }

void CBGMManager::StartBGM(CStateManager& mgr, CBGMHintGOC& hint, CBGMHintGOC* before) {
  hint.NotifyHintActive(mgr);
  if (before != nullptr && before != &hint) {
    before->NotifyHintInactive(mgr);
  }
}

void CBGMManager::EndBGM(CStateManager& mgr, CBGMHintGOC* hint) {
  if (hint != nullptr) {
    hint->NotifyHintInactive(mgr);
  }
}

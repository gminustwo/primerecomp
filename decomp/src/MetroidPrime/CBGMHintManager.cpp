#include "MetroidPrime/CBGMHintManager.hpp"

#include "MetroidPrime/CBGMManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CBGMHintGOC.hpp"

CBGMHintManager::CBGMHintManager() : CGameHintManager(rstl::string_l("BGMHintManager")) {}

CBGMHintManager::~CBGMHintManager() {}

bool CBGMHintManager::UseHint(const CGameHint* hint, CStateManager& mgr) {
  CBGMHintGOC* const before = CBGMHintGOC::CastToPtr(mgr.ObjectManager().ComponentById(mCurrentHintId));
  CBGMHintGOC* const now = CBGMHintGOC::CastToPtr(mgr.ObjectManager().ComponentById(hint->GetHintId()));
  if (now == nullptr || !CGameHintManager::UseHint(hint, mgr)) {
    return false;
  }
  mgr.GameData()->GetBGMManager()->StartBGM(mgr, *now, before);
  return true;
}

void CBGMHintManager::OnNoHintsLeft(CStateManager& mgr, IGameHintGOC* last) {
  CBGMHintGOC* const hint = CBGMHintGOC::CastToPtr(last);
  mgr.GameData()->GetBGMManager()->EndBGM(mgr, hint);
}

bool CBGMHintManager::CompareAndUseNewHint(const CGameHint* hint, CStateManager& mgr) {
  const bool different = mCurrentHintId != hint->GetHintId();
  if (different) {
    CBGMHintManager::UseHint(hint, mgr);
  }
  return different;
}

void CBGMHintManager::OnHintAdded(IGameHintGOC* hint, CStateManager& mgr) {
  if (CBGMHintGOC* const bgm = CBGMHintGOC::CastToPtr(hint)) {
    bgm->NotifyHintAdded(mgr);
  }
}

void CBGMHintManager::OnHintRemoved(IGameHintGOC* hint, CStateManager& mgr) {
  if (CBGMHintGOC* const bgm = CBGMHintGOC::CastToPtr(hint)) {
    bgm->NotifyHintRemoved(mgr);
  }
}

void CBGMHintManager::OnCurrentHintRemoved(IGameHintGOC* hint, CStateManager& mgr) {
  if (CBGMHintGOC* const bgm = CBGMHintGOC::CastToPtr(hint)) {
    bgm->NotifyHintRemoved(mgr);
  }
}

void CBGMHintManager::OnHintInvalidated(CStateManager&, TUniqueId) {}

void CBGMHintManager::GetActiveBGMHints(rstl::vector< TUniqueId >& ids) { GetActiveHintIds(ids); }

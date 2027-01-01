#include "MetroidPrime/CGameAreaInstanceState.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"

CGameAreaInstanceState::CGameAreaInstanceState(const TAreaId& area)
: mArea(area), mGrowableSoundManager(kInvalidUniqueId) {}

const TUniqueId& CGameAreaInstanceState::GetGrowableSoundManagerIdFromHierarchy(const CStateManager& mgr) const {
  if (mGrowableSoundManager != kInvalidUniqueId) {
    return mGrowableSoundManager;
  }
  if (const CGameAreaInstanceState* const parent = GetParentGameAreaInstanceState(mgr)) {
    return parent->GetGrowableSoundManagerIdFromHierarchy(mgr);
  }
  return kInvalidUniqueId;
}

const CGameAreaInstanceState* CGameAreaInstanceState::GetParentGameAreaInstanceState(const CStateManager& mgr) const {
  if (mArea == kInvalidAreaUniqueId) {
    return nullptr;
  }
  const CGameArea* const area = mgr.AreaManager()->GetArea(mArea).get();
  if (area == nullptr) {
    return nullptr;
  }
  const CGameArea* const parent = area->GetParentArea(mgr);
  return parent != nullptr ? &parent->GetInstanceState() : nullptr;
}

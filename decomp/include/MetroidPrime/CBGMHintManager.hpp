#pragma once

#include "MetroidPrime/CGameHintManager.hpp"
#include "types.h"

// Which hint's music plays.
class CBGMHintManager : public CGameHintManager {
public:
  CBGMHintManager();
  ~CBGMHintManager() override;
  bool UseHint(const CGameHint* hint, CStateManager& mgr) override;
  void OnNoHintsLeft(CStateManager& mgr, IGameHintGOC* last) override;
  bool CompareAndUseNewHint(const CGameHint* hint, CStateManager& mgr) override;
  void OnCurrentHintRemoved(IGameHintGOC* hint, CStateManager& mgr) override;
  void OnHintAdded(IGameHintGOC* hint, CStateManager& mgr) override;
  void OnHintRemoved(IGameHintGOC* hint, CStateManager& mgr) override;
  void OnHintInvalidated(CStateManager& mgr, TUniqueId id) override;
  void GetActiveBGMHints(rstl::vector< TUniqueId >& ids);
};
CHECK_SIZEOF(CBGMHintManager, 0x48);

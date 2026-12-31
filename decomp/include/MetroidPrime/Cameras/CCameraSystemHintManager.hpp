#pragma once

#include "MetroidPrime/CGameHintManager.hpp"
#include "types.h"

class CCameraSystemHintGOC;

// Which hint's camera system the game uses.
class CCameraSystemHintManager final : public CGameHintManager {
public:
  CCameraSystemHintManager(const rstl::string& name);
  ~CCameraSystemHintManager() override;
  bool UseHint(const CGameHint* hint, CStateManager& mgr) override;
  void OnNoHintsLeft(CStateManager& mgr, IGameHintGOC* last) override;
  bool CompareAndUseNewHint(const CGameHint* hint, CStateManager& mgr) override;
  void OnCurrentHintRemoved(IGameHintGOC* hint, CStateManager& mgr) override;
  void OnHintAdded(IGameHintGOC* hint, CStateManager& mgr) override;
  void OnHintRemoved(IGameHintGOC* hint, CStateManager& mgr) override;
  void OnHintInvalidated(CStateManager& mgr, TUniqueId id) override;

  const CCameraSystemHintGOC* GetCurrentCameraSystemHint(const CStateManager& mgr) const;
  void GetActiveCameraSystemHints(rstl::vector< TUniqueId >& ids) const;
};
CHECK_SIZEOF(CCameraSystemHintManager, 0x48);

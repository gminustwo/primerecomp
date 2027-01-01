#pragma once

#include "MetroidPrime/CGameHintManager.hpp"
#include "types.h"

class CCameraHintGOC;

// Which hint's camera the game uses.
class CCameraHintManager final : public CGameHintManager {
public:
  CCameraHintManager(const rstl::string& name);
  ~CCameraHintManager() override;
  bool UseHint(const CGameHint* hint, CStateManager& mgr) override;
  void OnNoHintsLeft(CStateManager& mgr, IGameHintGOC* last) override;
  bool CompareAndUseNewHint(const CGameHint* hint, CStateManager& mgr) override;
  void OnCurrentHintRemoved(IGameHintGOC* hint, CStateManager& mgr) override;
  void OnHintAdded(IGameHintGOC* hint, CStateManager& mgr) override;
  void OnHintRemoved(IGameHintGOC* hint, CStateManager& mgr) override;
  void OnHintInvalidated(CStateManager& mgr, TUniqueId id) override;

  bool GetOverridingCameraHintActive(const CStateManager& mgr) const;
  const CCameraHintGOC* GetCurrentCameraHint(const CStateManager& mgr) const;
  void GetActiveCameraHints(rstl::vector< TUniqueId >& ids) const;
};
CHECK_SIZEOF(CCameraHintManager, 0x48);

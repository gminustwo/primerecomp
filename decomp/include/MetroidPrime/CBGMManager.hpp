#pragma once

#include "MetroidPrime/CBGMHintManager.hpp"
#include "types.h"

class CBGMHintGOC;

// The background music.
class CBGMManager {
public:
  CBGMManager();
  ~CBGMManager();
  void Update(CStateManager& mgr, float dt);
  void AddBGMHintRequest(CStateManager& mgr, const CBGMHintGOC& hint, TUniqueId sender);
  void RemoveBGMHintRequest(CStateManager& mgr, const CBGMHintGOC& hint, TUniqueId sender);
  void ReallyRemoveBGMHint(CStateManager& mgr, const CBGMHintGOC& hint, TUniqueId sender);
  TUniqueId GetCurrentBGMHintId() const;
  void StartBGM(CStateManager& mgr, CBGMHintGOC& hint, CBGMHintGOC* before);
  void EndBGM(CStateManager& mgr, CBGMHintGOC* hint);

private:
  CBGMHintManager mHintManager;
};
CHECK_SIZEOF(CBGMManager, 0x48);

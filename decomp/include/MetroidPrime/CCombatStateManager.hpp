#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "types.h"

class CStateManager;

// Whether the player is in a fight, and since when. The fields' names are guesses.
class CCombatStateManager {
public:
  CCombatStateManager();

  void Update(const CStateManager& mgr, float dt);

  inline bool IsInCombat() const { return mInCombatArea || x1_ || !mEnemies.empty(); }
  inline void SetInCombatArea(bool inCombatArea) { mInCombatArea = inCombatArea; }
  inline const rstl::growable_reserved_vector< TUniqueId, 32 >& GetEnemies() const { return mEnemies; }

private:
  bool mInCombatArea;
  bool x1_;
  float mTimeSinceCombat;
  float mTimeInCombat;
  rstl::growable_reserved_vector< TUniqueId, 32 > mEnemies; // those that have the player as their target
};
CHECK_SIZEOF(CCombatStateManager, 0xb8);

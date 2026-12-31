#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "types.h"

class CStateManager;

// The names of the fields are guesses.
class CGameAreaInstanceState {
public:
  explicit CGameAreaInstanceState(const TAreaId& area);

  const TUniqueId& GetGrowableSoundManagerIdFromHierarchy(const CStateManager& mgr) const;

private:
  const CGameAreaInstanceState* GetParentGameAreaInstanceState(const CStateManager& mgr) const;

  TAreaId mArea;
  TUniqueId mGrowableSoundManager; // the parent's counts when there is none here
};
CHECK_SIZEOF(CGameAreaInstanceState, 8);

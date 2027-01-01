#pragma once

#include "Kyoto/CValueVersionId.hpp"

class CStateManager;

namespace NAIGeneratorSelector {
struct SSortByAIGeneratorSelectorPriority {
  SSortByAIGeneratorSelectorPriority(CStateManager& mgr);
  bool operator()(const TUniqueId& a, const TUniqueId& b) const;

  CStateManager* mMgr; // the name is a guess
};
} // namespace NAIGeneratorSelector

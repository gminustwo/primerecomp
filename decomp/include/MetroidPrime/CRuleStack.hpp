#pragma once

#include "rstl/deque.hpp"
#include "types.h"

class CGameObjectComponent;

// The rule sets in force on a component, by id. The first is the one it always has; the newest is at the front.
class CRuleStack {
public:
  CRuleStack(const CGameObjectComponent& owner);

  void Reset();
  void PushRuleset(uint id);
  // What takes over when the one that was on top goes: 0 when none is left. Nothing when another was on top.
  struct SPopped {
    uint mId;
    bool mValid;
  };
  SPopped TryPopRuleset(uint id);
  void SetBaseRuleset(uint id);

private:
  const CGameObjectComponent& mOwner;
  rstl::deque< uint > mRuleSets;
  bool mHasBase;
};
CHECK_SIZEOF(CRuleStack, 0x30);

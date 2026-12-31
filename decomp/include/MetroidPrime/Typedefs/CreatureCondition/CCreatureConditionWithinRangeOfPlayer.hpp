#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionWithinRangeOfPlayer.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

// The target, that is.
class CCreatureConditionWithinRangeOfPlayer : public ICreatureCondition {
public:
  CCreatureConditionWithinRangeOfPlayer(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionWithinRangeOfPlayer() override;

  TYPEDEF_CLASS(CreatureConditionWithinRangeOfPlayer);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionWithinRangeOfPlayer& GetData() const {
    return static_cast< const SLdrCreatureConditionWithinRangeOfPlayer& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionWithinRangeOfPlayer, 0x18);

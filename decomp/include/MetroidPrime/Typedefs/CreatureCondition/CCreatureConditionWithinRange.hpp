#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionWithinRange.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

// Of each other.
class CCreatureConditionWithinRange : public ICreatureCondition {
public:
  CCreatureConditionWithinRange(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionWithinRange() override;

  TYPEDEF_CLASS(CreatureConditionWithinRange);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionWithinRange& GetData() const {
    return static_cast< const SLdrCreatureConditionWithinRange& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionWithinRange, 0x18);

#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionWithinHeight.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

// Of each other: the target may be so much higher, or so much lower.
class CCreatureConditionWithinHeight : public ICreatureCondition {
public:
  CCreatureConditionWithinHeight(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionWithinHeight() override;

  TYPEDEF_CLASS(CreatureConditionWithinHeight);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionWithinHeight& GetData() const {
    return static_cast< const SLdrCreatureConditionWithinHeight& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionWithinHeight, 0x18);

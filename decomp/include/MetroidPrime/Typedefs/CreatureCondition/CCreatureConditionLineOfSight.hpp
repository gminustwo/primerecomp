#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionLineOfSight.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

// To the target, for long enough.
class CCreatureConditionLineOfSight : public ICreatureCondition {
public:
  CCreatureConditionLineOfSight(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionLineOfSight() override;

  TYPEDEF_CLASS(CreatureConditionLineOfSight);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionLineOfSight& GetData() const {
    return static_cast< const SLdrCreatureConditionLineOfSight& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionLineOfSight, 0x18);

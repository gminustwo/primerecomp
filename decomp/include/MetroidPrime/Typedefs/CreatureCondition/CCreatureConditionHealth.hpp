#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionHealth.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionHealth : public ICreatureCondition {
public:
  CCreatureConditionHealth(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionHealth() override;

  TYPEDEF_CLASS(CreatureConditionHealth);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionHealth& GetData() const {
    return static_cast< const SLdrCreatureConditionHealth& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionHealth, 0x18);

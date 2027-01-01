#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionAiming.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

// At the target for long enough.
class CCreatureConditionAiming : public ICreatureCondition {
public:
  CCreatureConditionAiming(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionAiming() override;

  TYPEDEF_CLASS(CreatureConditionAiming);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionAiming& GetData() const {
    return static_cast< const SLdrCreatureConditionAiming& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionAiming, 0x18);

#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionRecentlyDamagedTarget.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionRecentlyDamagedTarget : public ICreatureCondition {
public:
  CCreatureConditionRecentlyDamagedTarget(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionRecentlyDamagedTarget() override;

  TYPEDEF_CLASS(CreatureConditionRecentlyDamagedTarget);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionRecentlyDamagedTarget& GetData() const {
    return static_cast< const SLdrCreatureConditionRecentlyDamagedTarget& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionRecentlyDamagedTarget, 0x18);

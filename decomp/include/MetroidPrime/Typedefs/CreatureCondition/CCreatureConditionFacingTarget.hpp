#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionFacingTarget.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionFacingTarget : public ICreatureCondition {
public:
  CCreatureConditionFacingTarget(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionFacingTarget() override;

  TYPEDEF_CLASS(CreatureConditionFacingTarget);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionFacingTarget& GetData() const {
    return static_cast< const SLdrCreatureConditionFacingTarget& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionFacingTarget, 0x18);

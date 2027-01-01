#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionMovementContext.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionMovementContext : public ICreatureCondition {
public:
  CCreatureConditionMovementContext(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionMovementContext() override;

  TYPEDEF_CLASS(CreatureConditionMovementContext);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionMovementContext& GetData() const {
    return static_cast< const SLdrCreatureConditionMovementContext& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionMovementContext, 0x18);

#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionMoveDirection.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionMoveDirection : public ICreatureCondition {
public:
  CCreatureConditionMoveDirection(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionMoveDirection() override;

  TYPEDEF_CLASS(CreatureConditionMoveDirection);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionMoveDirection& GetData() const {
    return static_cast< const SLdrCreatureConditionMoveDirection& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionMoveDirection, 0x18);

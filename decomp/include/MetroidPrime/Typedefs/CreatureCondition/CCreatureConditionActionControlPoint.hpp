#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionActionControlPoint.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

// During an action with this tag.
class CCreatureConditionActionControlPoint : public ICreatureCondition {
public:
  CCreatureConditionActionControlPoint(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionActionControlPoint() override;

  TYPEDEF_CLASS(CreatureConditionActionControlPoint);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionActionControlPoint& GetData() const {
    return static_cast< const SLdrCreatureConditionActionControlPoint& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionActionControlPoint, 0x18);

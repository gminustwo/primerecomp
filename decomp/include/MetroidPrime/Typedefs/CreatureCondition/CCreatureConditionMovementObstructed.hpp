#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionMovementObstructed.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionMovementObstructed : public ICreatureCondition {
public:
  CCreatureConditionMovementObstructed(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionMovementObstructed() override;

  TYPEDEF_CLASS(CreatureConditionMovementObstructed);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;
};
CHECK_SIZEOF(CCreatureConditionMovementObstructed, 0x18);

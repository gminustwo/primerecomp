#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionTargetVelocity.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionTargetVelocity : public ICreatureCondition {
public:
  CCreatureConditionTargetVelocity(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionTargetVelocity() override;

  TYPEDEF_CLASS(CreatureConditionTargetVelocity);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

  bool IsApproachingCreature(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                             const CUseConditionTarget* target) const;
  bool IsRetreatingFromCreature(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                const CUseConditionTarget* target) const;

private:
  const SLdrCreatureConditionTargetVelocity& GetData() const {
    return static_cast< const SLdrCreatureConditionTargetVelocity& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionTargetVelocity, 0x18);

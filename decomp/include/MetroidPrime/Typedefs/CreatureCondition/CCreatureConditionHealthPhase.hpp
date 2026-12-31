#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionHealthPhase.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionHealthPhase : public ICreatureCondition {
public:
  CCreatureConditionHealthPhase(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionHealthPhase() override;

  TYPEDEF_CLASS(CreatureConditionHealthPhase);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionHealthPhase& GetData() const {
    return static_cast< const SLdrCreatureConditionHealthPhase& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionHealthPhase, 0x18);

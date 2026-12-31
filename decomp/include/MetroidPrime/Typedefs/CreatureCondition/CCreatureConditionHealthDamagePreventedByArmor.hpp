#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionHealthDamagePreventedByArmor.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionHealthDamagePreventedByArmor : public ICreatureCondition {
public:
  CCreatureConditionHealthDamagePreventedByArmor(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionHealthDamagePreventedByArmor() override;

  TYPEDEF_CLASS(CreatureConditionHealthDamagePreventedByArmor);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionHealthDamagePreventedByArmor& GetData() const {
    return static_cast< const SLdrCreatureConditionHealthDamagePreventedByArmor& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionHealthDamagePreventedByArmor, 0x18);

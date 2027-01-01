#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionTimeInCombat.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionTimeInCombat : public ICreatureCondition {
public:
  CCreatureConditionTimeInCombat(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionTimeInCombat() override;

  TYPEDEF_CLASS(CreatureConditionTimeInCombat);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionTimeInCombat& GetData() const {
    return static_cast< const SLdrCreatureConditionTimeInCombat& >(*mProperties);
  }

  float mTime;
};
CHECK_SIZEOF(CCreatureConditionTimeInCombat, 0x20);

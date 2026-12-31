#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionRecentlyAttacked.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionRecentlyAttacked : public ICreatureCondition {
public:
  CCreatureConditionRecentlyAttacked(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionRecentlyAttacked() override;

  TYPEDEF_CLASS(CreatureConditionRecentlyAttacked);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionRecentlyAttacked& GetData() const {
    return static_cast< const SLdrCreatureConditionRecentlyAttacked& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionRecentlyAttacked, 0x18);

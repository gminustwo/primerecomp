#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionRecentlySelectedAction.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionRecentlySelectedAction : public ICreatureCondition {
public:
  CCreatureConditionRecentlySelectedAction(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionRecentlySelectedAction() override;

  TYPEDEF_CLASS(CreatureConditionRecentlySelectedAction);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionRecentlySelectedAction& GetData() const {
    return static_cast< const SLdrCreatureConditionRecentlySelectedAction& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionRecentlySelectedAction, 0x18);

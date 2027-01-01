#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionOnScreen.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"

class CCreatureConditionOnScreen : public ICreatureCondition {
public:
  CCreatureConditionOnScreen(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureConditionOnScreen() override;

  TYPEDEF_CLASS(CreatureConditionOnScreen);

  void Initialize(CStateManager& mgr, CEntityGOC& entity) override;
  bool Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
              const CUseConditionTarget* target) const override;

private:
  const SLdrCreatureConditionOnScreen& GetData() const {
    return static_cast< const SLdrCreatureConditionOnScreen& >(*mProperties);
  }
};
CHECK_SIZEOF(CCreatureConditionOnScreen, 0x18);

#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionSelectorFirstUsable.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"

class CCreatureActionSelectorFirstUsable : public ICreatureActionSelector {
public:
  CCreatureActionSelectorFirstUsable(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureActionSelectorFirstUsable() override;

  TYPEDEF_CLASS(CreatureActionSelectorFirstUsable);

  ICreatureAction* TrySelectAction(CStateManager& mgr, const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions,
                                   uint candidates, const IConditionEvaluator& evaluator,
                                   const CUseConditionTarget& target) const override;
  ICreatureAction* TrySelectUsableAction(CStateManager& mgr,
                                         const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions,
                                         uint candidates, const IConditionEvaluator& evaluator,
                                         const CUseConditionTarget& target) const override;
  void Reset() override;
  void Update(float dt) override;
  void OnStartedAction() override;
  void OnEndedUsedAction() override;

private:
  const SLdrCreatureActionSelectorFirstUsable& GetData() const {
    return static_cast< const SLdrCreatureActionSelectorFirstUsable& >(*mProperties);
  }

  float mTimeSinceUsed;
};
CHECK_SIZEOF(CCreatureActionSelectorFirstUsable, 0x20);

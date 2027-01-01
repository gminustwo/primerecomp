#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionSelectorLeastRecentlyUsed.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"

class CCreatureActionSelectorLeastRecentlyUsed : public ICreatureActionSelector {
public:
  CCreatureActionSelectorLeastRecentlyUsed(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureActionSelectorLeastRecentlyUsed() override;

  TYPEDEF_CLASS(CreatureActionSelectorLeastRecentlyUsed);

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

  virtual ICreatureAction* TrySelectAction(CStateManager& mgr,
                                           const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& actions,
                                           uint candidates, const IConditionEvaluator& evaluator,
                                           const CUseConditionTarget& target, EConditionSet conditions) const;

private:
  const SLdrCreatureActionSelectorLeastRecentlyUsed& GetData() const {
    return static_cast< const SLdrCreatureActionSelectorLeastRecentlyUsed& >(*mProperties);
  }

  float mTimeSinceUsed;
};
CHECK_SIZEOF(CCreatureActionSelectorLeastRecentlyUsed, 0x20);

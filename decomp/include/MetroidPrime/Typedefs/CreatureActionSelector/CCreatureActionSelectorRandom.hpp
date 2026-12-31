#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionSelectorRandom.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "rstl/auto_ptr.hpp"

class ICreatureCondition;
struct SLdrCreatureActionSelectorRandomAction;

// The actions it has chances for by those, and any of the others when none of those comes up.
class CCreatureActionSelectorRandom : public ICreatureActionSelector {
public:
  CCreatureActionSelectorRandom(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureActionSelectorRandom() override;

  TYPEDEF_CLASS(CreatureActionSelectorRandom);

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
  const SLdrCreatureActionSelectorRandom& GetData() const {
    return static_cast< const SLdrCreatureActionSelectorRandom& >(*mProperties);
  }

  struct SActionChance {
    explicit SActionChance(const SLdrCreatureActionSelectorRandomAction& data);
    inline ~SActionChance() {} // so the game copies them, never moves them

    const SLdrCreatureActionSelectorRandomAction* mData;
    rstl::vector< rstl::auto_ptr< ICreatureCondition > > mConditions; // of its chances
  };

  rstl::vector< SActionChance > mActions;
  float mTimeSinceUsed;
};
CHECK_SIZEOF(CCreatureActionSelectorRandom, 0x30);

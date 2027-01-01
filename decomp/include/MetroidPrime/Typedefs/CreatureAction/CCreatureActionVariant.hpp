#pragma once

#include "MetroidPrime/CActionCommon.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionVariant.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"

// One of several, picked each time the action is attempted.
class CCreatureActionVariant : public ICreatureAction {
public:
  CCreatureActionVariant(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureActionVariant() override;

  TYPEDEF_CLASS(CreatureActionVariant);

  bool InitializeAction(CStateManager& mgr, CEntityGOC& entity) override;
  bool CanSelectAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                       const CUseConditionTarget& target) const override;
  bool CanUseAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                    const CUseConditionTarget& target) const override;
  bool CanCancelAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                       const CUseConditionTarget& target) const override;
  int GetActionAnimSet() const override;
  ETypedefInterfaceType GetType() const override;
  ELdrActionAnimationChannel GetAnimationChannel() const override;
  bool IsActionOver() const override;
  void Update(CStateManager& mgr, float dt) override;
  void Reset() override;
  void SetActionEnabled(bool enabled) override;
  bool IsActionEnabled() const override;
  ICreatureAction* TrySelectFollowUpAction(CStateManager& mgr, uint candidates, const IConditionEvaluator& evaluator,
                                           const CUseConditionTarget& target) const override;
  ICreatureActionSelector* FollowUpActionSelector() override;
  void OnAttemptedAction(CStateManager& mgr, const IConditionEvaluator& evaluator,
                         const CUseConditionTarget& target) override;
  void OnStartedAction(const CStateManager& mgr) override;
  void OnEndedUsedAction(const CStateManager& mgr) override;
  void OnEndedAction(const CStateManager& mgr) override;
  float GetTimeSinceAttemptedAction() const override;
  float GetTimeSinceStartedAction() const override;
  float GetTimeSinceEndedUsedAction() const override;
  float GetIdealDistance() const override;
  int GetPriority() const override;
  const SLdrCommonActionData& GetCommonActionData() const override;

  const rstl::ncrc_ptr< ICreatureAction >& GetCurrentActionVariant() const;
  rstl::ncrc_ptr< ICreatureAction >& CurrentActionVariant();

private:
  const SLdrCreatureActionVariant& GetData() const {
    return static_cast< const SLdrCreatureActionVariant& >(*mProperties);
  }

  CActionCommon mCommon;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mActions;
  rstl::auto_ptr< ICreatureActionSelector > mSelector;
  rstl::ncrc_ptr< ICreatureAction > mCurrentVariant;
};
CHECK_SIZEOF(CCreatureActionVariant, 0xa0);

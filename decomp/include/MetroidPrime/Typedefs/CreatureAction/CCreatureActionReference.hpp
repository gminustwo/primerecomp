#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionReference.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "rstl/ncrc_ptr.hpp"

// One of the actions that the creature itself has.
class CCreatureActionReference : public ICreatureAction {
public:
  CCreatureActionReference(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureActionReference() override;

  TYPEDEF_CLASS(CreatureActionReference);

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

  inline const rstl::ncrc_ptr< ICreatureAction >& GetAction() const { return mAction; } // the name is a guess

private:
  const SLdrCreatureActionReference& GetData() const {
    return static_cast< const SLdrCreatureActionReference& >(*mProperties);
  }

  rstl::ncrc_ptr< ICreatureAction > mAction;
};
CHECK_SIZEOF(CCreatureActionReference, 0x28);

#pragma once

#include "MetroidPrime/CActionCommon.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionPatternSequence.hpp"
#include "MetroidPrime/Typedefs/CreatureActionPattern/ICreatureActionPattern.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"

// In their order.
class CCreatureActionPatternSequence : public ICreatureActionPattern {
public:
  CCreatureActionPatternSequence(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureActionPatternSequence() override;

  TYPEDEF_CLASS(CreatureActionPatternSequence);

  bool InitializeAction(CStateManager& mgr, CEntityGOC& entity) override;
  bool CanSelectAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                       const CUseConditionTarget& target) const override;
  bool CanUseAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                    const CUseConditionTarget& target) const override;
  bool CanCancelAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                       const CUseConditionTarget& target) const override;
  int GetActionAnimSet() const override;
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
  rstl::ncrc_ptr< ICreatureAction > GetCurrentAction() const override;
  rstl::ncrc_ptr< ICreatureAction > CurrentAction() override;
  const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& GetActions() const override;
  void OnStartedActionInPattern(CStateManager& mgr) override;
  void OnEndedUsedActionInPattern(CStateManager& mgr) override;
  void OnEndedActionInPattern(CStateManager& mgr) override;
  void TrySelectActionInPattern(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                const CUseConditionTarget& target) override;
  void AdvanceToNextAction(CStateManager& mgr) override;
  bool IsPatternOver() const override;

private:
  const SLdrCreatureActionPatternSequence& GetData() const {
    return static_cast< const SLdrCreatureActionPatternSequence& >(*mProperties);
  }

  // The game inlines these; the names are guesses.
  inline rstl::ncrc_ptr< ICreatureAction > GetCurrent() const {
    return mCurrentAction >= 0 && mCurrentAction < mActions.size() ? mActions[mCurrentAction]
                                                                   : rstl::ncrc_ptr< ICreatureAction >();
  }
  inline bool IsCurrentActionDisabled() const { return GetCurrent() && !GetCurrent()->IsActionEnabled(); }
  inline void SkipDisabledActions() {
    while (IsCurrentActionDisabled()) {
      ++mCurrentAction;
    }
  }

  CActionCommon mCommon;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mActions;
  int mCurrentAction; // -1 for none
};
CHECK_SIZEOF(CCreatureActionPatternSequence, 0x88);

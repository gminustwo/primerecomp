#pragma once

#include "MetroidPrime/CActionCommon.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionPatternRoundRobin.hpp"
#include "MetroidPrime/Typedefs/CreatureActionPattern/ICreatureActionPattern.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"

// Each of them once, in the order that its selector picks them.
class CCreatureActionPatternRoundRobin : public ICreatureActionPattern {
public:
  CCreatureActionPatternRoundRobin(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreatureActionPatternRoundRobin() override;

  TYPEDEF_CLASS(CreatureActionPatternRoundRobin);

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

  // Which of the actions are left: the enabled ones.
  void ResetSelectableActionIndices();

private:
  const SLdrCreatureActionPatternRoundRobin& GetData() const {
    return static_cast< const SLdrCreatureActionPatternRoundRobin& >(*mProperties);
  }

  // The game inlines these; the names are guesses.
  inline rstl::ncrc_ptr< ICreatureAction > GetCurrent() const {
    return mCurrentAction >= 0 && mCurrentAction < mActions.size() ? mActions[mCurrentAction]
                                                                   : rstl::ncrc_ptr< ICreatureAction >();
  }
  inline bool IsOver() const { return mSelectableActions.empty() && mCurrentAction == -1; }
  inline void RemoveCurrentAction() {
    if (mCurrentAction < 0) {
      return;
    }
    const rstl::vector< int >::iterator it =
        rstl::find(mSelectableActions.begin(), mSelectableActions.end(), mCurrentAction);
    if (it != mSelectableActions.end()) {
      mSelectableActions.erase(it);
      mCurrentAction = -1;
    }
  }

  CActionCommon mCommon;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mActions;
  rstl::auto_ptr< ICreatureActionSelector > mSelector;
  rstl::vector< int > mSelectableActions;
  int mCurrentAction; // -1 for none
};
CHECK_SIZEOF(CCreatureActionPatternRoundRobin, 0xa8);

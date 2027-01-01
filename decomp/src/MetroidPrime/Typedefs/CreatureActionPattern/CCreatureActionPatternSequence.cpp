#include "MetroidPrime/Typedefs/CreatureActionPattern/CCreatureActionPatternSequence.hpp"

#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"

CCreatureActionPatternSequence::CCreatureActionPatternSequence(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureActionPattern(properties), mCommon(GetData().mCommonActionData), mCurrentAction(-1) {
  NCreatureAction::BuildActionList(GetData().mActions, mActions);
}

CCreatureActionPatternSequence::~CCreatureActionPatternSequence() {}

TYPEDEF_CLASS_SOURCE(CreatureActionPatternSequence, 0xffe7889a)
TYPEDEF_CLASS_BUILDS(CreatureActionPatternSequence, CreatureAction)
TYPEDEF_CLASS_BUILDS(CreatureActionPatternSequence, CreatureActionPattern)

bool CCreatureActionPatternSequence::InitializeAction(CStateManager& mgr, CEntityGOC& entity) {
  mCommon.Initialize(mgr, entity);
  NCreatureAction::InitializeActionList(mgr, entity, mActions);
  return !mActions.empty();
}

bool CCreatureActionPatternSequence::CanSelectAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                     const CUseConditionTarget& target) const {
  return mCommon.CanSelectAction(mgr, *this, evaluator, target);
}

bool CCreatureActionPatternSequence::CanUseAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                  const CUseConditionTarget& target) const {
  return mCommon.CanUseAction(mgr, *this, evaluator, target);
}

bool CCreatureActionPatternSequence::CanCancelAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                     const CUseConditionTarget& target) const {
  return mCommon.CanCancelAction(mgr, *this, evaluator, target);
}

int CCreatureActionPatternSequence::GetActionAnimSet() const {
  const rstl::ncrc_ptr< ICreatureAction > action = GetCurrent();
  return action ? action->GetActionAnimSet() : 0;
}

ELdrActionAnimationChannel CCreatureActionPatternSequence::GetAnimationChannel() const {
  const rstl::ncrc_ptr< ICreatureAction > action = GetCurrent();
  return action ? action->GetAnimationChannel() : ELdrActionAnimationChannel(0);
}

bool CCreatureActionPatternSequence::IsActionOver() const { return mCurrentAction >= mActions.size(); }

void CCreatureActionPatternSequence::Update(CStateManager& mgr, float dt) {
  mCommon.Update(dt);
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    action->Update(mgr, dt);
  }
}

void CCreatureActionPatternSequence::Reset() {
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    action->Reset();
  }
  mCommon.Reset();
  mCurrentAction = -1;
}

void CCreatureActionPatternSequence::SetActionEnabled(bool enabled) { mCommon.SetEnabled(enabled); }

bool CCreatureActionPatternSequence::IsActionEnabled() const { return mCommon.IsEnabled(); }

ICreatureAction* CCreatureActionPatternSequence::TrySelectFollowUpAction(CStateManager& mgr, uint candidates,
                                                                         const IConditionEvaluator& evaluator,
                                                                         const CUseConditionTarget& target) const {
  const rstl::ncrc_ptr< ICreatureAction > action = GetCurrent();
  return action ? action->TrySelectFollowUpAction(mgr, candidates, evaluator, target) : nullptr;
}

ICreatureActionSelector* CCreatureActionPatternSequence::FollowUpActionSelector() {
  const rstl::ncrc_ptr< ICreatureAction > action = GetCurrent();
  return action ? action->FollowUpActionSelector() : nullptr;
}

void CCreatureActionPatternSequence::OnAttemptedAction(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                       const CUseConditionTarget& target) {
  mCommon.OnAttemptedAction(mgr);
}

void CCreatureActionPatternSequence::OnStartedAction(const CStateManager& mgr) {
  mCommon.OnStartedAction(mgr);
  mCurrentAction = 0;
  SkipDisabledActions();
}

void CCreatureActionPatternSequence::OnEndedUsedAction(const CStateManager& mgr) { mCommon.OnEndedUsedAction(mgr); }

void CCreatureActionPatternSequence::OnEndedAction(const CStateManager& mgr) {}

float CCreatureActionPatternSequence::GetTimeSinceAttemptedAction() const { return mCommon.GetTimeSinceAttempted(); }

float CCreatureActionPatternSequence::GetTimeSinceStartedAction() const { return mCommon.GetTimeSinceStarted(); }

float CCreatureActionPatternSequence::GetTimeSinceEndedUsedAction() const { return mCommon.GetTimeSinceEndedUsed(); }

float CCreatureActionPatternSequence::GetIdealDistance() const { return mCommon.GetData().mIdealDistance; }

int CCreatureActionPatternSequence::GetPriority() const { return mCommon.GetData().mPriority; }

const SLdrCommonActionData& CCreatureActionPatternSequence::GetCommonActionData() const {
  return GetData().mCommonActionData;
}

rstl::ncrc_ptr< ICreatureAction > CCreatureActionPatternSequence::GetCurrentAction() const { return GetCurrent(); }

rstl::ncrc_ptr< ICreatureAction > CCreatureActionPatternSequence::CurrentAction() { return GetCurrent(); }

const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& CCreatureActionPatternSequence::GetActions() const {
  return mActions;
}

void CCreatureActionPatternSequence::OnStartedActionInPattern(CStateManager& mgr) {}

void CCreatureActionPatternSequence::OnEndedUsedActionInPattern(CStateManager& mgr) {}

void CCreatureActionPatternSequence::OnEndedActionInPattern(CStateManager& mgr) {
  CCreatureActionPatternSequence::AdvanceToNextAction(mgr);
}

void CCreatureActionPatternSequence::TrySelectActionInPattern(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                              const CUseConditionTarget& target) {
  SkipDisabledActions();
}

void CCreatureActionPatternSequence::AdvanceToNextAction(CStateManager& mgr) {
  if (mCurrentAction >= mActions.size()) {
    return;
  }
  ++mCurrentAction;
  while (mCurrentAction < mActions.size() && IsCurrentActionDisabled()) {
    ++mCurrentAction;
  }
}

bool CCreatureActionPatternSequence::IsPatternOver() const { return mCurrentAction >= mActions.size(); }

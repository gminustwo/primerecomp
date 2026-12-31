#include "MetroidPrime/Typedefs/CreatureActionPattern/CCreatureActionPatternRoundRobin.hpp"

#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"

CCreatureActionPatternRoundRobin::CCreatureActionPatternRoundRobin(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureActionPattern(properties)
, mCommon(GetData().mCommonActionData)
, mSelector(ICreatureActionSelector::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICreatureActionSelector >& >(GetData().mSelector)))
, mCurrentAction(-1) {
  NCreatureAction::BuildActionList(GetData().mActions, mActions);
  mSelectableActions.reserve(GetData().mActions.size());
}

CCreatureActionPatternRoundRobin::~CCreatureActionPatternRoundRobin() {}

TYPEDEF_CLASS_SOURCE(CreatureActionPatternRoundRobin, 0xa74dc8d0)
TYPEDEF_CLASS_BUILDS(CreatureActionPatternRoundRobin, CreatureAction)
TYPEDEF_CLASS_BUILDS(CreatureActionPatternRoundRobin, CreatureActionPattern)

bool CCreatureActionPatternRoundRobin::InitializeAction(CStateManager& mgr, CEntityGOC& entity) {
  mCommon.Initialize(mgr, entity);
  NCreatureAction::InitializeActionList(mgr, entity, mActions);
  return !mActions.empty();
}

bool CCreatureActionPatternRoundRobin::CanSelectAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                       const CUseConditionTarget& target) const {
  return mCommon.CanSelectAction(mgr, *this, evaluator, target);
}

bool CCreatureActionPatternRoundRobin::CanUseAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                    const CUseConditionTarget& target) const {
  return mCommon.CanUseAction(mgr, *this, evaluator, target);
}

bool CCreatureActionPatternRoundRobin::CanCancelAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                       const CUseConditionTarget& target) const {
  return mCommon.CanCancelAction(mgr, *this, evaluator, target);
}

int CCreatureActionPatternRoundRobin::GetActionAnimSet() const {
  const rstl::ncrc_ptr< ICreatureAction > action = GetCurrent();
  return action ? action->GetActionAnimSet() : 0;
}

ELdrActionAnimationChannel CCreatureActionPatternRoundRobin::GetAnimationChannel() const {
  const rstl::ncrc_ptr< ICreatureAction > action = GetCurrent();
  return action ? action->GetAnimationChannel() : ELdrActionAnimationChannel(0);
}

bool CCreatureActionPatternRoundRobin::IsActionOver() const {
  return mSelectableActions.empty() && mCurrentAction == -1;
}

void CCreatureActionPatternRoundRobin::Update(CStateManager& mgr, float dt) {
  mCommon.Update(dt);
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    action->Update(mgr, dt);
  }
  if (mSelector.get()) {
    mSelector->Update(dt);
  }
}

void CCreatureActionPatternRoundRobin::Reset() {
  mCommon.Reset();
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    action->Reset();
  }
  if (mSelector.get()) {
    mSelector->Reset();
  }
  ResetSelectableActionIndices();
}

void CCreatureActionPatternRoundRobin::SetActionEnabled(bool enabled) { mCommon.SetEnabled(enabled); }

bool CCreatureActionPatternRoundRobin::IsActionEnabled() const { return mCommon.IsEnabled(); }

ICreatureAction* CCreatureActionPatternRoundRobin::TrySelectFollowUpAction(CStateManager& mgr, uint candidates,
                                                                           const IConditionEvaluator& evaluator,
                                                                           const CUseConditionTarget& target) const {
  const rstl::ncrc_ptr< ICreatureAction > action = GetCurrent();
  return action ? action->TrySelectFollowUpAction(mgr, candidates, evaluator, target) : nullptr;
}

ICreatureActionSelector* CCreatureActionPatternRoundRobin::FollowUpActionSelector() {
  const rstl::ncrc_ptr< ICreatureAction > action = GetCurrent();
  return action ? action->FollowUpActionSelector() : nullptr;
}

void CCreatureActionPatternRoundRobin::OnAttemptedAction(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                         const CUseConditionTarget& target) {
  mCommon.OnAttemptedAction(mgr);
}

void CCreatureActionPatternRoundRobin::OnStartedAction(const CStateManager& mgr) {
  mCommon.OnStartedAction(mgr);
  ResetSelectableActionIndices();
  mCurrentAction = -1;
}

void CCreatureActionPatternRoundRobin::OnEndedUsedAction(const CStateManager& mgr) { mCommon.OnEndedUsedAction(mgr); }

void CCreatureActionPatternRoundRobin::OnEndedAction(const CStateManager& mgr) {}

float CCreatureActionPatternRoundRobin::GetTimeSinceAttemptedAction() const { return mCommon.GetTimeSinceAttempted(); }

float CCreatureActionPatternRoundRobin::GetTimeSinceStartedAction() const { return mCommon.GetTimeSinceStarted(); }

float CCreatureActionPatternRoundRobin::GetTimeSinceEndedUsedAction() const { return mCommon.GetTimeSinceEndedUsed(); }

float CCreatureActionPatternRoundRobin::GetIdealDistance() const { return mCommon.GetData().mIdealDistance; }

int CCreatureActionPatternRoundRobin::GetPriority() const { return mCommon.GetData().mPriority; }

const SLdrCommonActionData& CCreatureActionPatternRoundRobin::GetCommonActionData() const {
  return GetData().mCommonActionData;
}

rstl::ncrc_ptr< ICreatureAction > CCreatureActionPatternRoundRobin::GetCurrentAction() const { return GetCurrent(); }

rstl::ncrc_ptr< ICreatureAction > CCreatureActionPatternRoundRobin::CurrentAction() { return GetCurrent(); }

const rstl::vector< rstl::ncrc_ptr< ICreatureAction > >& CCreatureActionPatternRoundRobin::GetActions() const {
  return mActions;
}

void CCreatureActionPatternRoundRobin::OnStartedActionInPattern(CStateManager& mgr) {
  if (mSelector.get()) {
    mSelector->OnStartedAction();
  }
}

void CCreatureActionPatternRoundRobin::OnEndedUsedActionInPattern(CStateManager& mgr) {
  if (mSelector.get()) {
    mSelector->OnEndedUsedAction();
  }
}

void CCreatureActionPatternRoundRobin::OnEndedActionInPattern(CStateManager& mgr) { RemoveCurrentAction(); }

void CCreatureActionPatternRoundRobin::TrySelectActionInPattern(CStateManager& mgr,
                                                                const IConditionEvaluator& evaluator,
                                                                const CUseConditionTarget& target) {
  mCurrentAction = -1;
  if (mSelector.get()) {
    uint candidates = 0;
    for (int index : mSelectableActions) {
      if (index < 0 || index >= mActions.size()) {
        continue;
      }
      const rstl::ncrc_ptr< ICreatureAction > action = mActions[index];
      if (action && action->IsActionEnabled()) {
        candidates |= 1u << index;
      }
    }
    const ICreatureAction* selected = mSelector->TrySelectUsableAction(mgr, mActions, candidates, evaluator, target);
    if (!selected) {
      return;
    }
    for (int i = 0; i < mActions.size(); ++i) {
      if (mActions[i].get() == selected) {
        mCurrentAction = i;
        return;
      }
    }
  } else {
    for (int index : mSelectableActions) {
      if (index < 0 || index >= mActions.size()) {
        continue;
      }
      const rstl::ncrc_ptr< ICreatureAction > action = mActions[index];
      if (action && action->IsActionEnabled() && action->CanUseAction(mgr, evaluator, target)) {
        mCurrentAction = index;
        return;
      }
    }
  }
}

void CCreatureActionPatternRoundRobin::AdvanceToNextAction(CStateManager& mgr) {
  if (!IsOver()) {
    RemoveCurrentAction();
  }
}

bool CCreatureActionPatternRoundRobin::IsPatternOver() const {
  return mSelectableActions.empty() && mCurrentAction == -1;
}

void CCreatureActionPatternRoundRobin::ResetSelectableActionIndices() {
  mSelectableActions.clear();
  const int count = mSelectableActions.capacity() <= mActions.size() ? mSelectableActions.capacity() : mActions.size();
  for (int i = 0; i < count; ++i) {
    const rstl::ncrc_ptr< ICreatureAction > action = mActions[i];
    if (action && action->IsActionEnabled()) {
      mSelectableActions.push_back(i);
    }
  }
}

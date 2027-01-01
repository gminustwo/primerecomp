#include "MetroidPrime/Typedefs/CreatureAction/CCreatureActionVariant.hpp"

#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"

CCreatureActionVariant::CCreatureActionVariant(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureAction(properties)
, mCommon(GetData().mCommonActionData)
, mSelector(ICreatureActionSelector::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICreatureActionSelector >& >(GetData().mSelector))) {
  NCreatureAction::BuildActionList(GetData().mActions, mActions);
}

CCreatureActionVariant::~CCreatureActionVariant() {}

TYPEDEF_CLASS_SOURCE(CreatureActionVariant, 0x3ff09494)
TYPEDEF_CLASS_BUILDS(CreatureActionVariant, CreatureAction)

bool CCreatureActionVariant::InitializeAction(CStateManager& mgr, CEntityGOC& entity) {
  mCommon.Initialize(mgr, entity);
  NCreatureAction::InitializeActionList(mgr, entity, mActions);
  return !mActions.empty() && mSelector.get();
}

bool CCreatureActionVariant::CanSelectAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                             const CUseConditionTarget& target) const {
  if (!mCommon.CanSelectAction(mgr, *this, evaluator, target)) {
    return false;
  }
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    if (action->CanSelectAction(mgr, evaluator, target)) {
      return true;
    }
  }
  return false;
}

bool CCreatureActionVariant::CanUseAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                          const CUseConditionTarget& target) const {
  if (!mCommon.CanUseAction(mgr, *this, evaluator, target)) {
    return false;
  }
  if (mCurrentVariant) {
    return mCurrentVariant->CanUseAction(mgr, evaluator, target);
  }
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    if (action->CanUseAction(mgr, evaluator, target)) {
      return true;
    }
  }
  return false;
}

bool CCreatureActionVariant::CanCancelAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                             const CUseConditionTarget& target) const {
  return mCommon.CanCancelAction(mgr, *this, evaluator, target) && mCurrentVariant &&
         mCurrentVariant->CanCancelAction(mgr, evaluator, target);
}

int CCreatureActionVariant::GetActionAnimSet() const {
  return mCurrentVariant ? mCurrentVariant->GetActionAnimSet() : -1;
}

ETypedefInterfaceType CCreatureActionVariant::GetType() const {
  return mCurrentVariant ? mCurrentVariant->GetType() : CCreatureActionVariant::GetTypedefInterfaceType();
}

ELdrActionAnimationChannel CCreatureActionVariant::GetAnimationChannel() const {
  return mCurrentVariant ? mCurrentVariant->GetAnimationChannel() : ELdrActionAnimationChannel(0);
}

bool CCreatureActionVariant::IsActionOver() const { return mCurrentVariant ? mCurrentVariant->IsActionOver() : true; }

void CCreatureActionVariant::Update(CStateManager& mgr, float dt) {
  mCommon.Update(dt);
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    action->Update(mgr, dt);
  }
  if (mSelector.get()) {
    mSelector->Update(dt);
  }
}

void CCreatureActionVariant::Reset() {
  mCommon.Reset();
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    action->Reset();
  }
  if (mSelector.get()) {
    mSelector->Reset();
  }
  mCurrentVariant = rstl::ncrc_ptr< ICreatureAction >();
}

void CCreatureActionVariant::SetActionEnabled(bool enabled) { mCommon.SetEnabled(enabled); }

bool CCreatureActionVariant::IsActionEnabled() const { return mCommon.IsEnabled(); }

ICreatureAction* CCreatureActionVariant::TrySelectFollowUpAction(CStateManager& mgr, uint candidates,
                                                                 const IConditionEvaluator& evaluator,
                                                                 const CUseConditionTarget& target) const {
  return mCurrentVariant ? mCurrentVariant->TrySelectFollowUpAction(mgr, candidates, evaluator, target) : nullptr;
}

ICreatureActionSelector* CCreatureActionVariant::FollowUpActionSelector() {
  const rstl::ncrc_ptr< ICreatureAction > action = mCurrentVariant;
  return action ? action->FollowUpActionSelector() : nullptr;
}

void CCreatureActionVariant::OnAttemptedAction(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                               const CUseConditionTarget& target) {
  mCommon.OnAttemptedAction(mgr);
  ICreatureAction* selected =
      mSelector.get() ? mSelector->TrySelectAction(mgr, mActions, ~0u, evaluator, target) : nullptr;
  if (!selected) {
    return;
  }
  for (const rstl::ncrc_ptr< ICreatureAction >& action : mActions) {
    if (action.get() == selected) {
      mCurrentVariant = action;
      break;
    }
  }
  selected->OnAttemptedAction(mgr, evaluator, target);
}

void CCreatureActionVariant::OnStartedAction(const CStateManager& mgr) {
  mCommon.OnStartedAction(mgr);
  const rstl::ncrc_ptr< ICreatureAction > action = mCurrentVariant;
  if (action) {
    action->OnStartedAction(mgr);
  }
}

void CCreatureActionVariant::OnEndedUsedAction(const CStateManager& mgr) {
  mCommon.OnEndedUsedAction(mgr);
  const rstl::ncrc_ptr< ICreatureAction > action = mCurrentVariant;
  if (action) {
    action->OnEndedUsedAction(mgr);
  }
}

void CCreatureActionVariant::OnEndedAction(const CStateManager& mgr) {
  const rstl::ncrc_ptr< ICreatureAction > action = mCurrentVariant;
  if (action) {
    action->OnEndedAction(mgr);
  }
  mCurrentVariant = rstl::ncrc_ptr< ICreatureAction >();
}

float CCreatureActionVariant::GetTimeSinceAttemptedAction() const { return mCommon.GetTimeSinceAttempted(); }

float CCreatureActionVariant::GetTimeSinceStartedAction() const { return mCommon.GetTimeSinceStarted(); }

float CCreatureActionVariant::GetTimeSinceEndedUsedAction() const { return mCommon.GetTimeSinceEndedUsed(); }

float CCreatureActionVariant::GetIdealDistance() const { return mCommon.GetData().mIdealDistance; }

int CCreatureActionVariant::GetPriority() const { return mCommon.GetData().mPriority; }

const SLdrCommonActionData& CCreatureActionVariant::GetCommonActionData() const { return GetData().mCommonActionData; }

const rstl::ncrc_ptr< ICreatureAction >& CCreatureActionVariant::GetCurrentActionVariant() const {
  return mCurrentVariant;
}

rstl::ncrc_ptr< ICreatureAction >& CCreatureActionVariant::CurrentActionVariant() { return mCurrentVariant; }

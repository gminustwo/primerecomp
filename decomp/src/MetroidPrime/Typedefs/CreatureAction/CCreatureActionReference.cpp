#include "MetroidPrime/Typedefs/CreatureAction/CCreatureActionReference.hpp"

#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"

CCreatureActionReference::CCreatureActionReference(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureAction(properties) {}

CCreatureActionReference::~CCreatureActionReference() {}

TYPEDEF_CLASS_SOURCE(CreatureActionReference, 0xe720399c)
TYPEDEF_CLASS_BUILDS(CreatureActionReference, CreatureAction)

bool CCreatureActionReference::InitializeAction(CStateManager& mgr, CEntityGOC& entity) {
  if (CCreatureDeployActionBehaviorGOC* behavior =
          FindComponent< CCreatureDeployActionBehaviorGOC >(mgr, entity, 0x949e5bbe)) {
    mAction = behavior->ActionById(GetData().mAction);
  }
  return mAction.get() != nullptr;
}

bool CCreatureActionReference::CanSelectAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                               const CUseConditionTarget& target) const {
  return mAction->CanSelectAction(mgr, evaluator, target);
}

bool CCreatureActionReference::CanUseAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                            const CUseConditionTarget& target) const {
  return mAction->CanUseAction(mgr, evaluator, target);
}

bool CCreatureActionReference::CanCancelAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                               const CUseConditionTarget& target) const {
  return mAction->CanCancelAction(mgr, evaluator, target);
}

int CCreatureActionReference::GetActionAnimSet() const { return mAction->GetActionAnimSet(); }

ETypedefInterfaceType CCreatureActionReference::GetType() const { return mAction->GetType(); }

ELdrActionAnimationChannel CCreatureActionReference::GetAnimationChannel() const {
  return mAction->GetAnimationChannel();
}

bool CCreatureActionReference::IsActionOver() const { return mAction->IsActionOver(); }

void CCreatureActionReference::Update(CStateManager& mgr, float dt) {}

void CCreatureActionReference::Reset() {}

void CCreatureActionReference::SetActionEnabled(bool enabled) { mAction->SetActionEnabled(enabled); }

bool CCreatureActionReference::IsActionEnabled() const { return mAction->IsActionEnabled(); }

ICreatureAction* CCreatureActionReference::TrySelectFollowUpAction(CStateManager& mgr, uint candidates,
                                                                   const IConditionEvaluator& evaluator,
                                                                   const CUseConditionTarget& target) const {
  return mAction->TrySelectFollowUpAction(mgr, candidates, evaluator, target);
}

ICreatureActionSelector* CCreatureActionReference::FollowUpActionSelector() {
  return mAction->FollowUpActionSelector();
}

void CCreatureActionReference::OnAttemptedAction(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                 const CUseConditionTarget& target) {
  mAction->OnAttemptedAction(mgr, evaluator, target);
}

void CCreatureActionReference::OnStartedAction(const CStateManager& mgr) { mAction->OnStartedAction(mgr); }

void CCreatureActionReference::OnEndedUsedAction(const CStateManager& mgr) { mAction->OnEndedUsedAction(mgr); }

void CCreatureActionReference::OnEndedAction(const CStateManager& mgr) { mAction->OnEndedAction(mgr); }

float CCreatureActionReference::GetTimeSinceAttemptedAction() const { return mAction->GetTimeSinceAttemptedAction(); }

float CCreatureActionReference::GetTimeSinceStartedAction() const { return mAction->GetTimeSinceStartedAction(); }

float CCreatureActionReference::GetTimeSinceEndedUsedAction() const { return mAction->GetTimeSinceEndedUsedAction(); }

float CCreatureActionReference::GetIdealDistance() const { return mAction->GetIdealDistance(); }

int CCreatureActionReference::GetPriority() const { return mAction->GetPriority(); }

const SLdrCommonActionData& CCreatureActionReference::GetCommonActionData() const {
  return mAction->GetCommonActionData();
}

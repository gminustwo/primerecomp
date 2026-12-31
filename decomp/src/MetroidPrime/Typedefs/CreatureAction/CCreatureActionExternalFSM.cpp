#include "MetroidPrime/Typedefs/CreatureAction/CCreatureActionExternalFSM.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/FSM/CFSMController.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachine.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerData.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/NCreatureConditionUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "rstl/reserved_vector.hpp"

CCreatureActionExternalFSM::CCreatureActionExternalFSM(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureAction(properties)
, mEntityId(kInvalidUniqueId)
, mFSMControllerId(kInvalidUniqueId)
, mAnimationControllerId(kInvalidUniqueId)
, mSecondaryAnimationId(kInvalidUniqueId)
, mFollowUpActionSelector(ICreatureActionSelector::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrICreatureActionSelector >& >(GetData().mFollowUpActionSelector)))
, mCommon(GetData().mCommonActionData)
, mMachine(nullptr)
, mIsOver(false) {
  mFollowUpActions.reserve(GetData().mFollowUpActions.size());
  for (rstl::rc_ptr< SLdrICreatureAction > ldr : GetData().mFollowUpActions) {
    const rstl::auto_ptr< ICreatureAction > action = ICreatureAction::BuildFromScriptData(ldr);
    mFollowUpActions.push_back(action.owns() ? rstl::ncrc_ptr< ICreatureAction >(action.release())
                                             : rstl::ncrc_ptr< ICreatureAction >());
  }
  mConditions.reserve(GetData().mConditions.size());
  for (const rstl::rc_ptr< SLdrICreatureCondition >& condition : GetData().mConditions) {
    mConditions.push_back(ICreatureCondition::BuildFromScriptData(condition));
  }
}

CCreatureActionExternalFSM::~CCreatureActionExternalFSM() {}

TYPEDEF_CLASS_SOURCE(CreatureActionExternalFSM, 0xa17046ef)
TYPEDEF_CLASS_BUILDS(CreatureActionExternalFSM, CreatureAction)

bool CCreatureActionExternalFSM::InitializeAction(CStateManager& mgr, CEntityGOC& entity) {
  mCommon.Initialize(mgr, entity);
  NCreatureConditionUtils::InitializeConditionList(mgr, entity, mConditions);
  ConstructExternalFSMState();
  NCreatureAction::InitializeActionList(mgr, entity, mFollowUpActions);
  return SetupRequiredComponents(mgr, entity);
}

bool CCreatureActionExternalFSM::CanSelectAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                 const CUseConditionTarget& target) const {
  return mMachine.IsInitialized() && mCommon.CanSelectAction(mgr, *this, evaluator, target);
}

bool CCreatureActionExternalFSM::CanUseAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                              const CUseConditionTarget& target) const {
  return mMachine.IsInitialized() && mCommon.CanUseAction(mgr, *this, evaluator, target);
}

bool CCreatureActionExternalFSM::CanCancelAction(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                 const CUseConditionTarget& target) const {
  return mCommon.CanCancelAction(mgr, *this, evaluator, target);
}

int CCreatureActionExternalFSM::GetActionAnimSet() const { return GetData().mActionAnimSet; }

ELdrActionAnimationChannel CCreatureActionExternalFSM::GetAnimationChannel() const {
  return ELdrActionAnimationChannel(0);
}

bool CCreatureActionExternalFSM::IsActionOver() const { return mIsOver; }

void CCreatureActionExternalFSM::Update(CStateManager& mgr, float dt) {
  if (!mMachine.IsInitialized()) {
    if (!mToken->HasLoaded()) {
      return;
    }
    TToken< CFiniteStateMachine > machine(*mToken);
    mMachine.SetupFSM(machine.GetT());
    ConnectFSM(mgr);
  }
  mCommon.Update(dt);
  if (mFollowUpActionSelector.get()) {
    mFollowUpActionSelector->Update(dt);
  }
  for (rstl::ncrc_ptr< ICreatureAction > action : mFollowUpActions) {
    if (action) {
      action->Update(mgr, dt);
    }
  }
}

void CCreatureActionExternalFSM::Reset() {
  if (mFollowUpActionSelector.get()) {
    mFollowUpActionSelector->Reset();
  }
  for (rstl::ncrc_ptr< ICreatureAction > action : mFollowUpActions) {
    if (action) {
      action->Reset();
    }
  }
  mCommon.Reset();
}

void CCreatureActionExternalFSM::SetActionEnabled(bool enabled) { mCommon.SetEnabled(enabled); }

bool CCreatureActionExternalFSM::IsActionEnabled() const { return mCommon.IsEnabled(); }

ICreatureAction* CCreatureActionExternalFSM::TrySelectFollowUpAction(CStateManager& mgr, uint candidates,
                                                                     const IConditionEvaluator& evaluator,
                                                                     const CUseConditionTarget& target) const {
  return mFollowUpActionSelector.get()
             ? mFollowUpActionSelector->TrySelectAction(mgr, mFollowUpActions, candidates, evaluator, target)
             : nullptr;
}

ICreatureActionSelector* CCreatureActionExternalFSM::FollowUpActionSelector() { return mFollowUpActionSelector.get(); }

void CCreatureActionExternalFSM::OnAttemptedAction(CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                   const CUseConditionTarget& target) {
  mCommon.OnAttemptedAction(mgr);
}

void CCreatureActionExternalFSM::OnStartedAction(const CStateManager& mgr) { mCommon.OnStartedAction(mgr); }

void CCreatureActionExternalFSM::OnEndedUsedAction(const CStateManager& mgr) { mCommon.OnEndedUsedAction(mgr); }

void CCreatureActionExternalFSM::OnEndedAction(const CStateManager& mgr) {}

float CCreatureActionExternalFSM::GetTimeSinceAttemptedAction() const { return mCommon.GetTimeSinceAttempted(); }

float CCreatureActionExternalFSM::GetTimeSinceStartedAction() const { return mCommon.GetTimeSinceStarted(); }

float CCreatureActionExternalFSM::GetTimeSinceEndedUsedAction() const { return mCommon.GetTimeSinceEndedUsed(); }

float CCreatureActionExternalFSM::GetIdealDistance() const { return GetData().mCommonActionData.mIdealDistance; }

int CCreatureActionExternalFSM::GetPriority() const { return GetData().mCommonActionData.mPriority; }

const SLdrCommonActionData& CCreatureActionExternalFSM::GetCommonActionData() const {
  return GetData().mCommonActionData;
}

void CCreatureActionExternalFSM::ConstructExternalFSMState() {
  if (GetData().mStateMachine != CObjectId::Invalid()) {
    mToken.assign(gpResourceStore->GetObj(CObjectTag('FSMC', GetData().mStateMachine, CObjectId::Invalid(), nullptr)));
    mToken->Lock();
  }
}

bool CCreatureActionExternalFSM::SetupRequiredComponents(const CStateManager& mgr, CEntityGOC& entity) {
  mEntityId = entity.GetUniqueId();
  mFSMControllerId = entity.GetFirstComponentByComponentType(EGOComponentType(0x8f6c4769)); // CFSMControllerGOC
  bool found = GetAnimationChannel() != ELdrActionAnimationChannel(0) || mFSMControllerId != kInvalidUniqueId;
  switch (int(GetAnimationChannel())) {
  case 0:
    mAnimationControllerId =
        entity.GetFirstComponentByComponentType(EGOComponentType(0xbca078f7)); // CAnimationControllerGOC
    break;
  case 1:
    mSecondaryAnimationId =
        entity.GetFirstComponentByComponentType(EGOComponentType(0x16169aea)); // CCreatureSecondaryAnimationGOC
    found &= mSecondaryAnimationId != kInvalidUniqueId;
    break;
  }
  return found;
}

void CCreatureActionExternalFSM::ConnectFSM(CStateManager& mgr) {
  if (!mMachine.IsInitialized()) {
    return;
  }
  GetFSMController(mgr).ConnectDefaultFSMUtilities(mMachine);
  GetFSMController(mgr).Variables().ConnectToStateMachine(mMachine);
  switch (int(GetAnimationChannel())) {
  case 0:
    if (CFSMControllerGOC* controller = GetFSMControllerGOC(mgr)) {
      controller->NotifyConnectFSM(mMachine);
    }
    break;
  case 1:
    if (CCreatureSecondaryAnimationGOC* secondary =
            CCreatureSecondaryAnimationGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSecondaryAnimationId))) {
      secondary->NotifyConnectFSM(mMachine);
    }
    break;
  }
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("CreatureCondition"),
       SFSMTriggerConnection::TCallback(this, &CCreatureActionExternalFSM::CreatureCondition)},
      {FSM_NAME("HasCreatureCondition"),
       SFSMTriggerConnection::TCallback(this, &CCreatureActionExternalFSM::HasCreatureCondition)},
  };
  mMachine.ConnectTriggers(triggers, 2);
}

const CCreatureActionExternalFSM* CCreatureActionExternalFSM::CastToConstPtr(const ICreatureAction* action) {
  const ICreatureAction* const leaf = NCreatureAction::GetLeafCreatureAction(action);
  return leaf && uint(leaf->GetTypedefInterfaceType()) == 0xa17046ef
             ? static_cast< const CCreatureActionExternalFSM* >(leaf)
             : nullptr;
}

void CCreatureActionExternalFSM::SetupExternalActionFSM(CStateManager& mgr) {
  mIsOver = false;
  CFiniteStateMachineInstance* const current = GetFSMController(mgr).StateMachine().ActualCurrentSubflowForFunction();
  if (!mMachine.IsInitialized() || !current) {
    return;
  }
  rstl::reserved_vector< CFiniteStateMachineInstance::SSubflowPtrPair*, 16 > subflows;
  current->GetAllSubflowsByName(GetData().mSubFlowName, subflows, CFiniteStateMachineInstance::kFR_No);
  if (subflows.size() < 1) {
    return;
  }
  subflows[0]->mInstance->SetParent(current);
  current->HotSwapAndSetupSubFlow(mgr, subflows[0], mMachine);
  if (GetData().mVariableOverrides.empty()) {
    return;
  }
  CAnimationControllerProxy* proxy = nullptr;
  switch (int(GetAnimationChannel())) {
  case 0:
    proxy = CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId))
                ->GetProxy();
    break;
  case 1:
    proxy =
        CCreatureSecondaryAnimationGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSecondaryAnimationId))
            ->GetProxy();
    break;
  }
  if (GetData().mVariableOverrides.empty()) {
    return;
  }
  CAnimationController& controller = proxy->GetController();
  for (const SLdrFSMVariableOverride& variable : GetData().mVariableOverrides) {
    if (controller.AutoVarFSM().GetReal32FromVar(variable.mVariable.GetValue()).valid()) {
      controller.AutoVarFSM().OverrideVar(variable.mVariable.GetValue(), variable.mValue, mMachine);
    }
  }
}

bool CCreatureActionExternalFSM::CreatureCondition(CStateManager& mgr, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithIntegerData* const data =
      SLdrFSMEditorTriggerWithIntegerData::GetProperties(properties);
  if (!data) {
    return false;
  }
  const ICreatureCondition* const condition = GetCondition(data->mValue);
  return condition &&
         NCreatureConditionUtils::CheckCreatureCondition(
             mgr, *condition, *CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mEntityId)),
             rstl::optional_object< CTransform4f >(), rstl::optional_object< CTransform4f >());
}

bool CCreatureActionExternalFSM::HasCreatureCondition(CStateManager& mgr, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithIntegerData* const data =
      SLdrFSMEditorTriggerWithIntegerData::GetProperties(properties);
  return data && GetCondition(data->mValue);
}

CEntityGOC* CCreatureActionExternalFSM::GetEntityGOC(const CStateManager& mgr) const {
  return const_cast< CEntityGOC* >(CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mEntityId)));
}

CFSMControllerGOC* CCreatureActionExternalFSM::GetFSMControllerGOC(const CStateManager& mgr) const {
  return const_cast< CFSMControllerGOC* >(
      CFSMControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mFSMControllerId)));
}

CFSMController& CCreatureActionExternalFSM::GetFSMController(const CStateManager& mgr) const {
  if (CAnimationControllerProxy* proxy = FindProxy(mgr)) {
    return proxy->GetController().GetFSMController();
  }
  return const_cast< CFSMController& >(
      CFSMControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mFSMControllerId))->GetController());
}

CAnimationControllerProxy* CCreatureActionExternalFSM::GetAnimationControllerProxy(const CStateManager& mgr) const {
  return FindProxy(mgr);
}

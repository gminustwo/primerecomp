#include "MetroidPrime/Components/CCreatureScriptedActionBehaviorGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"

static const float skRequestTime = 0.5f;

COMPONENT_CASTS_SOURCE(CCreatureScriptedActionBehaviorGOC, 0xfc7d9a11)

CCreatureScriptedActionBehaviorGOC::~CCreatureScriptedActionBehaviorGOC() {}

COMPONENT_TYPE_SOURCE(CCreatureScriptedActionBehaviorGOC, 0xfc7d9a11)

void CCreatureScriptedActionBehaviorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xcf66e0b:
    OnAction_InterruptAction(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x83505f56:
    OnAction_SelectAction(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x9b25322e:
    OnAction_EnableDeployScriptedAction(mgr, msg);
    break;
  case 0xd96ef084:
    OnAction_SelectActionFromCollection(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xf1472c75:
    OnAction_CancelSelectionRequest(mgr, msg);
    break;
  case 0xfe6f6fbb:
    OnAction_DisableDeployScriptedAction(mgr, msg);
    break;
  }
}

void CCreatureScriptedActionBehaviorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
  mAfterThinkSlot.SetActive(false);
}

void CCreatureScriptedActionBehaviorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterThinkSlot.Disconnect();
}

void CCreatureScriptedActionBehaviorGOC::OnAction_EnableDeployScriptedAction(CStateManager& mgr,
                                                                             const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mDeployEnabled = 1;
  }
}

void CCreatureScriptedActionBehaviorGOC::OnAction_DisableDeployScriptedAction(CStateManager& mgr,
                                                                              const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mDeployEnabled = 0;
  }
}

void CCreatureScriptedActionBehaviorGOC::OnAction_SelectAction(CStateManager& mgr, const CScriptMsg& msg,
                                                               const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    StartRequest(payload.mValue, kRT_Action);
  }
}

void CCreatureScriptedActionBehaviorGOC::OnAction_SelectActionFromCollection(
    CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive()) {
    StartRequest(payload.mValue, kRT_Collection);
  }
}

void CCreatureScriptedActionBehaviorGOC::OnAction_CancelSelectionRequest(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    StopRequest();
  }
}

void CCreatureScriptedActionBehaviorGOC::OnAction_InterruptAction(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mActing) {
    mInterrupted = true;
  }
}

CCreatureScriptedActionBehaviorGOC::CCreatureScriptedActionBehaviorGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAfterThinkSlot(*this, &CCreatureScriptedActionBehaviorGOC::AfterThink)
, mCreatureDeployActionBehaviorId(kInvalidUniqueId)
, mAction(CDataEnumValue::Invalid())
, mRequest(kRT_None)
, mTimeLeft(0.f)
, mDeployEnabled(true)
, mActing(false)
, mInterrupted(false) {}

void CCreatureScriptedActionBehaviorGOC::AfterThink(CStateManager& mgr, float dt) {
  if (mTimeLeft > 0.f) {
    mTimeLeft -= dt;
    if (mTimeLeft <= 0.f) {
      StopRequest();
    }
  }
}

void CCreatureScriptedActionBehaviorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  ICreatureComponentGOC::EntityLoaded(mgr, info);
  mCreatureDeployActionBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureDeployActionBehavior));
  if (mCreatureDeployActionBehaviorId == kInvalidUniqueId) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureScriptedActionBehaviorGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureScriptedActionBehaviorGOC::Reset});
  }
}

bool CCreatureScriptedActionBehaviorGOC::CacheRequiredComponents() {
  mCreatureDeployActionBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureDeployActionBehavior));
  return mCreatureDeployActionBehaviorId != kInvalidUniqueId;
}

void CCreatureScriptedActionBehaviorGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("ScriptedAction_HasRequest"), {this, &CCreatureScriptedActionBehaviorGOC::HasRequest}},
      {FSM_NAME("ScriptedAction_ShouldDeployAction"), {this, &CCreatureScriptedActionBehaviorGOC::ShouldDeployAction}},
      {FSM_NAME("ScriptedAction_ShouldInterruptAction"),
       {this, &CCreatureScriptedActionBehaviorGOC::ShouldInterruptAction}},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("ScriptedAction_TrySelectAction"), {this, &CCreatureScriptedActionBehaviorGOC::TrySelectAction}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
  const SFSMSubFlowConnection subFlows[] = {
      {FSM_NAME("ScriptedAction"), {this, &CCreatureScriptedActionBehaviorGOC::ScriptedAction}},
  };
  machine.ConnectSubFlows(subFlows, sizeof(subFlows) / sizeof(subFlows[0]));
}

void CCreatureScriptedActionBehaviorGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mAfterThinkSlot.SetActive(false);
  mAction = CDataEnumValue::Invalid();
  mRequest = kRT_None;
  mTimeLeft = 0.f;
  mActing = false;
}

bool CCreatureScriptedActionBehaviorGOC::HasRequest(CStateManager& mgr, const CFSMProperties& properties) const {
  return !(mAction == CDataEnumValue::Invalid());
}

bool CCreatureScriptedActionBehaviorGOC::ShouldDeployAction(CStateManager& mgr,
                                                            const CFSMProperties& properties) const {
  return mDeployEnabled && GetCreatureDeployActionBehaviorGOC(mgr)->ShouldDeployAction(mgr);
}

bool CCreatureScriptedActionBehaviorGOC::ShouldInterruptAction(CStateManager& mgr,
                                                               const CFSMProperties& properties) const {
  return mActing && mInterrupted;
}

void CCreatureScriptedActionBehaviorGOC::TrySelectAction(CStateManager& mgr, const CFSMProperties& properties,
                                                         float dt) {
  if (mAction == CDataEnumValue::Invalid()) {
    return;
  }
  CCreatureDeployActionBehaviorGOC* const deploy =
      const_cast< CCreatureDeployActionBehaviorGOC* >(GetCreatureDeployActionBehaviorGOC(mgr));
  bool selected = false;
  switch (mRequest) {
  case kRT_Action: {
    rstl::ncrc_ptr< ICreatureAction > action = deploy->ActionById(mAction);
    selected = action.get() != nullptr && deploy->TrySelectAction(mgr, action);
    break;
  }
  case kRT_Collection:
    selected = deploy->TrySelectActionFromCollection(mgr, mAction);
    break;
  default:
    break;
  }
  if (selected) {
    StopRequest();
  }
}

void CCreatureScriptedActionBehaviorGOC::ScriptedAction(CStateManager& mgr, EFSMStateMsg msg,
                                                        const CFSMProperties& properties, float dt) {
  if (msg == kFSM_Deactivate) {
    mActing = false;
    mInterrupted = false;
  } else if (msg == kFSM_Activate) {
    mActing = true;
  }
}

void CCreatureScriptedActionBehaviorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterThinkSlot.SetActive(IsReallyActive() && !(mAction == CDataEnumValue::Invalid()));
}

void CCreatureScriptedActionBehaviorGOC::StartRequest(const CDataEnumValue& action, ERequestType request) {
  mAction = action;
  mRequest = request;
  mTimeLeft = skRequestTime;
  mAfterThinkSlot.SetActive(true);
}

void CCreatureScriptedActionBehaviorGOC::StopRequest() {
  mAction = CDataEnumValue::Invalid();
  mRequest = kRT_None;
  mTimeLeft = 0.f;
  mAfterThinkSlot.SetActive(false);
}

const CCreatureDeployActionBehaviorGOC*
CCreatureScriptedActionBehaviorGOC::GetCreatureDeployActionBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureDeployActionBehaviorGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(mCreatureDeployActionBehaviorId));
}

COMPONENT_CONSTRUCT(CCreatureScriptedActionBehaviorGOC)
COMPONENT_SIZE(CCreatureScriptedActionBehaviorGOC)

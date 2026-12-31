#include "MetroidPrime/Components/CReactivatorGOC.hpp"

#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_ActivateGameObject = {'ACTV'};
static const NScriptMsg::EScriptEvent skSE_Deactivated = {0x375fc0d9};
static const NScriptMsg::EScriptEvent skSE_Reactivated = {0x2bdf8ffc};
static const NScriptMsg::EScriptLink skSL_Target = {0xdb2bc470};

COMPONENT_CASTS_SOURCE(CReactivatorGOC, 0xf75add4d)

CReactivatorGOC::~CReactivatorGOC() {}

COMPONENT_TYPE_SOURCE(CReactivatorGOC, 0xf75add4d)

COMPONENT_INTERFACE_SOURCE(CReactivatorGOC, 0xf75add4d)

void CReactivatorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1a049268:
    OnAction_Deactivate(mgr, msg);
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
  case 0x8e9573a8:
    OnAction_RequestDelete(mgr, msg);
    break;
  case 0xb2121559:
    OnAction_Reactivate(mgr, msg);
    break;
  }
}

void CReactivatorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CReactivatorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CReactivatorGOC::CReactivatorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mTarget(kInvalidUniqueId)
, mState(kS_Active)
, mHealthLimit(0) {}

void CReactivatorGOC::OnAction_Deactivate(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Deactivate(mgr);
  }
}

void CReactivatorGOC::OnAction_Reactivate(CStateManager& mgr, const CScriptMsg& msg) {
  if (mState == kS_Active) {
    QueueScriptMsgToGameObject(skSA_ActivateGameObject, rstl::rc_ptr< const SLdrActionPayload >());
  } else if (mState == kS_Deactivated) {
    mState = kS_Reactivating;
    QueueScriptMsgs(skSE_Reactivated, mgr);
  }
}

void CReactivatorGOC::OnAction_RequestDelete(CStateManager& mgr, const CScriptMsg& msg) {
  mgr.ObjectManager().DeleteEntityRequest(*this);
}

void CReactivatorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mTarget = FindLinkedObject(mgr.GetObjectManager(), skSL_Target);
}

void CReactivatorGOC::HandleDamaged(CStateManager& mgr, int damage, int health, TUniqueId id, const CDamageInfo& info,
                                    TUniqueId source) {
  if (!info.HasX8Bits() && mState != kS_Deactivated && health <= mHealthLimit) {
    Deactivate(mgr);
  }
}

void CReactivatorGOC::Deactivate(CStateManager& mgr) {
  mState = kS_Deactivated;
  if (mTarget == kInvalidUniqueId) {
    QueueScriptMsgs(skSE_Deactivated, mgr);
  }
}

void CReactivatorGOC::SetupFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("Reactivator_ShouldDeactivate"),
       SFSMTriggerConnection::TCallback(this, &CReactivatorGOC::ShouldDeactivate)},
      {FSM_NAME("Reactivator_ShouldReactivate"),
       SFSMTriggerConnection::TCallback(this, &CReactivatorGOC::ShouldReactivate)},
  };
  machine.ConnectTriggers(triggers, 2);
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("Reactivator_ForceDeactivate"),
       SFSMFunctionConnection::TCallback(this, &CReactivatorGOC::ForceDeactivate)},
      {FSM_NAME("Reactivator_Reactivate"), SFSMFunctionConnection::TCallback(this, &CReactivatorGOC::Reactivate)},
  };
  machine.ConnectFunctions(functions, 2);
  const SFSMStateConnection states[] = {
      {FSM_NAME("Reactivator_Deactivated"), SFSMStateConnection::TCallback(this, &CReactivatorGOC::Deactivated)},
  };
  machine.ConnectStates(states, 1);
}

bool CReactivatorGOC::ShouldDeactivate(CStateManager& mgr, const CFSMProperties& properties) const {
  return mState == kS_Deactivated;
}

bool CReactivatorGOC::ShouldReactivate(CStateManager& mgr, const CFSMProperties& properties) const {
  return mState == kS_Reactivating;
}

void CReactivatorGOC::ForceDeactivate(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  Deactivate(mgr);
}

void CReactivatorGOC::Reactivate(CStateManager& mgr, const CFSMProperties& properties, float dt) {}

void CReactivatorGOC::Deactivated(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt) {
  switch (msg) {
  case kFSM_Activate:
    if (EntityGOC()->GetArea()->EffectsManager() != nullptr) {
      NGOCUtils::CreatureBaseGOCById(mTarget, mgr); // what it was for isn't in this build
    }
    QueueScriptMsgs(skSE_Deactivated, mgr);
    break;
  case kFSM_Deactivate:
    if (EntityGOC()->GetArea()->EffectsManager() != nullptr) {
      NGOCUtils::CreatureBaseGOCById(mTarget, mgr);
    }
    break;
  default:
    break;
  }
}

COMPONENT_CONSTRUCT(CReactivatorGOC)
COMPONENT_SIZE(CReactivatorGOC)

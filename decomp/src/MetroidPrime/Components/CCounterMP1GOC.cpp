#include "MetroidPrime/Components/CCounterMP1GOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrCounterMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CCounterMP1GOC, 0x32aef7dd)

CCounterMP1GOC::CCounterMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CCounterMP1GOC::~CCounterMP1GOC() {}

COMPONENT_TYPE_SOURCE(CCounterMP1GOC, 0x32aef7dd)

void CCounterMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x26b54b73:
    OnAction_Reset(mgr, msg);
    break;
  case 0x3b7bad84:
    OnAction_SetToZero(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x41988d1e:
    OnAction_Activate_Legacy(mgr, msg);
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
  case 0x7bbdfe58:
    OnAction_Decrement(mgr, msg);
    break;
  case 0x8130363b:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x83b7ae5e:
    OnAction_SetToMax(mgr, msg);
    break;
  case 0x87427848:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xb48fb110:
    OnAction_Increment(mgr, msg);
    break;
  }
}

void CCounterMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CCounterMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x41988d1e};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x87427848};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x7bbdfe58};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0xb48fb110};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0x26b54b73};
  case kSM_SetToMax:
    return NScriptMsg::EScriptAction{0x83b7ae5e};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x3b7bad84};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x8130363b};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CCounterMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x26b54b73:
    return kSM_Reset;
  case 0x3b7bad84:
    return kSM_SetToZero;
  case 0x41988d1e:
    return kSM_Activate;
  case 0x7bbdfe58:
    return kSM_Decrement;
  case 0x8130363b:
    return kSM_ToggleActive;
  case 0x83b7ae5e:
    return kSM_SetToMax;
  case 0x87427848:
    return kSM_Deactivate;
  case 0xb48fb110:
    return kSM_Increment;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CCounterMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xd0471ef4};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x9b6dd30c};
  case kSS_MaxReached:
    return NScriptMsg::EScriptEvent{0x18977288};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0xd6d3350b};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CCounterMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x18977288:
    return kSS_MaxReached;
  case 0x9b6dd30c:
    return kSS_Inactive;
  case 0xd0471ef4:
    return kSS_Active;
  case 0xd6d3350b:
    return kSS_Zero;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CCounterMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_MaxReached:
  case kSS_Zero:
    return true;
  default:
    return false;
  }
}

void CCounterMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCounterMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCounterMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCounterMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CCounterMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCounterMP1GOC::OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCounterMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCounterMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCounterMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCounterMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrCounterMP1& properties = Properties< SLdrCounterMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_Counter), properties.mInitial, properties.mMax, properties.mAutoReset);
}

COMPONENT_CONSTRUCT(CCounterMP1GOC)
COMPONENT_SIZE(CCounterMP1GOC)

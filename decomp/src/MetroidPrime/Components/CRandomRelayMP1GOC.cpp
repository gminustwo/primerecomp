#include "MetroidPrime/Components/CRandomRelayMP1GOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrRandomRelayMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CRandomRelayMP1GOC, 0xdf4fcca3)

CRandomRelayMP1GOC::CRandomRelayMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CRandomRelayMP1GOC::~CRandomRelayMP1GOC() {}

COMPONENT_TYPE_SOURCE(CRandomRelayMP1GOC, 0xdf4fcca3)

void CRandomRelayMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  case 0x75f98d03:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x85627ef2:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0x99c42ae1:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xc6e57631:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CRandomRelayMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xc6e57631};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x99c42ae1};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x85627ef2};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x75f98d03};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CRandomRelayMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                        bool b) const {
  switch (action.mValue) {
  case 0x75f98d03:
    return kSM_ToggleActive;
  case 0x85627ef2:
    return kSM_SetToZero;
  case 0x99c42ae1:
    return kSM_Deactivate;
  case 0xc6e57631:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CRandomRelayMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x93ccbc28};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x2a41d092};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0xb44d640c};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CRandomRelayMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x2a41d092:
    return kSS_Inactive;
  case 0x93ccbc28:
    return kSS_Active;
  case 0xb44d640c:
    return kSS_Zero;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CRandomRelayMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Zero:
    return true;
  default:
    return false;
  }
}

void CRandomRelayMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CRandomRelayMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRandomRelayMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRandomRelayMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRandomRelayMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRandomRelayMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrRandomRelayMP1& from = Properties< SLdrRandomRelayMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_RandomRelay), from.mSendSetSize, from.mSendSetVariance, from.mPercentSize);
}

COMPONENT_CONSTRUCT(CRandomRelayMP1GOC)
COMPONENT_SIZE(CRandomRelayMP1GOC)

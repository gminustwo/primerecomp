#include "MetroidPrime/Components/CScriptRelayMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptRelayMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CScriptRelayMP1GOC, 0x1b78f9a4)

CScriptRelayMP1GOC::CScriptRelayMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CScriptRelayMP1GOC::~CScriptRelayMP1GOC() {}

COMPONENT_TYPE_SOURCE(CScriptRelayMP1GOC, 0x1b78f9a4)

void CScriptRelayMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1c4c127:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x379d362e:
    OnAction_SetToZero(mgr, msg);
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
  case 0x4cb37153:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xe10034c6:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

void CScriptRelayMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CScriptRelayMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x4cb37153};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xe10034c6};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x379d362e};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x1c4c127};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CScriptRelayMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x1c4c127:
    return kSM_ToggleActive;
  case 0x379d362e:
    return kSM_SetToZero;
  case 0x4cb37153:
    return kSM_Activate;
  case 0xe10034c6:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CScriptRelayMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xfeeaabf9};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x5290f808};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x81a6466d};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CScriptRelayMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x5290f808:
    return kSS_Inactive;
  case 0x81a6466d:
    return kSS_Zero;
  case 0xfeeaabf9:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CScriptRelayMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Zero:
    return true;
  default:
    return false;
  }
}

void CScriptRelayMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CScriptRelayMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CScriptRelayMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CScriptRelayMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CScriptRelayMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CScriptRelayMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(CEntityInfoMP1(this, kST_Relay));
}

COMPONENT_CONSTRUCT(CScriptRelayMP1GOC)
COMPONENT_SIZE(CScriptRelayMP1GOC)

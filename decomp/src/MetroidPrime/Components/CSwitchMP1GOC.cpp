#include "MetroidPrime/Components/CSwitchMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSwitchMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CSwitchMP1GOC, 0xc0e28b3d)

CSwitchMP1GOC::CSwitchMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CSwitchMP1GOC::~CSwitchMP1GOC() {}

COMPONENT_TYPE_SOURCE(CSwitchMP1GOC, 0xc0e28b3d)

void CSwitchMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x35ef39a:
    OnAction_Close(mgr, msg);
    break;
  case 0x148deb09:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x2f063793:
    OnAction_Open(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x44a89234:
    OnAction_Deactivate_Legacy(mgr, msg);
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
  case 0x685c5e64:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0x9158e6b3:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

void CSwitchMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CSwitchMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x9158e6b3};
  case kSM_Close:
    return NScriptMsg::EScriptAction{0x35ef39a};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x44a89234};
  case kSM_Open:
    return NScriptMsg::EScriptAction{0x2f063793};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x685c5e64};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x148deb09};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CSwitchMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x35ef39a:
    return kSM_Close;
  case 0x148deb09:
    return kSM_ToggleActive;
  case 0x2f063793:
    return kSM_Open;
  case 0x44a89234:
    return kSM_Deactivate;
  case 0x685c5e64:
    return kSM_SetToZero;
  case 0x9158e6b3:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CSwitchMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xf4c3b892};
  case kSS_Closed:
    return NScriptMsg::EScriptEvent{0x4752e41};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xa580f277};
  case kSS_Open:
    return NScriptMsg::EScriptEvent{0x20dec106};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CSwitchMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x4752e41:
    return kSS_Closed;
  case 0x20dec106:
    return kSS_Open;
  case 0xa580f277:
    return kSS_Inactive;
  case 0xf4c3b892:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CSwitchMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Closed:
  case kSS_Inactive:
  case kSS_Open:
    return true;
  default:
    return false;
  }
}

void CSwitchMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSwitchMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSwitchMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSwitchMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CSwitchMP1GOC::OnAction_Close(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSwitchMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSwitchMP1GOC::OnAction_Open(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSwitchMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrSwitchMP1& properties = Properties< SLdrSwitchMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_Switch), properties.mOpened, properties.mCloseOnOpened);
}

COMPONENT_CONSTRUCT(CSwitchMP1GOC)
COMPONENT_SIZE(CSwitchMP1GOC)

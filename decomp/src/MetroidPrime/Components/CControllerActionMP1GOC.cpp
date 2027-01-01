#include "MetroidPrime/Components/CControllerActionMP1GOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrControllerActionMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CControllerActionMP1GOC, 0x42a7692d)

CControllerActionMP1GOC::CControllerActionMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CControllerActionMP1GOC::~CControllerActionMP1GOC() {}

COMPONENT_TYPE_SOURCE(CControllerActionMP1GOC, 0x42a7692d)

void CControllerActionMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x117fa530:
    OnAction_Activate_Legacy(mgr, msg);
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
  case 0x50fc3d74:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xf8278d22:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

void CControllerActionMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CControllerActionMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x117fa530};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xf8278d22};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x50fc3d74};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CControllerActionMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x117fa530:
    return kSM_Activate;
  case 0x50fc3d74:
    return kSM_ToggleActive;
  case 0xf8278d22:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CControllerActionMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x46b30ad4};
  case kSS_Closed:
    return NScriptMsg::EScriptEvent{0x9062a510};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xafed0c4};
  case kSS_Open:
    return NScriptMsg::EScriptEvent{0x56b17cc7};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CControllerActionMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xafed0c4:
    return kSS_Inactive;
  case 0x46b30ad4:
    return kSS_Active;
  case 0x56b17cc7:
    return kSS_Open;
  case 0x9062a510:
    return kSS_Closed;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CControllerActionMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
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

void CControllerActionMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CControllerActionMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CControllerActionMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CControllerActionMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CControllerActionMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrControllerActionMP1& properties = Properties< SLdrControllerActionMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_ControllerAction),
                  CScriptControllerActionMP1::ECommands(properties.mCommand), false,
                  CScriptControllerActionMP1::ESecondaryCommands(-1), properties.mDeactivateOnClose);
}

COMPONENT_CONSTRUCT(CControllerActionMP1GOC)
COMPONENT_SIZE(CControllerActionMP1GOC)

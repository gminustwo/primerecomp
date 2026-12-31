#include "MetroidPrime/Components/CRippleMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRippleMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CRippleMP1GOC, 0x3ab7170d)

CRippleMP1GOC::CRippleMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CRippleMP1GOC, 0x3ab7170d)

void CRippleMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x4a6cc1c:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xfbd0943:
    OnAction_Play(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x45cd54dd:
    OnAction_ToggleActive(mgr, msg);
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
  case 0x9d7975eb:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CRippleMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x9d7975eb};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x4a6cc1c};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x45cd54dd};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xfbd0943};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CRippleMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x4a6cc1c:
    return kSM_Deactivate;
  case 0xfbd0943:
    return kSM_Play;
  case 0x45cd54dd:
    return kSM_ToggleActive;
  case 0x9d7975eb:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CRippleMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x2ebfc5f9};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xfad0f12c};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CRippleMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x2ebfc5f9:
    return kSS_Active;
  case 0xfad0f12c:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CRippleMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CRippleMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CRippleMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRippleMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRippleMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRippleMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

CRippleMP1GOC::~CRippleMP1GOC() {}

void CRippleMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(CEntityInfoMP1(this, kST_Ripple), EntityGOC()->Placement().mTranslation,
                  Properties< SLdrRippleMP1 >().mMagnitude);
}

COMPONENT_CONSTRUCT(CRippleMP1GOC)
COMPONENT_SIZE(CRippleMP1GOC)

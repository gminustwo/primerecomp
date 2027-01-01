#include "MetroidPrime/Components/CDistanceFogMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDistanceFogMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CDistanceFogMP1GOC, 0x2131945e)

CDistanceFogMP1GOC::CDistanceFogMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CDistanceFogMP1GOC::~CDistanceFogMP1GOC() {}

COMPONENT_TYPE_SOURCE(CDistanceFogMP1GOC, 0x2131945e)

void CDistanceFogMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x37700c4a:
    OnAction_Action(mgr, msg);
    break;
  case 0x3a98e1c5:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x3f7c92f6:
    OnAction_ToggleActive(mgr, msg);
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
  case 0xf46182d0:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CDistanceFogMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x3a98e1c5};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xf46182d0};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x3f7c92f6};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0x37700c4a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CDistanceFogMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x37700c4a:
    return kSM_Action;
  case 0x3a98e1c5:
    return kSM_Activate;
  case 0x3f7c92f6:
    return kSM_ToggleActive;
  case 0xf46182d0:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CDistanceFogMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xf97a455};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x2e2e72f2};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CDistanceFogMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xf97a455:
    return kSS_Active;
  case 0x2e2e72f2:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CDistanceFogMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CDistanceFogMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CDistanceFogMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDistanceFogMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDistanceFogMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDistanceFogMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CDistanceFogMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrDistanceFogMP1& properties = Properties< SLdrDistanceFogMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_DistanceFog), 0.f, 0.f, 0.f, 0.f, properties.mExplicit);
}

COMPONENT_CONSTRUCT(CDistanceFogMP1GOC)
COMPONENT_SIZE(CDistanceFogMP1GOC)

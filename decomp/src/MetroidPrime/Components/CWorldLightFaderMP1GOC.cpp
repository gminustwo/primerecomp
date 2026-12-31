#include "MetroidPrime/Components/CWorldLightFaderMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWorldLightFaderMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CWorldLightFaderMP1GOC, 0x7a4bc122)

CWorldLightFaderMP1GOC::CWorldLightFaderMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CWorldLightFaderMP1GOC::~CWorldLightFaderMP1GOC() {}

COMPONENT_TYPE_SOURCE(CWorldLightFaderMP1GOC, 0x7a4bc122)

void CWorldLightFaderMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7df73eaf:
    OnAction_Action(mgr, msg);
    break;
  case 0xa34ff4d3:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xcf406c9b:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xe457aafc:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CWorldLightFaderMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xe457aafc};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xa34ff4d3};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xcf406c9b};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0x7df73eaf};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CWorldLightFaderMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x7df73eaf:
    return kSM_Action;
  case 0xa34ff4d3:
    return kSM_Deactivate;
  case 0xcf406c9b:
    return kSM_ToggleActive;
  case 0xe457aafc:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CWorldLightFaderMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x8cbf367c};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xb6b6c32a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CWorldLightFaderMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x8cbf367c:
    return kSS_Active;
  case 0xb6b6c32a:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CWorldLightFaderMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CWorldLightFaderMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CWorldLightFaderMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWorldLightFaderMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWorldLightFaderMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWorldLightFaderMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWorldLightFaderMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrWorldLightFaderMP1& properties = Properties< SLdrWorldLightFaderMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_WorldLightFader), 0.f, 0.f, properties.x8_, properties.xc_, false);
}

COMPONENT_CONSTRUCT(CWorldLightFaderMP1GOC)
COMPONENT_SIZE(CWorldLightFaderMP1GOC)

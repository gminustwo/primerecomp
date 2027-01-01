#include "MetroidPrime/Components/CThermalHeatFaderMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrThermalHeatFaderMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CThermalHeatFaderMP1GOC, 0x33d9ffa6)

CThermalHeatFaderMP1GOC::CThermalHeatFaderMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CThermalHeatFaderMP1GOC::~CThermalHeatFaderMP1GOC() {}

COMPONENT_TYPE_SOURCE(CThermalHeatFaderMP1GOC, 0x33d9ffa6)

void CThermalHeatFaderMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x96710dc2:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x987c44f1:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xcc111078:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xf98a1802:
    OnAction_Action(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CThermalHeatFaderMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xcc111078};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x96710dc2};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x987c44f1};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xf98a1802};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CThermalHeatFaderMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x96710dc2:
    return kSM_Deactivate;
  case 0x987c44f1:
    return kSM_ToggleActive;
  case 0xcc111078:
    return kSM_Activate;
  case 0xf98a1802:
    return kSM_Action;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CThermalHeatFaderMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x47a466ef};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x53725ede};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CThermalHeatFaderMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x47a466ef:
    return kSS_Active;
  case 0x53725ede:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CThermalHeatFaderMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CThermalHeatFaderMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThermalHeatFaderMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CThermalHeatFaderMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThermalHeatFaderMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThermalHeatFaderMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CThermalHeatFaderMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrThermalHeatFaderMP1& properties = Properties< SLdrThermalHeatFaderMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_ThermalHeatFader), properties.x8_, properties.xc_, 0.f, 0.f, false);
}

COMPONENT_CONSTRUCT(CThermalHeatFaderMP1GOC)
COMPONENT_SIZE(CThermalHeatFaderMP1GOC)

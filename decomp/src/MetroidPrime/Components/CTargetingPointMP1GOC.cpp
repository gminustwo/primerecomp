#include "MetroidPrime/Components/CTargetingPointMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetingPointMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CTargetingPointMP1GOC, 0x48ae7ca9)

CTargetingPointMP1GOC::CTargetingPointMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CTargetingPointMP1GOC::~CTargetingPointMP1GOC() {}

COMPONENT_TYPE_SOURCE(CTargetingPointMP1GOC, 0x48ae7ca9)

void CTargetingPointMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2cc171:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x12817072:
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xf0dee8e8:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CTargetingPointMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x12817072};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xf0dee8e8};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x2cc171};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CTargetingPointMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x2cc171:
    return kSM_ToggleActive;
  case 0x12817072:
    return kSM_Activate;
  case 0xf0dee8e8:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CTargetingPointMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x4c91e07d};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xb58d7732};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x7336c105};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CTargetingPointMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x4c91e07d:
    return kSS_Active;
  case 0x7336c105:
    return kSS_Attack;
  case 0xb58d7732:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CTargetingPointMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
    return true;
  default:
    return false;
  }
}

void CTargetingPointMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTargetingPointMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTargetingPointMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CTargetingPointMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTargetingPointMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(CEntityInfoMP1(this, kST_TargetingPoint), EntityGOC()->Placement().mTransform);
}

COMPONENT_CONSTRUCT(CTargetingPointMP1GOC)
COMPONENT_SIZE(CTargetingPointMP1GOC)

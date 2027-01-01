#include "MetroidPrime/Components/CPickupGeneratorMP1GOC.hpp"

#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupGeneratorMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CPickupGeneratorMP1GOC, 0x4ca59eb7)

CPickupGeneratorMP1GOC::CPickupGeneratorMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPickupGeneratorMP1GOC::~CPickupGeneratorMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPickupGeneratorMP1GOC, 0x4ca59eb7)

void CPickupGeneratorMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x25c31c5b:
    OnAction_Deactivate_Legacy(mgr, msg);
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
  case 0x53a31673:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x63cb7895:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xe5e0156f:
    OnAction_SetToZero(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CPickupGeneratorMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                 bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x53a31673};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x25c31c5b};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0xe5e0156f};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x63cb7895};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPickupGeneratorMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                            bool b) const {
  switch (action.mValue) {
  case 0x25c31c5b:
    return kSM_Deactivate;
  case 0x53a31673:
    return kSM_Activate;
  case 0x63cb7895:
    return kSM_ToggleActive;
  case 0xe5e0156f:
    return kSM_SetToZero;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPickupGeneratorMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xb2e5afe7};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xfd337888};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x1152e5c8};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPickupGeneratorMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1152e5c8:
    return kSS_Zero;
  case 0xb2e5afe7:
    return kSS_Active;
  case 0xfd337888:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPickupGeneratorMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Zero:
    return true;
  default:
    return false;
  }
}

void CPickupGeneratorMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CPickupGeneratorMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPickupGeneratorMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPickupGeneratorMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPickupGeneratorMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPickupGeneratorMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(
      CEntityInfoMP1(this, kST_PickupGenerator),
      NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(Properties< SLdrPickupGeneratorMP1 >().mPosition),
      Properties< SLdrPickupGeneratorMP1 >().mFrequency);
}

COMPONENT_CONSTRUCT(CPickupGeneratorMP1GOC)
COMPONENT_SIZE(CPickupGeneratorMP1GOC)

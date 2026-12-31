#include "MetroidPrime/Components/CGeneratorMP1GOC.hpp"

#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGeneratorMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CGeneratorMP1GOC, 0x8ee5d87e)

CGeneratorMP1GOC::CGeneratorMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CGeneratorMP1GOC::~CGeneratorMP1GOC() {}

COMPONENT_TYPE_SOURCE(CGeneratorMP1GOC, 0x8ee5d87e)

void CGeneratorMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x15494612:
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x799391e0:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x99ea1c2c:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0xab440330:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CGeneratorMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x799391e0};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x15494612};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x99ea1c2c};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xab440330};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CGeneratorMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x15494612:
    return kSM_Deactivate;
  case 0x799391e0:
    return kSM_Activate;
  case 0x99ea1c2c:
    return kSM_SetToZero;
  case 0xab440330:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CGeneratorMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x9b8fe745};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xad0743f9};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0xd276253a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CGeneratorMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x9b8fe745:
    return kSS_Active;
  case 0xad0743f9:
    return kSS_Inactive;
  case 0xd276253a:
    return kSS_Zero;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CGeneratorMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Zero:
    return true;
  default:
    return false;
  }
}

void CGeneratorMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGeneratorMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CGeneratorMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGeneratorMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGeneratorMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGeneratorMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrGeneratorMP1& from = Properties< SLdrGeneratorMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_Generator), from.mSpawnCount, from.mNoReuseFollowers,
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(from.mOffset), from.mNoInheritXf,
                  from.mMinScale, from.mMaxScale);
}

COMPONENT_CONSTRUCT(CGeneratorMP1GOC)
COMPONENT_SIZE(CGeneratorMP1GOC)

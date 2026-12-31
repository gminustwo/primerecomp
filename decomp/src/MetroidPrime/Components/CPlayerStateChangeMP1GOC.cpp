#include "MetroidPrime/Components/CPlayerStateChangeMP1GOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrPlayerStateChangeMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CPlayerStateChangeMP1GOC, 0x90905f24)

CPlayerStateChangeMP1GOC::CPlayerStateChangeMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPlayerStateChangeMP1GOC::~CPlayerStateChangeMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPlayerStateChangeMP1GOC, 0x90905f24)

void CPlayerStateChangeMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x6a2db925:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0x9e2a3d39:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xea54b45d:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xfbc641fa:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CPlayerStateChangeMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                   bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xfbc641fa};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xea54b45d};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x6a2db925};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x9e2a3d39};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPlayerStateChangeMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                              bool b) const {
  switch (action.mValue) {
  case 0x6a2db925:
    return kSM_SetToZero;
  case 0x9e2a3d39:
    return kSM_ToggleActive;
  case 0xea54b45d:
    return kSM_Deactivate;
  case 0xfbc641fa:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPlayerStateChangeMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x2a58844a};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xd487da1};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPlayerStateChangeMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xd487da1:
    return kSS_Inactive;
  case 0x2a58844a:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPlayerStateChangeMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CPlayerStateChangeMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerStateChangeMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerStateChangeMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerStateChangeMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CPlayerStateChangeMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerStateChangeMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrPlayerStateChangeMP1& from = Properties< SLdrPlayerStateChangeMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_PlayerStateChange), from.mItemType, from.mItemCount, from.mItemCapacity,
                  CScriptPlayerStateChangeMP1::EControl(from.mControl),
                  CScriptPlayerStateChangeMP1::EControlCommandOption(from.mControlCommandOption));
}

COMPONENT_CONSTRUCT(CPlayerStateChangeMP1GOC)
COMPONENT_SIZE(CPlayerStateChangeMP1GOC)

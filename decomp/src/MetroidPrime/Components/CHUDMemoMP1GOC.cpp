#include "MetroidPrime/Components/CHUDMemoMP1GOC.hpp"

#include "MetroidPrime/CTrilogyUtilMPT.hpp"
#include "MetroidPrime/HUD/CHUDMemoParmsMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHUDMemoMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CHUDMemoMP1GOC, 0x77e59f98)

CHUDMemoMP1GOC::CHUDMemoMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CHUDMemoMP1GOC::~CHUDMemoMP1GOC() {}

COMPONENT_TYPE_SOURCE(CHUDMemoMP1GOC, 0x77e59f98)

void CHUDMemoMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x886ebf6e:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x98ecc5a7:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xcf819152:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xdd3bc9a2:
    OnAction_SetToZero(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CHUDMemoMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xcf819152};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x886ebf6e};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0xdd3bc9a2};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x98ecc5a7};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CHUDMemoMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x886ebf6e:
    return kSM_Deactivate;
  case 0x98ecc5a7:
    return kSM_ToggleActive;
  case 0xcf819152:
    return kSM_Activate;
  case 0xdd3bc9a2:
    return kSM_SetToZero;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CHUDMemoMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xf4c7dacd};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x1bdfeb0b};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CHUDMemoMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1bdfeb0b:
    return kSS_Inactive;
  case 0xf4c7dacd:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CHUDMemoMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CHUDMemoMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CHUDMemoMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CHUDMemoMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CHUDMemoMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CHUDMemoMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  mEntity.clear();
  SetEntityMP1(nullptr);
}

void CHUDMemoMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrHUDMemoMP1& from = Properties< SLdrHUDMemoMP1 >();
  const CHUDMemoParmsMP1 parms(from.mDisplayTime, from.mClearMemoWindow);
  const CEntityInfoMP1 entityInfo(this, kST_HUDMemo);
  const uint message = from.x20_ != 0 ? from.x20_ : CTrilogyUtilMPT::GetLegacyIdFromObjectId(from.mMessage);
  mEntity.emplace(entityInfo, parms, CScriptHUDMemoMP1::EDisplayType(from.mDisplayType), message);
}

COMPONENT_CONSTRUCT(CHUDMemoMP1GOC)
COMPONENT_SIZE(CHUDMemoMP1GOC)

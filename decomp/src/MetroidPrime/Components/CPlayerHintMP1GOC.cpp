#include "MetroidPrime/Components/CPlayerHintMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerHintMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CPlayerHintMP1GOC, 0x23f1e994)

CPlayerHintMP1GOC::CPlayerHintMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CPlayerHintMP1GOC::~CPlayerHintMP1GOC() {}

COMPONENT_TYPE_SOURCE(CPlayerHintMP1GOC, 0x23f1e994)

void CPlayerHintMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x116cd422:
    OnAction_Decrement(mgr, msg);
    break;
  case 0x2dcf41d8:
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
  case 0xb6e7c44e:
    OnAction_Increment(mgr, msg);
    break;
  case 0xd668ccf5:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xe0b02ab7:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CPlayerHintMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xd668ccf5};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xe0b02ab7};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0x116cd422};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0xb6e7c44e};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x2dcf41d8};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CPlayerHintMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x116cd422:
    return kSM_Decrement;
  case 0x2dcf41d8:
    return kSM_ToggleActive;
  case 0xb6e7c44e:
    return kSM_Increment;
  case 0xd668ccf5:
    return kSM_Activate;
  case 0xe0b02ab7:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CPlayerHintMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x1b57e8d2};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xb39cac15};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0x4b804e41};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CPlayerHintMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1b57e8d2:
    return kSS_Active;
  case 0x4b804e41:
    return kSS_Play;
  case 0xb39cac15:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CPlayerHintMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Play:
    return true;
  default:
    return false;
  }
}

void CPlayerHintMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerHintMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerHintMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerHintMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerHintMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CPlayerHintMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CPlayerHintMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrPlayerHintMP1& from = Properties< SLdrPlayerHintMP1 >();
  const int priority = from.mPriority;
  const uint overrideFlags = NTypedefToMP1Type::SLdrFlags7_MP1TypedefToFlags(from.mOverrideFlags);
  mEntity.emplace(CEntityInfoMP1(this, kST_PlayerHint), EntityGOC()->Placement().mTransform, priority, overrideFlags);
}

COMPONENT_CONSTRUCT(CPlayerHintMP1GOC)
COMPONENT_SIZE(CPlayerHintMP1GOC)

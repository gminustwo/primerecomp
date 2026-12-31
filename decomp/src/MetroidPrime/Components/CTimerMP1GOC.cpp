#include "MetroidPrime/Components/CTimerMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTimerMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CTimerMP1GOC, 0x25c6d2a3)

CTimerMP1GOC::CTimerMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CTimerMP1GOC::~CTimerMP1GOC() {}

COMPONENT_TYPE_SOURCE(CTimerMP1GOC, 0x25c6d2a3)

void CTimerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3c6fe8b5:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x43d48cf5:
    OnAction_Reset(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x55193b90:
    OnAction_Start(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x79259fe8:
    OnAction_StopAndReset(mgr, msg);
    break;
  case 0xa4beef34:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xbbdb3ee1:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xd63b8f04:
    OnAction_ResetAndStart(mgr, msg);
    break;
  case 0xef52cf9d:
    OnAction_Stop(mgr, msg);
    break;
  }
}

void CTimerMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CTimerMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xbbdb3ee1};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xa4beef34};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0x43d48cf5};
  case kSM_ResetAndStart:
    return NScriptMsg::EScriptAction{0xd63b8f04};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0x55193b90};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0xef52cf9d};
  case kSM_StopAndReset:
    return NScriptMsg::EScriptAction{0x79259fe8};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x3c6fe8b5};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CTimerMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x3c6fe8b5:
    return kSM_ToggleActive;
  case 0x43d48cf5:
    return kSM_Reset;
  case 0x55193b90:
    return kSM_Start;
  case 0x79259fe8:
    return kSM_StopAndReset;
  case 0xa4beef34:
    return kSM_Deactivate;
  case 0xbbdb3ee1:
    return kSM_Activate;
  case 0xd63b8f04:
    return kSM_ResetAndStart;
  case 0xef52cf9d:
    return kSM_Stop;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CTimerMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x1e37870};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xf513cafb};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0xb0b6a01a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CTimerMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1e37870:
    return kSS_Active;
  case 0xb0b6a01a:
    return kSS_Zero;
  case 0xf513cafb:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CTimerMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Zero:
    return true;
  default:
    return false;
  }
}

void CTimerMP1GOC::OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTimerMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTimerMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTimerMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTimerMP1GOC::OnAction_StopAndReset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTimerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CTimerMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTimerMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTimerMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTimerMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrTimerMP1& properties = Properties< SLdrTimerMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_Timer), properties.mStartTime, properties.mMaxRandDelay, properties.mLoop, properties.mAutoStart,
                  properties.x12_);
}

COMPONENT_CONSTRUCT(CTimerMP1GOC)
COMPONENT_SIZE(CTimerMP1GOC)

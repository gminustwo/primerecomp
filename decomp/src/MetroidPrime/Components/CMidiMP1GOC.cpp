#include "MetroidPrime/Components/CMidiMP1GOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrMidiMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CMidiMP1GOC, 0x3bab18a0)

CMidiMP1GOC::CMidiMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CMidiMP1GOC::~CMidiMP1GOC() {}

COMPONENT_TYPE_SOURCE(CMidiMP1GOC, 0x3bab18a0)

void CMidiMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x27adc801:
    OnAction_Stop(mgr, msg);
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
  case 0x8c8562cf:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xad723e1f:
    OnAction_Play(mgr, msg);
    break;
  case 0xbd407fdb:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xc4b384b8:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CMidiMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xc4b384b8};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xbd407fdb};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0x27adc801};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x8c8562cf};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xad723e1f};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CMidiMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x27adc801:
    return kSM_Stop;
  case 0x8c8562cf:
    return kSM_ToggleActive;
  case 0xad723e1f:
    return kSM_Play;
  case 0xbd407fdb:
    return kSM_Deactivate;
  case 0xc4b384b8:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CMidiMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xd72d7283};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x33a158d3};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CMidiMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x33a158d3:
    return kSS_Inactive;
  case 0xd72d7283:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CMidiMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CMidiMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMidiMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMidiMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMidiMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CMidiMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMidiMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMidiMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrMidiMP1& from = Properties< SLdrMidiMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_Midi), from.mCsng, from.mFadeIn, from.mFadeOut, from.mVolume);
}

COMPONENT_CONSTRUCT(CMidiMP1GOC)
COMPONENT_SIZE(CMidiMP1GOC)

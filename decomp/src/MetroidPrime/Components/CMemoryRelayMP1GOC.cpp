#include "MetroidPrime/Components/CMemoryRelayMP1GOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrMemoryRelayMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CMemoryRelayMP1GOC, 0x1205609a)

CMemoryRelayMP1GOC::CMemoryRelayMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CMemoryRelayMP1GOC::~CMemoryRelayMP1GOC() {}

COMPONENT_TYPE_SOURCE(CMemoryRelayMP1GOC, 0x1205609a)

void CMemoryRelayMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x326ddb0d:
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
  case 0xfaab95a1:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

void CMemoryRelayMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CMemoryRelayMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x326ddb0d};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xfaab95a1};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CMemoryRelayMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                        bool b) const {
  switch (action.mValue) {
  case 0x326ddb0d:
    return kSM_Activate;
  case 0xfaab95a1:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CMemoryRelayMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xe425a59e};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CMemoryRelayMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xe425a59e:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CMemoryRelayMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return true;
  default:
    return false;
  }
}

void CMemoryRelayMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMemoryRelayMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CMemoryRelayMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CMemoryRelayMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrMemoryRelayMP1& from = Properties< SLdrMemoryRelayMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_MemoryRelay), from.mDefaultActive, from.mSkipSendActive, false);
}

COMPONENT_CONSTRUCT(CMemoryRelayMP1GOC)
COMPONENT_SIZE(CMemoryRelayMP1GOC)

#include "MetroidPrime/Components/CAiJumpPointMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAiJumpPointMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CAiJumpPointMP1GOC, 0xefa09db4)

CAiJumpPointMP1GOC::CAiJumpPointMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CAiJumpPointMP1GOC::~CAiJumpPointMP1GOC() {}

COMPONENT_TYPE_SOURCE(CAiJumpPointMP1GOC, 0xefa09db4)

void CAiJumpPointMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x19844706:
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
  case 0x5fd1db77:
    OnAction_Next(mgr, msg);
    break;
  case 0x728011a8:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

void CAiJumpPointMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CAiJumpPointMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x19844706};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x728011a8};
  case kSM_Next:
    return NScriptMsg::EScriptAction{0x5fd1db77};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CAiJumpPointMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x19844706:
    return kSM_Activate;
  case 0x5fd1db77:
    return kSM_Next;
  case 0x728011a8:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CAiJumpPointMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x58905998};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0xb5b31b70};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xad5ae4a8};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CAiJumpPointMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x58905998:
    return kSS_Active;
  case 0xad5ae4a8:
    return kSS_Inactive;
  case 0xb5b31b70:
    return kSS_Arrived;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CAiJumpPointMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CAiJumpPointMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAiJumpPointMP1GOC::OnAction_Next(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAiJumpPointMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAiJumpPointMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CAiJumpPointMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mEntity.emplace(CEntityInfoMP1(this, kST_AIJumpPoint), EntityGOC()->Placement().mTransform,
                  Properties< SLdrAiJumpPointMP1 >().x8_);
}

COMPONENT_CONSTRUCT(CAiJumpPointMP1GOC)
COMPONENT_SIZE(CAiJumpPointMP1GOC)

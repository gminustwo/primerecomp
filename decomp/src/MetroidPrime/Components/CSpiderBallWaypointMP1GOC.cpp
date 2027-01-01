#include "MetroidPrime/Components/CSpiderBallWaypointMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpiderBallWaypointMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CSpiderBallWaypointMP1GOC, 0xc7668e15)

CSpiderBallWaypointMP1GOC::CSpiderBallWaypointMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CSpiderBallWaypointMP1GOC::~CSpiderBallWaypointMP1GOC() {}

COMPONENT_TYPE_SOURCE(CSpiderBallWaypointMP1GOC, 0xc7668e15)

void CSpiderBallWaypointMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x855cf685:
    OnAction_Next(mgr, msg);
    break;
  case 0x8cf59590:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x8f330699:
    OnAction_Follow(mgr, msg);
    break;
  case 0x8fa92cdd:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x97abc5d2:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xca89de27:
    OnAction_Arrived(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CSpiderBallWaypointMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x8fa92cdd};
  case kSM_Arrived:
    return NScriptMsg::EScriptAction{0xca89de27};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x8cf59590};
  case kSM_Follow:
    return NScriptMsg::EScriptAction{0x8f330699};
  case kSM_Next:
    return NScriptMsg::EScriptAction{0x855cf685};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x97abc5d2};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CSpiderBallWaypointMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x855cf685:
    return kSM_Next;
  case 0x8cf59590:
    return kSM_Deactivate;
  case 0x8f330699:
    return kSM_Follow;
  case 0x8fa92cdd:
    return kSM_Activate;
  case 0x97abc5d2:
    return kSM_ToggleActive;
  case 0xca89de27:
    return kSM_Arrived;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CSpiderBallWaypointMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x909137ca};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0xa49eb114};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x50e485e1};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CSpiderBallWaypointMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x50e485e1:
    return kSS_Inactive;
  case 0x909137ca:
    return kSS_Active;
  case 0xa49eb114:
    return kSS_Arrived;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CSpiderBallWaypointMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CSpiderBallWaypointMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CSpiderBallWaypointMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpiderBallWaypointMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpiderBallWaypointMP1GOC::OnAction_Next(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpiderBallWaypointMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpiderBallWaypointMP1GOC::OnAction_Arrived(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpiderBallWaypointMP1GOC::OnAction_Follow(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpiderBallWaypointMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrSpiderBallWaypointMP1& properties = Properties< SLdrSpiderBallWaypointMP1 >();
  const CEntityGOC& entity = *EntityGOC();
  const uint flags = properties.x8_;
  mEntity.emplace(CEntityInfoMP1(this, kST_SpiderBallWaypoint), entity.Placement().mTransform, flags);
}

COMPONENT_CONSTRUCT(CSpiderBallWaypointMP1GOC)
COMPONENT_SIZE(CSpiderBallWaypointMP1GOC)

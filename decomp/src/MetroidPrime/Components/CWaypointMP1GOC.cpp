#include "MetroidPrime/Components/CWaypointMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaypointMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CWaypointMP1GOC, 0x8e4c86ec)

CWaypointMP1GOC::CWaypointMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CWaypointMP1GOC::~CWaypointMP1GOC() {}

COMPONENT_TYPE_SOURCE(CWaypointMP1GOC, 0x8e4c86ec)

void CWaypointMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x24ca86a9:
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
  case 0x5648dc9b:
    OnAction_Arrived(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x5d191757:
    OnAction_Follow(mgr, msg);
    break;
  case 0x961200b0:
    OnAction_Next(mgr, msg);
    break;
  case 0xe7e38fd4:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xf0d20b51:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

void CWaypointMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CWaypointMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x24ca86a9};
  case kSM_Arrived:
    return NScriptMsg::EScriptAction{0x5648dc9b};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xe7e38fd4};
  case kSM_Follow:
    return NScriptMsg::EScriptAction{0x5d191757};
  case kSM_Next:
    return NScriptMsg::EScriptAction{0x961200b0};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xf0d20b51};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CWaypointMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x24ca86a9:
    return kSM_Activate;
  case 0x5648dc9b:
    return kSM_Arrived;
  case 0x5d191757:
    return kSM_Follow;
  case 0x961200b0:
    return kSM_Next;
  case 0xe7e38fd4:
    return kSM_Deactivate;
  case 0xf0d20b51:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CWaypointMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x5ba91702};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0xee441b1b};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xe564cd4b};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CWaypointMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x5ba91702:
    return kSS_Active;
  case 0xe564cd4b:
    return kSS_Inactive;
  case 0xee441b1b:
    return kSS_Arrived;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CWaypointMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CWaypointMP1GOC::OnAction_Arrived(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWaypointMP1GOC::OnAction_Follow(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWaypointMP1GOC::OnAction_Next(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWaypointMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWaypointMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWaypointMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CWaypointMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWaypointMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrWaypointMP1& properties = Properties< SLdrWaypointMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_Waypoint), EntityGOC()->Placement().mTransform, properties.mSpeed,
                  properties.mPause, properties.mPatternTranslate, properties.mPatternOrient, properties.mPatternFit,
                  properties.mBehavior, properties.mBehaviorOrient, properties.mBehaviorModifiers,
                  properties.mAnimation);
}

COMPONENT_CONSTRUCT(CWaypointMP1GOC)
COMPONENT_SIZE(CWaypointMP1GOC)

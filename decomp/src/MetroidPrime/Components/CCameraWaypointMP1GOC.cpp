#include "MetroidPrime/Components/CCameraWaypointMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraWaypointMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CCameraWaypointMP1GOC, 0xf649eec3)

CCameraWaypointMP1GOC::CCameraWaypointMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CCameraWaypointMP1GOC::~CCameraWaypointMP1GOC() {}

COMPONENT_TYPE_SOURCE(CCameraWaypointMP1GOC, 0xf649eec3)

void CCameraWaypointMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x72c9f9f:
    OnAction_Follow(mgr, msg);
    break;
  case 0x138ad8a3:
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
  case 0x608967f4:
    OnAction_Next(mgr, msg);
    break;
  case 0x7434d3da:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x886fdcc5:
    OnAction_Arrived(mgr, msg);
    break;
  case 0xfda6c203:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CCameraWaypointMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg,
                                                                                bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x7434d3da};
  case kSM_Arrived:
    return NScriptMsg::EScriptAction{0x886fdcc5};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xfda6c203};
  case kSM_Follow:
    return NScriptMsg::EScriptAction{0x72c9f9f};
  case kSM_Next:
    return NScriptMsg::EScriptAction{0x608967f4};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x138ad8a3};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CCameraWaypointMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                           bool b) const {
  switch (action.mValue) {
  case 0x72c9f9f:
    return kSM_Follow;
  case 0x138ad8a3:
    return kSM_ToggleActive;
  case 0x608967f4:
    return kSM_Next;
  case 0x7434d3da:
    return kSM_Activate;
  case 0x886fdcc5:
    return kSM_Arrived;
  case 0xfda6c203:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CCameraWaypointMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xf31508fa};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0x1dd9defb};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xd2b67363};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CCameraWaypointMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1dd9defb:
    return kSS_Arrived;
  case 0xd2b67363:
    return kSS_Inactive;
  case 0xf31508fa:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CCameraWaypointMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CCameraWaypointMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraWaypointMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraWaypointMP1GOC::OnAction_Follow(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraWaypointMP1GOC::OnAction_Arrived(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraWaypointMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraWaypointMP1GOC::OnAction_Next(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCameraWaypointMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CCameraWaypointMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrCameraWaypointMP1& properties = Properties< SLdrCameraWaypointMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_CameraWaypoint), EntityGOC()->Placement().mTransform, properties.mHfov,
                  properties.xc_);
}

COMPONENT_CONSTRUCT(CCameraWaypointMP1GOC)
COMPONENT_SIZE(CCameraWaypointMP1GOC)

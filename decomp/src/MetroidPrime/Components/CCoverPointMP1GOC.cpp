#include "MetroidPrime/Components/CCoverPointMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCoverPointMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CCoverPointMP1GOC, 0x2b3ad4b6)

CCoverPointMP1GOC::CCoverPointMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CCoverPointMP1GOC::~CCoverPointMP1GOC() {}

COMPONENT_TYPE_SOURCE(CCoverPointMP1GOC, 0x2b3ad4b6)

void CCoverPointMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x6b95886:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xd02b7b0:
    OnAction_Next(mgr, msg);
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
  case 0xa6bb3808:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CCoverPointMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xa6bb3808};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x6b95886};
  case kSM_Next:
    return NScriptMsg::EScriptAction{0xd02b7b0};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CCoverPointMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x6b95886:
    return kSM_Deactivate;
  case 0xd02b7b0:
    return kSM_Next;
  case 0xa6bb3808:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CCoverPointMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xa2ddb1a9};
  case kSS_Arrived:
    return NScriptMsg::EScriptEvent{0xf690a1e2};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xf66c49b7};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x3183f2d3};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CCoverPointMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x3183f2d3:
    return kSS_Retreat;
  case 0xa2ddb1a9:
    return kSS_Active;
  case 0xf66c49b7:
    return kSS_Inactive;
  case 0xf690a1e2:
    return kSS_Arrived;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CCoverPointMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Arrived:
  case kSS_Inactive:
  case kSS_Retreat:
    return true;
  default:
    return false;
  }
}

void CCoverPointMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCoverPointMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CCoverPointMP1GOC::OnAction_Next(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCoverPointMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CCoverPointMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrCoverPointMP1& properties = Properties< SLdrCoverPointMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_CoverPoint), EntityGOC()->Placement().mTransform, properties.mFlags,
                  properties.mCrouch, properties.mHorizontalAngle, properties.mVerticalAngle, properties.mCoverTime);
}

COMPONENT_CONSTRUCT(CCoverPointMP1GOC)
COMPONENT_SIZE(CCoverPointMP1GOC)

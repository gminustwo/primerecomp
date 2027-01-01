#include "MetroidPrime/Components/CTeamAiMgrMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTeamAiMgrMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CTeamAiMgrMP1GOC, 0xc30c5758)

CTeamAiMgrMP1GOC::CTeamAiMgrMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CTeamAiMgrMP1GOC::~CTeamAiMgrMP1GOC() {}

COMPONENT_TYPE_SOURCE(CTeamAiMgrMP1GOC, 0xc30c5758)

void CTeamAiMgrMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xa695eeb2:
    OnAction_Play(mgr, msg);
    break;
  case 0xaaae0fae:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xb7edb544:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xbdac3464:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CTeamAiMgrMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xbdac3464};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xaaae0fae};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xb7edb544};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xa695eeb2};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CTeamAiMgrMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0xa695eeb2:
    return kSM_Play;
  case 0xaaae0fae:
    return kSM_Deactivate;
  case 0xb7edb544:
    return kSM_ToggleActive;
  case 0xbdac3464:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CTeamAiMgrMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xcd33ffff};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xaf4f0103};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0x25c814e8};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CTeamAiMgrMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x25c814e8:
    return kSS_Play;
  case 0xaf4f0103:
    return kSS_Inactive;
  case 0xcd33ffff:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CTeamAiMgrMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Play:
    return true;
  default:
    return false;
  }
}

void CTeamAiMgrMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTeamAiMgrMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTeamAiMgrMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTeamAiMgrMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CTeamAiMgrMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CTeamAiMgrMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrTeamAiMgrMP1& properties = Properties< SLdrTeamAiMgrMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_TeamAIMgr), 
                  CScriptTeamAiMgrDataMP1(properties.mAiCount, properties.mMeleeCount, properties.mProjectileCount,
                                          properties.mUnknownCount, properties.mMaxMeleeAttackerCount,
                                          properties.mMaxProjectileAttackerCount,
                                          CScriptTeamAiMgrDataMP1::ETeamFormation(properties.mPositionMode),
                                          properties.mMeleeTimeInterval, properties.mProjectileTimeInterval));
}

COMPONENT_CONSTRUCT(CTeamAiMgrMP1GOC)
COMPONENT_SIZE(CTeamAiMgrMP1GOC)

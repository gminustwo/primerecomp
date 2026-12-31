#include "MetroidPrime/Components/CRoomAcousticsMP1GOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrRoomAcousticsMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CRoomAcousticsMP1GOC, 0xcd695064)

CRoomAcousticsMP1GOC::CRoomAcousticsMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CRoomAcousticsMP1GOC::~CRoomAcousticsMP1GOC() {}

COMPONENT_TYPE_SOURCE(CRoomAcousticsMP1GOC, 0xcd695064)

void CRoomAcousticsMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x80642fab:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x8d796fd3:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xcf67c9c8:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CRoomAcousticsMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x8d796fd3};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xcf67c9c8};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x80642fab};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CRoomAcousticsMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action,
                                                                          bool b) const {
  switch (action.mValue) {
  case 0x80642fab:
    return kSM_ToggleActive;
  case 0x8d796fd3:
    return kSM_Activate;
  case 0xcf67c9c8:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CRoomAcousticsMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x9e760319};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x17d3c8e6};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CRoomAcousticsMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x17d3c8e6:
    return kSS_Inactive;
  case 0x9e760319:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CRoomAcousticsMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CRoomAcousticsMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CRoomAcousticsMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRoomAcousticsMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRoomAcousticsMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CRoomAcousticsMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrRoomAcousticsMP1& from = Properties< SLdrRoomAcousticsMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_RoomAcoustics), from.mVolScale, from.mRevHi, from.mRevHiDis,
                  from.mRevHiColoration, from.mRevHiMix, from.mRevHiTime, from.mRevHiDamping, from.mRevHiPreDelay,
                  from.mRevHiCrosstalk, from.mChorus, from.mBaseDelay, from.mVariation, from.mPeriod, from.mRevStd,
                  from.mRevStdDis, from.mRevStdColoration, from.mRevStdMix, from.mRevStdTime, from.mRevStdDamping,
                  from.mRevStdPreDelay, from.mDelay, from.mDelayL, from.mDelayR, from.mDelayS, from.mFeedbackL,
                  from.mFeedbackR, from.mFeedbackS, from.mOutputL, from.mOutputR, from.mOutputS);
}

COMPONENT_CONSTRUCT(CRoomAcousticsMP1GOC)
COMPONENT_SIZE(CRoomAcousticsMP1GOC)

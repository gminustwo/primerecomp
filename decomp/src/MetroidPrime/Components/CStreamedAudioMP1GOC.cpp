#include "MetroidPrime/Components/CStreamedAudioMP1GOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrStreamedAudioMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CStreamedAudioMP1GOC, 0x7e1f2807)

CStreamedAudioMP1GOC::CStreamedAudioMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CStreamedAudioMP1GOC::~CStreamedAudioMP1GOC() {}

COMPONENT_TYPE_SOURCE(CStreamedAudioMP1GOC, 0x7e1f2807)

void CStreamedAudioMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x244c3585:
    OnAction_Stop(mgr, msg);
    break;
  case 0x3132adcc:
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
  case 0x5c71a9e1:
    OnAction_Increment(mgr, msg);
    break;
  case 0x788454d0:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xa377aeea:
    OnAction_Play(mgr, msg);
    break;
  case 0xbfad2707:
    OnAction_Decrement(mgr, msg);
    break;
  case 0xfd9ab678:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CStreamedAudioMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xfd9ab678};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x788454d0};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0xbfad2707};
  case kSM_Increment:
    return NScriptMsg::EScriptAction{0x5c71a9e1};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0x244c3585};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x3132adcc};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xa377aeea};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CStreamedAudioMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x244c3585:
    return kSM_Stop;
  case 0x3132adcc:
    return kSM_ToggleActive;
  case 0x5c71a9e1:
    return kSM_Increment;
  case 0x788454d0:
    return kSM_Deactivate;
  case 0xa377aeea:
    return kSM_Play;
  case 0xbfad2707:
    return kSM_Decrement;
  case 0xfd9ab678:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CStreamedAudioMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xe5a0d82};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xa2b26f08};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CStreamedAudioMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0xe5a0d82:
    return kSS_Active;
  case 0xa2b26f08:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CStreamedAudioMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
    return true;
  default:
    return false;
  }
}

void CStreamedAudioMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CStreamedAudioMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CStreamedAudioMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CStreamedAudioMP1GOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CStreamedAudioMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CStreamedAudioMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CStreamedAudioMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CStreamedAudioMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CStreamedAudioMP1GOC)

CGameObjectComponent* LoadStreamedAudioMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  return NScriptLoader::ConstructComponent< CStreamedAudioMP1GOC >(in, info);
}

void CStreamedAudioMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrStreamedAudioMP1& properties = Properties< SLdrStreamedAudioMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_StreamedAudio), properties.mFileName, properties.mNoStopOnDeactivate,
                  properties.mFadeIn, properties.mFadeOut, properties.mVolume, properties.x2c_ == 0, properties.mMusic,
                  properties.x32_);
}


#include "MetroidPrime/Components/CActorKeyframeMP1GOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrActorKeyframeMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CActorKeyframeMP1GOC, 0x3ce6630a)

CActorKeyframeMP1GOC::CActorKeyframeMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CActorKeyframeMP1GOC::~CActorKeyframeMP1GOC() {}

COMPONENT_TYPE_SOURCE(CActorKeyframeMP1GOC, 0x3ce6630a)

void CActorKeyframeMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x26a2a938:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x41967a0e:
    OnAction_Action(mgr, msg);
    break;
  case 0x4368b58f:
    OnAction_Activate_Legacy(mgr, msg);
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
  case 0xb39da854:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CActorKeyframeMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x4368b58f};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x26a2a938};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xb39da854};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0x41967a0e};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CActorKeyframeMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x26a2a938:
    return kSM_Deactivate;
  case 0x41967a0e:
    return kSM_Action;
  case 0x4368b58f:
    return kSM_Activate;
  case 0xb39da854:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CActorKeyframeMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x9e17a0dd};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x4a2ede6b};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0x5ecf35d};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CActorKeyframeMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x5ecf35d:
    return kSS_Play;
  case 0x4a2ede6b:
    return kSS_Inactive;
  case 0x9e17a0dd:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CActorKeyframeMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Play:
    return true;
  default:
    return false;
  }
}

void CActorKeyframeMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorKeyframeMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorKeyframeMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CActorKeyframeMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorKeyframeMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorKeyframeMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrActorKeyframeMP1& properties = Properties< SLdrActorKeyframeMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_ActorKeyframe), CStringHashedCase(properties.mAnimation),
                  properties.mLooping, properties.mLifetime, false, uint(properties.mFadeOut), properties.mPlaybackRate);
}

COMPONENT_SIZE(CActorKeyframeMP1GOC)

CGameObjectComponent* LoadActorKeyframeMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrActorKeyframeMP1& from = static_cast< const SLdrActorKeyframeMP1& >(*info.mProperties);
  if (from.mAnimation.empty()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CActorKeyframeMP1GOC >(in, info);
}

#include "MetroidPrime/Components/CActorRotateMP1GOC.hpp"

#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorRotateMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CActorRotateMP1GOC, 0x3391e02b)

CActorRotateMP1GOC::CActorRotateMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CActorRotateMP1GOC::~CActorRotateMP1GOC() {}

COMPONENT_TYPE_SOURCE(CActorRotateMP1GOC, 0x3391e02b)

void CActorRotateMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3903dfff:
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
  case 0xae071ddd:
    OnAction_Next(mgr, msg);
    break;
  case 0xbdca08a0:
    OnAction_Action(mgr, msg);
    break;
  case 0xd3be0c31:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xff35386c:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CActorRotateMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x3903dfff};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xd3be0c31};
  case kSM_Next:
    return NScriptMsg::EScriptAction{0xae071ddd};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xff35386c};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xbdca08a0};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CActorRotateMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x3903dfff:
    return kSM_Activate;
  case 0xae071ddd:
    return kSM_Next;
  case 0xbdca08a0:
    return kSM_Action;
  case 0xd3be0c31:
    return kSM_Deactivate;
  case 0xff35386c:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CActorRotateMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x81c23904};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xa1821bdc};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0xf51372f2};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CActorRotateMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x81c23904:
    return kSS_Active;
  case 0xa1821bdc:
    return kSS_Inactive;
  case 0xf51372f2:
    return kSS_Play;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CActorRotateMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Play:
    return true;
  default:
    return false;
  }
}

void CActorRotateMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CActorRotateMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorRotateMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorRotateMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorRotateMP1GOC::OnAction_Next(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorRotateMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CActorRotateMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrActorRotateMP1& properties = Properties< SLdrActorRotateMP1 >();
  mEntity.emplace(CEntityInfoMP1(this, kST_ActorRotate),
                  NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mRotation), properties.mMaxTime,
                  properties.mUpdateActors, properties.mUpdateOnCreation, properties.x1a_);
}

COMPONENT_CONSTRUCT(CActorRotateMP1GOC)
COMPONENT_SIZE(CActorRotateMP1GOC)

#include "MetroidPrime/Components/CFlyingPirateMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlyingPirateMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CFlyingPirateMP1GOC, 0x6cfa6902)

CFlyingPirateMP1GOC::CFlyingPirateMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CFlyingPirateMP1GOC::~CFlyingPirateMP1GOC() {}

COMPONENT_TYPE_SOURCE(CFlyingPirateMP1GOC, 0x6cfa6902)

void CFlyingPirateMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x97dbe1f:
    OnAction_Play(mgr, msg);
    break;
  case 0x1d90d363:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x2f77e39c:
    OnAction_Start(mgr, msg);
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
  case 0x5c1f89cd:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x70aa97ac:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0x9e28ef7b:
    OnAction_Alert(mgr, msg);
    break;
  case 0xba3c3a98:
    OnAction_Action(mgr, msg);
    break;
  case 0xc588e48b:
    OnAction_Stop(mgr, msg);
    break;
  case 0xec6701b2:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CFlyingPirateMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x1d90d363};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xec6701b2};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x70aa97ac};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0x2f77e39c};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0xc588e48b};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x5c1f89cd};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xba3c3a98};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x97dbe1f};
  case kSM_Alert:
    return NScriptMsg::EScriptAction{0x9e28ef7b};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CFlyingPirateMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x97dbe1f:
    return kSM_Play;
  case 0x1d90d363:
    return kSM_Activate;
  case 0x2f77e39c:
    return kSM_Start;
  case 0x5c1f89cd:
    return kSM_ToggleActive;
  case 0x70aa97ac:
    return kSM_SetToZero;
  case 0x9e28ef7b:
    return kSM_Alert;
  case 0xba3c3a98:
    return kSM_Action;
  case 0xc588e48b:
    return kSM_Stop;
  case 0xec6701b2:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CFlyingPirateMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x451fcda};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x8f787281};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x7ab964e8};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x6c07dba6};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x9f6d26d9};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xb218fecf};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0xf61cbd9f};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xd207d16a};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x8171c12b};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0xff180042};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CFlyingPirateMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x451fcda:
    return kSS_Active;
  case 0x6c07dba6:
    return kSS_Retreat;
  case 0x7ab964e8:
    return kSS_Attack;
  case 0x8171c12b:
    return kSS_AboutToMassivelyDie;
  case 0x8f787281:
    return kSS_Inactive;
  case 0x9f6d26d9:
    return kSS_Patrol;
  case 0xb218fecf:
    return kSS_Dead;
  case 0xd207d16a:
    return kSS_DeathRattle;
  case 0xf61cbd9f:
    return kSS_MassiveDeath;
  case 0xff180042:
    return kSS_Damage;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CFlyingPirateMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_Damage:
    return true;
  default:
    return false;
  }
}

void CFlyingPirateMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlyingPirateMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlyingPirateMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlyingPirateMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlyingPirateMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlyingPirateMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlyingPirateMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlyingPirateMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CFlyingPirateMP1GOC::OnAction_Alert(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlyingPirateMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CFlyingPirateMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrFlyingPirateMP1& properties = Properties< SLdrFlyingPirateMP1 >();
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(mgr, CEntityInfoMP1(this, kST_FlyingPirate), EntityGOC()->Placement().mTransform,
                  model, actor,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  properties);
}

COMPONENT_SIZE(CFlyingPirateMP1GOC)

CGameObjectComponent* LoadFlyingPirateMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrFlyingPirateMP1& from = static_cast< const SLdrFlyingPirateMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CFlyingPirateMP1GOC >(in, info);
}

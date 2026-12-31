#include "MetroidPrime/Components/CElitePirateMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrElitePirateMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CElitePirateMP1GOC, 0xf4326a02)

CElitePirateMP1GOC::CElitePirateMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CElitePirateMP1GOC, 0xf4326a02)

void CElitePirateMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x68414640:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x8a8932c0:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x951a76a2:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xd9e16f2d:
    OnAction_Play(mgr, msg);
    break;
  case 0xf3c69d91:
    OnAction_Alert(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CElitePirateMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x68414640};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x8a8932c0};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x951a76a2};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xd9e16f2d};
  case kSM_Alert:
    return NScriptMsg::EScriptAction{0xf3c69d91};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CElitePirateMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x68414640:
    return kSM_Activate;
  case 0x8a8932c0:
    return kSM_Deactivate;
  case 0x951a76a2:
    return kSM_ToggleActive;
  case 0xd9e16f2d:
    return kSM_Play;
  case 0xf3c69d91:
    return kSM_Alert;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CElitePirateMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xee2a7375};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x16cdcace};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0x14c0666b};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x26bab10a};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x7d5003fd};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x2afff9ec};
  case kSS_CameraPath:
    return NScriptMsg::EScriptEvent{0xde4a7833};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x9a8b6b96};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0xa595fd8a};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x4058c69};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x1358d2b};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CElitePirateMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1358d2b:
    return kSS_Damage;
  case 0x4058c69:
    return kSS_AboutToMassivelyDie;
  case 0x14c0666b:
    return kSS_Zero;
  case 0x16cdcace:
    return kSS_Inactive;
  case 0x26bab10a:
    return kSS_Retreat;
  case 0x2afff9ec:
    return kSS_Dead;
  case 0x7d5003fd:
    return kSS_Patrol;
  case 0x9a8b6b96:
    return kSS_MassiveDeath;
  case 0xa595fd8a:
    return kSS_DeathRattle;
  case 0xde4a7833:
    return kSS_CameraPath;
  case 0xee2a7375:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CElitePirateMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Zero:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_CameraPath:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_Damage:
    return true;
  default:
    return false;
  }
}

void CElitePirateMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CElitePirateMP1GOC::OnAction_Alert(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CElitePirateMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CElitePirateMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CElitePirateMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CElitePirateMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CElitePirateMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrElitePirateMP1& properties = Properties< SLdrElitePirateMP1 >();
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.x218_);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_ElitePirate), EntityGOC()->Placement().mTransform,
                  model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  actor, CElitePirateDataMP1(properties));
}

COMPONENT_SIZE(CElitePirateMP1GOC)

CGameObjectComponent* LoadElitePirateMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrElitePirateMP1& from = static_cast< const SLdrElitePirateMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CElitePirateMP1GOC >(in, info);
}

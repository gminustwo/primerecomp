#include "MetroidPrime/Components/CAtomicAlphaMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAtomicAlphaMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CAtomicAlphaMP1GOC, 0x61653ed2)

CAtomicAlphaMP1GOC::CAtomicAlphaMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CAtomicAlphaMP1GOC, 0x61653ed2)

void CAtomicAlphaMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7563f377:
    OnAction_Play(mgr, msg);
    break;
  case 0x99773094:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x9f78822c:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xe2d55344:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CAtomicAlphaMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xe2d55344};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x99773094};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x9f78822c};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x7563f377};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CAtomicAlphaMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x7563f377:
    return kSM_Play;
  case 0x99773094:
    return kSM_Deactivate;
  case 0x9f78822c:
    return kSM_ToggleActive;
  case 0xe2d55344:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CAtomicAlphaMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xa54c7aaf};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x531cde10};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x430a5fe};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xcb714516};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x46c2b4b1};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x65943c6c};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x1c53c501};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0xf3c6b339};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CAtomicAlphaMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x430a5fe:
    return kSS_Patrol;
  case 0x1c53c501:
    return kSS_AboutToMassivelyDie;
  case 0x46c2b4b1:
    return kSS_MassiveDeath;
  case 0x531cde10:
    return kSS_Inactive;
  case 0x65943c6c:
    return kSS_DeathRattle;
  case 0xa54c7aaf:
    return kSS_Active;
  case 0xcb714516:
    return kSS_Dead;
  case 0xf3c6b339:
    return kSS_Damage;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CAtomicAlphaMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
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

void CAtomicAlphaMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAtomicAlphaMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAtomicAlphaMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAtomicAlphaMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAtomicAlphaMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CAtomicAlphaMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrAtomicAlphaMP1& properties = Properties< SLdrAtomicAlphaMP1 >();
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_AtomicAlpha), EntityGOC()->Placement().mTransform,
                  model, actor,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  properties.mBombWeapon,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mBombDamage),
                  properties.mBombDropDelay, properties.mModel, properties.mBombReappearDelay,
                  properties.mBombReappearTime, properties.mInvisible,
                  properties.mApplyBeamAttraction);
}

COMPONENT_SIZE(CAtomicAlphaMP1GOC)

CGameObjectComponent* LoadAtomicAlphaMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrAtomicAlphaMP1& from = static_cast< const SLdrAtomicAlphaMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CAtomicAlphaMP1GOC >(in, info);
}

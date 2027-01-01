#include "MetroidPrime/Components/CAEnergyBallMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAEnergyBallMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CAEnergyBallMP1GOC, 0xae09e5e2)

CAEnergyBallMP1GOC::CAEnergyBallMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CAEnergyBallMP1GOC::~CAEnergyBallMP1GOC() {}

COMPONENT_TYPE_SOURCE(CAEnergyBallMP1GOC, 0xae09e5e2)

void CAEnergyBallMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x5a23d796:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x8a21ab2b:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x8e5b1ef9:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x8fa24684:
    OnAction_Play(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CAEnergyBallMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x5a23d796};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x8a21ab2b};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x8e5b1ef9};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x8fa24684};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CAEnergyBallMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x5a23d796:
    return kSM_Activate;
  case 0x8a21ab2b:
    return kSM_Deactivate;
  case 0x8e5b1ef9:
    return kSM_ToggleActive;
  case 0x8fa24684:
    return kSM_Play;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CAEnergyBallMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x98e60375};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x64a51d7e};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x16dbfdf};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0xb9112de};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x7fbc8d75};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x8c53fc7d};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x6845fdce};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x47628ff7};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CAEnergyBallMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x16dbfdf:
    return kSS_Patrol;
  case 0xb9112de:
    return kSS_Dead;
  case 0x47628ff7:
    return kSS_Damage;
  case 0x64a51d7e:
    return kSS_Inactive;
  case 0x6845fdce:
    return kSS_AboutToMassivelyDie;
  case 0x7fbc8d75:
    return kSS_MassiveDeath;
  case 0x8c53fc7d:
    return kSS_DeathRattle;
  case 0x98e60375:
    return kSS_Active;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CAEnergyBallMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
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

void CAEnergyBallMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAEnergyBallMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CAEnergyBallMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAEnergyBallMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAEnergyBallMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAEnergyBallMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrAEnergyBallMP1& properties = Properties< SLdrAEnergyBallMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const CDamageInfoMP1 damage = NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x370_);
  const CObjectId frozen1 = properties.x300_;
  const CObjectId frozen2 = properties.x310_;
  const CObjectId frozen3 = properties.x320_;
  const CObjectId frozen4 = properties.x330_;
  const SPlayerFrozenStateDataShip1 frozen(frozen1, frozen2, frozen3, frozen4);
  const CDamageInfoMP1 secondDamage = NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.x398_);
  mEntity.emplace(CEntityInfoMP1(this, kST_EnergyBall), EntityGOC()->Placement().mTransform, model, actor,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  CEnergyBallMP1::EBallType(properties.x3c0_), properties.x3c4_, damage, properties.x3c8_, frozen,
                  properties.x340_, properties.x350_, properties.x3cc_, properties.x3d0_, properties.x360_,
                  secondDamage, properties.x3d4_);
}

COMPONENT_SIZE(CAEnergyBallMP1GOC)

CGameObjectComponent* LoadAEnergyBallMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrAEnergyBallMP1& from = static_cast< const SLdrAEnergyBallMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CAEnergyBallMP1GOC >(in, info);
}

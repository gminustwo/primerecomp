#include "MetroidPrime/Components/CWarWaspMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWarWaspMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CWarWaspMP1GOC, 0xb6e36fd4)

CWarWaspMP1GOC::CWarWaspMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CWarWaspMP1GOC::~CWarWaspMP1GOC() {}

COMPONENT_TYPE_SOURCE(CWarWaspMP1GOC, 0xb6e36fd4)

void CWarWaspMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x12ee96e3:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x22b597d0:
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
  case 0xacd130e8:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xbe54a261:
    OnAction_Play(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CWarWaspMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x22b597d0};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x12ee96e3};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xacd130e8};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xbe54a261};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CWarWaspMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x12ee96e3:
    return kSM_Deactivate;
  case 0x22b597d0:
    return kSM_Activate;
  case 0xacd130e8:
    return kSM_ToggleActive;
  case 0xbe54a261:
    return kSM_Play;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CWarWaspMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x95561158};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x8944e47c};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x3f63ad3a};
  case kSS_CloseIn:
    return NScriptMsg::EScriptEvent{0xd0ca016f};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x9f7d61b};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x46537230};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x57c251d};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0x4dcf7cae};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0xf53069b};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x16ef47c3};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0xd177e2e9};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CWarWaspMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x57c251d:
    return kSS_Dead;
  case 0x9f7d61b:
    return kSS_Retreat;
  case 0xf53069b:
    return kSS_MassiveDeath;
  case 0x16ef47c3:
    return kSS_DeathRattle;
  case 0x3f63ad3a:
    return kSS_Attack;
  case 0x46537230:
    return kSS_Patrol;
  case 0x4dcf7cae:
    return kSS_DeactivateState;
  case 0x8944e47c:
    return kSS_Inactive;
  case 0x95561158:
    return kSS_Active;
  case 0xd0ca016f:
    return kSS_CloseIn;
  case 0xd177e2e9:
    return kSS_AboutToMassivelyDie;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CWarWaspMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_CloseIn:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_DeactivateState:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
    return true;
  default:
    return false;
  }
}

void CWarWaspMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWarWaspMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWarWaspMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CWarWaspMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CWarWaspMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CWarWaspMP1GOC)

CGameObjectComponent* LoadWarWaspMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrWarWaspMP1& from = static_cast< const SLdrWarWaspMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CWarWaspMP1GOC >(in, info);
}

void CWarWaspMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrWarWaspMP1& properties = Properties< SLdrWarWaspMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_WarWasp), EntityGOC()->Placement().mTransform, model,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  CPatternedMP1::EFlavorType(properties.mFlavor), CPatternedMP1::EColliderType(properties.x384_),
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mContactDamage), actor,
                  properties.mProjectileWeapon,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage),
                  properties.mProjectileVisorParticle, properties.mProjectileVisorSfx);
}


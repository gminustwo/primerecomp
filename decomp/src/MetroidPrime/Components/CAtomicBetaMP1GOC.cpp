#include "MetroidPrime/Components/CAtomicBetaMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAtomicBetaMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CAtomicBetaMP1GOC, 0x87412090)

CAtomicBetaMP1GOC::CAtomicBetaMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

COMPONENT_TYPE_SOURCE(CAtomicBetaMP1GOC, 0x87412090)

void CAtomicBetaMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xdcca30ad:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xe41d96f1:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0xf7a988dd:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CAtomicBetaMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0xe41d96f1};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xf7a988dd};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xdcca30ad};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CAtomicBetaMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0xdcca30ad:
    return kSM_ToggleActive;
  case 0xe41d96f1:
    return kSM_Activate;
  case 0xf7a988dd:
    return kSM_Deactivate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CAtomicBetaMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xc6bcd5b3};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x6f48dbcf};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0x2d251d21};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x948270e9};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0xd1cce5a3};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x7474dc07};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x91743056};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x1495e34a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CAtomicBetaMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x1495e34a:
    return kSS_Damage;
  case 0x2d251d21:
    return kSS_Patrol;
  case 0x6f48dbcf:
    return kSS_Inactive;
  case 0x7474dc07:
    return kSS_DeathRattle;
  case 0x91743056:
    return kSS_AboutToMassivelyDie;
  case 0x948270e9:
    return kSS_Dead;
  case 0xc6bcd5b3:
    return kSS_Active;
  case 0xd1cce5a3:
    return kSS_MassiveDeath;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CAtomicBetaMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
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

void CAtomicBetaMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CAtomicBetaMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAtomicBetaMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAtomicBetaMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CAtomicBetaMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrAtomicBetaMP1& properties = Properties< SLdrAtomicBetaMP1 >();
  const CAnimationParametersMP1 animation = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      properties.mPatterned.mAnimSet);
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      properties.mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_AtomicBeta), EntityGOC()->Placement().mTransform, model,
                  actor,
                  NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned),
                  properties.mElectricId, properties.mWeaponId,
                  NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage),
                  properties.mParticleId, properties.mBeamFadeSpeed, properties.mBeamRadius,
                  properties.mBeamDamageInterval, properties.mMoveSpeed,
                  NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mVulnerability),
                  properties.mMinSpeed, properties.mMaxSpeed, properties.mSpeedStep,
                  properties.x330_, properties.x340_, properties.x350_);
}

COMPONENT_SIZE(CAtomicBetaMP1GOC)

CGameObjectComponent* LoadAtomicBetaMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrAtomicBetaMP1& from = static_cast< const SLdrAtomicBetaMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CAtomicBetaMP1GOC >(in, info);
}

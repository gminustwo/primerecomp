#include "MetroidPrime/Components/CSpacePirateMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpacePirateMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/optional_object.hpp"

COMPONENT_CASTS_SOURCE(CSpacePirateMP1GOC, 0xeb1f342)

// The names are guesses.
static const NScriptMsg::EScriptLink skCloakDrivers = {0x75c527a8};
static const EComponentInterfaceType skMaterialVariableDriverInterface = EComponentInterfaceType(0xe1684060);

CSpacePirateMP1GOC::CSpacePirateMP1GOC(SGOComponentInfo& info) : IMP1EntityBaseGOC(info) {}

CSpacePirateMP1GOC::~CSpacePirateMP1GOC() {}

COMPONENT_TYPE_SOURCE(CSpacePirateMP1GOC, 0xeb1f342)

void CSpacePirateMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x964efb5:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x167036ca:
    OnAction_Stop(mgr, msg);
    break;
  case 0x3639bd8f:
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
  case 0x6136fb3a:
    OnAction_Action(mgr, msg);
    break;
  case 0x779b0a1f:
    OnAction_Alert(mgr, msg);
    break;
  case 0x8b9b64f3:
    OnAction_Play(mgr, msg);
    break;
  case 0x8d0e8b05:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0xa88566e0:
    OnAction_Decrement(mgr, msg);
    break;
  case 0xc10f606b:
    OnAction_Start(mgr, msg);
    break;
  case 0xe2352713:
    OnAction_ToggleActive(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CSpacePirateMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x3639bd8f};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x964efb5};
  case kSM_Decrement:
    return NScriptMsg::EScriptAction{0xa88566e0};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x8d0e8b05};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0xc10f606b};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0x167036ca};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0xe2352713};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0x6136fb3a};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x8b9b64f3};
  case kSM_Alert:
    return NScriptMsg::EScriptAction{0x779b0a1f};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CSpacePirateMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x964efb5:
    return kSM_Deactivate;
  case 0x167036ca:
    return kSM_Stop;
  case 0x3639bd8f:
    return kSM_Activate;
  case 0x6136fb3a:
    return kSM_Action;
  case 0x779b0a1f:
    return kSM_Alert;
  case 0x8b9b64f3:
    return kSM_Play;
  case 0x8d0e8b05:
    return kSM_SetToZero;
  case 0xa88566e0:
    return kSM_Decrement;
  case 0xc10f606b:
    return kSM_Start;
  case 0xe2352713:
    return kSM_ToggleActive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CSpacePirateMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x5b586aa8};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x98d9b6e3};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0xa990aac2};
  case kSS_Retreat:
    return NScriptMsg::EScriptEvent{0x45daa75a};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xb410ebb0};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x1099f396};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0xbbb14e48};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x8da5cd72};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x16b865b9};
  case kSS_AboutToMassivelyDie:
    return NScriptMsg::EScriptEvent{0x106604f9};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x80a11a3b};
  case kSS_MassiveFrozenDeath:
    return NScriptMsg::EScriptEvent{0x67f5f436};
  case kSS_Modify:
    return NScriptMsg::EScriptEvent{0xaf7e0bc8};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CSpacePirateMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x106604f9:
    return kSS_AboutToMassivelyDie;
  case 0x1099f396:
    return kSS_Dead;
  case 0x16b865b9:
    return kSS_DeathRattle;
  case 0x45daa75a:
    return kSS_Retreat;
  case 0x5b586aa8:
    return kSS_Active;
  case 0x67f5f436:
    return kSS_MassiveFrozenDeath;
  case 0x80a11a3b:
    return kSS_Damage;
  case 0x8da5cd72:
    return kSS_MassiveDeath;
  case 0x98d9b6e3:
    return kSS_Inactive;
  case 0xa990aac2:
    return kSS_Attack;
  case 0xaf7e0bc8:
    return kSS_Modify;
  case 0xb410ebb0:
    return kSS_Patrol;
  case 0xbbb14e48:
    return kSS_Play;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CSpacePirateMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_Retreat:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_Play:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_AboutToMassivelyDie:
  case kSS_Damage:
  case kSS_MassiveFrozenDeath:
  case kSS_Modify:
    return true;
  default:
    return false;
  }
}

void CSpacePirateMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpacePirateMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpacePirateMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CSpacePirateMP1GOC::OnAction_Alert(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpacePirateMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpacePirateMP1GOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpacePirateMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpacePirateMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpacePirateMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpacePirateMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpacePirateMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CSpacePirateMP1GOC)

CGameObjectComponent* LoadSpacePirateMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrSpacePirateMP1& from = static_cast< const SLdrSpacePirateMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CSpacePirateMP1GOC >(in, info);
}

NGOCIter::CLinkedComponentRange
CSpacePirateMP1GOC::GetLinkedCloakMaterialVariableDrivers(const CStateManagerObject& objects) const {
  return LinkedComponentRange(objects, skCloakDrivers, skMaterialVariableDriverInterface, nullptr);
}

void CSpacePirateMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  // A trooper looks like the beam that hurts it.
  rstl::optional_object< rstl::string > trooper;
  if ((Properties< SLdrSpacePirateMP1 >().mFlags & 0x40000) != 0) {
    const CDamageVulnerabilityMP1 vulnerability = NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(
        Properties< SLdrSpacePirateMP1 >().mPatterned.mVulnerability);
    if (vulnerability.WeaponHurts(CWeaponModeMP1(kWT_Plasma), CDamageVulnerabilityMP1::kRD_No)) {
      trooper = rstl::string_l("plasma_trooper");
    } else if (vulnerability.WeaponHurts(CWeaponModeMP1(kWT_Ice), CDamageVulnerabilityMP1::kRD_No)) {
      trooper = rstl::string_l("ice_trooper");
    } else if (vulnerability.WeaponHurts(CWeaponModeMP1(kWT_Power), CDamageVulnerabilityMP1::kRD_No)) {
      trooper = rstl::string_l("power_trooper");
    } else if (vulnerability.WeaponHurts(CWeaponModeMP1(kWT_Wave), CDamageVulnerabilityMP1::kRD_No)) {
      trooper = rstl::string_l("wave_trooper");
    }
  }
  const CAnimationParametersMP1 set = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(
      Properties< SLdrSpacePirateMP1 >().mPatterned.mAnimSet);
  const CAnimationParametersMP1 animation(set.GetACSFile(), trooper.valid() ? *trooper : set.GetCharacter(),
                                          set.GetInitialAnimation());
  const CActorParametersMP1 actor = NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(
      Properties< SLdrSpacePirateMP1 >().mActorInformation);
  const CModelDataMP1 model(mgr, *this, AnimResOf(animation, EntityGOC()->Placement().mScale),
                            CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(
      CEntityInfoMP1(this, kST_SpacePirate), EntityGOC()->Placement().mTransform, model, actor,
      NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(Properties< SLdrSpacePirateMP1 >().mPatterned),
      Properties< SLdrSpacePirateMP1 >());
}

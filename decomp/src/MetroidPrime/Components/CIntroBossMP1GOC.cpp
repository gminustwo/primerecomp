#include "MetroidPrime/Components/CIntroBossMP1GOC.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntroBossMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_BeamEmissive = {0x1d7d620c};
static const EComponentInterfaceType skRealNumberDriverInterface = EComponentInterfaceType(0xe1684060);

COMPONENT_CASTS_SOURCE(CIntroBossMP1GOC, 0x65ee9092)

CIntroBossMP1GOC::CIntroBossMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CIntroBossMP1GOC::~CIntroBossMP1GOC() {}

COMPONENT_TYPE_SOURCE(CIntroBossMP1GOC, 0x65ee9092)

void CIntroBossMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x63f605c8:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 0x677c3a56:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0x6fdde985:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0xa83556f3:
    OnAction_Play(mgr, msg);
    break;
  case 0xf2b8fcb2:
    OnAction_Action(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CIntroBossMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x63f605c8};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x677c3a56};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x6fdde985};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xf2b8fcb2};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0xa83556f3};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CIntroBossMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x63f605c8:
    return kSM_Activate;
  case 0x677c3a56:
    return kSM_Deactivate;
  case 0x6fdde985:
    return kSM_ToggleActive;
  case 0xa83556f3:
    return kSM_Play;
  case 0xf2b8fcb2:
    return kSM_Action;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CIntroBossMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x8a640db9};
  case kSS_Entered:
    return NScriptMsg::EScriptEvent{0x5d475bdc};
  case kSS_Exited:
    return NScriptMsg::EScriptEvent{0xcde62d5a};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x2fcc7d3e};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x7ccc4826};
  case kSS_Patrol:
    return NScriptMsg::EScriptEvent{0xc4c279f2};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x36a51c61};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0xbc15b485};
  case kSS_DeathRattle:
    return NScriptMsg::EScriptEvent{0x4fb0f4d2};
  case kSS_ScanDone:
    return NScriptMsg::EScriptEvent{0x33d16d93};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CIntroBossMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x2fcc7d3e:
    return kSS_Inactive;
  case 0x33d16d93:
    return kSS_ScanDone;
  case 0x36a51c61:
    return kSS_Dead;
  case 0x4fb0f4d2:
    return kSS_DeathRattle;
  case 0x5d475bdc:
    return kSS_Entered;
  case 0x7ccc4826:
    return kSS_Attack;
  case 0x8a640db9:
    return kSS_Active;
  case 0xbc15b485:
    return kSS_MassiveDeath;
  case 0xc4c279f2:
    return kSS_Patrol;
  case 0xcde62d5a:
    return kSS_Exited;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CIntroBossMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Entered:
  case kSS_Exited:
  case kSS_Inactive:
  case kSS_Attack:
  case kSS_Patrol:
  case kSS_Dead:
  case kSS_MassiveDeath:
  case kSS_DeathRattle:
  case kSS_ScanDone:
    return true;
  default:
    return false;
  }
}

void CIntroBossMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CIntroBossMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CIntroBossMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CIntroBossMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CIntroBossMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CIntroBossMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CIntroBossMP1GOC)

CGameObjectComponent* LoadIntroBossMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrIntroBossMP1& from = static_cast< const SLdrIntroBossMP1& >(*info.mProperties);
  const CPatternedInfoMP1 patterned = NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(from.mPatterned);
  if (patterned.GetAnimationParameters().GetACSFile() == CObjectId::Invalid()) {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CIntroBossMP1GOC >(in, info);
}

void CIntroBossMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrIntroBossMP1& properties = Properties< SLdrIntroBossMP1 >();
  const CPatternedInfoMP1 patterned =
      NTypedefToMP1Type::SLdrPatterned_MP1TypedefToPatternedInfoMP1(properties.mPatterned);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const float minTurnAngle = properties.mMinTurnAngle;
  const CObjectId projectile = properties.mProjectile;
  const CDamageInfoMP1 projectileDamage =
      NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage);
  const CObjectId beamContactFx = properties.mBeamContactFxId;
  const CObjectId beamPulseFx = properties.mBeamPulseFxId;
  const CObjectId beamTexture = properties.mBeamTextureId;
  const CObjectId beamGlowTexture = properties.mBeamGlowTextureId;
  const CAnimResMPT animation = AnimResOf(patterned.GetAnimationParameters(), EntityGOC()->Placement().mScale);
  const CModelDataMP1 model(mgr, *this, animation, CAnimDataMP1::kTM_Unknown0,
                            CModelLightingDataMP1::FromParams(actor));
  mEntity.emplace(CEntityInfoMP1(this, kST_NewIntroBoss), EntityGOC()->Placement().mTransform, model, patterned, actor,
                  minTurnAngle, projectile, projectileDamage, beamContactFx, beamPulseFx, beamTexture, beamGlowTexture,
                  properties.x378_, properties.x388_, properties.x398_);
}

void CIntroBossMP1GOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  IMP1EntityBaseGOC::EntityLoaded(mgr, info);
  if (mEntity.valid()) {
    mEntity->SetBeamEmissiveMaterialVariableDriver(
        FindLinkedComponent(mgr.GetObjectManager(), skSL_BeamEmissive, skRealNumberDriverInterface));
  }
}

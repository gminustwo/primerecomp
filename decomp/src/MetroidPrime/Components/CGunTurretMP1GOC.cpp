#include "MetroidPrime/Components/CGunTurretMP1GOC.hpp"

#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/MP1EntityHelpers.hpp"
#include "MetroidPrime/NScriptLoaderUtils.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGunTurretMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"

COMPONENT_CASTS_SOURCE(CGunTurretMP1GOC, 0x1704c1f0)

CGunTurretMP1GOC::CGunTurretMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CGunTurretMP1GOC::~CGunTurretMP1GOC() {}

COMPONENT_TYPE_SOURCE(CGunTurretMP1GOC, 0x1704c1f0)

void CGunTurretMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x267ba66:
    OnAction_Play(mgr, msg);
    break;
  case 0x1f4315de:
    OnAction_SetToZero(mgr, msg);
    break;
  case 0x30986885:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x47821e85:
    OnAction_Start(mgr, msg);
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
  case 0x67af6d56:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x6bd93a5b:
    OnAction_Stop(mgr, msg);
    break;
  case 0xc69c0526:
    OnAction_Action(mgr, msg);
    break;
  case 0xe179817a:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xeb3da75c:
    OnAction_SetToMax(mgr, msg);
    break;
  }
}

NScriptMsg::EScriptAction CGunTurretMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x30986885};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0xe179817a};
  case kSM_SetToMax:
    return NScriptMsg::EScriptAction{0xeb3da75c};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0x1f4315de};
  case kSM_Start:
    return NScriptMsg::EScriptAction{0x47821e85};
  case kSM_Stop:
    return NScriptMsg::EScriptAction{0x6bd93a5b};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x67af6d56};
  case kSM_Action:
    return NScriptMsg::EScriptAction{0xc69c0526};
  case kSM_Play:
    return NScriptMsg::EScriptAction{0x267ba66};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CGunTurretMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x267ba66:
    return kSM_Play;
  case 0x1f4315de:
    return kSM_SetToZero;
  case 0x30986885:
    return kSM_Activate;
  case 0x47821e85:
    return kSM_Start;
  case 0x67af6d56:
    return kSM_ToggleActive;
  case 0x6bd93a5b:
    return kSM_Stop;
  case 0xc69c0526:
    return kSM_Action;
  case 0xe179817a:
    return kSM_Deactivate;
  case 0xeb3da75c:
    return kSM_SetToMax;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CGunTurretMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0xe4f231be};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0x91943867};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0xfe1fe6d5};
  case kSS_Attack:
    return NScriptMsg::EScriptEvent{0x5376b175};
  case kSS_Dead:
    return NScriptMsg::EScriptEvent{0x43bc0750};
  case kSS_DeactivateState:
    return NScriptMsg::EScriptEvent{0xa4076ffc};
  case kSS_Play:
    return NScriptMsg::EScriptEvent{0xf972377a};
  case kSS_MassiveDeath:
    return NScriptMsg::EScriptEvent{0x2b1157b};
  case kSS_Damage:
    return NScriptMsg::EScriptEvent{0x9e7be347};
  case kSS_ScanStart:
    return NScriptMsg::EScriptEvent{0x779a44c};
  case kSS_ScanProcessing:
    return NScriptMsg::EScriptEvent{0x4712647b};
  case kSS_UnFrozen:
    return NScriptMsg::EScriptEvent{0xd9b387d9};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CGunTurretMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x2b1157b:
    return kSS_MassiveDeath;
  case 0x779a44c:
    return kSS_ScanStart;
  case 0x43bc0750:
    return kSS_Dead;
  case 0x4712647b:
    return kSS_ScanProcessing;
  case 0x5376b175:
    return kSS_Attack;
  case 0x91943867:
    return kSS_Inactive;
  case 0x9e7be347:
    return kSS_Damage;
  case 0xa4076ffc:
    return kSS_DeactivateState;
  case 0xd9b387d9:
    return kSS_UnFrozen;
  case 0xe4f231be:
    return kSS_Active;
  case 0xf972377a:
    return kSS_Play;
  case 0xfe1fe6d5:
    return kSS_Zero;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CGunTurretMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Zero:
  case kSS_Attack:
  case kSS_Dead:
  case kSS_DeactivateState:
  case kSS_Play:
  case kSS_MassiveDeath:
  case kSS_Damage:
  case kSS_ScanStart:
  case kSS_ScanProcessing:
  case kSS_UnFrozen:
    return true;
  default:
    return false;
  }
}

void CGunTurretMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGunTurretMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGunTurretMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CGunTurretMP1GOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGunTurretMP1GOC::OnAction_Start(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGunTurretMP1GOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGunTurretMP1GOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGunTurretMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGunTurretMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CGunTurretMP1GOC::OnAction_SetToMax(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

COMPONENT_SIZE(CGunTurretMP1GOC)

CGameObjectComponent* LoadGunTurretMP1GOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrGunTurretMP1& from = static_cast< const SLdrGunTurretMP1& >(*info.mProperties);
  const CAnimationParametersMP1 anim = NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(from.mAnimSet);
  if (gpResourceFactory->GetTypeById(anim.GetACSFile()) != 'CHPR') {
    return nullptr;
  }
  return NScriptLoader::ConstructComponent< CGunTurretMP1GOC >(in, info);
}

void CGunTurretMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrGunTurretMP1& properties = Properties< SLdrGunTurretMP1 >();
  const CAnimationParametersMP1 animation =
      NTypedefToMP1Type::SLdrAnimSet_MP1TypedefToAnimationParametersMP1(properties.mAnimSet);
  const CActorParametersMP1 actor =
      NTypedefToMP1Type::SLdrActorInformation_MP1TypedefToActorParametersMP1(properties.mActorInformation);
  const CObjectId animationId = animation.GetACSFile();
  rstl::optional_object< CModelDataMP1 > model;
  const bool isGun = properties.mComponent != 0;
  const rstl::string& startAnimation = (isGun ? CAnimResMPT::skInvalidAnimation : CAnimResMPT::skDefaultAnimation).GetString();
  const bool loop = !(animationId == CObjectId::Invalid()) && !isGun;
  const CVector3f& scale = EntityGOC()->Placement().mScale;
  model.emplace(mgr, *this,
                CAnimResMPT(animationId, CScale3f(scale.GetX(), scale.GetY(), scale.GetZ()), animation.GetCharacter(),
                            startAnimation, loop),
                CAnimDataMP1::kTM_Unknown0, CModelLightingDataMP1::FromParams(actor));
  const CVector3f extent = NTypedefToMP1Type::SLdrXYZVectorToXZYVector3f(properties.mCollisionExtent);
  const CVector3f offset = NTypedefToMP1Type::SLdrMP1BasisVectorToRS14BasisVector3f(properties.mCollisionOffset);
  CAABox box = NScriptLoaderUtils::GetCollisionBox(*info.mArea, extent, offset);
  if (NeedsBoxOfModel(extent)) {
    box = model->GetBounds(EntityGOC()->Placement().mTransform.GetRotation());
  }
  const CHealthInfoMP1 health = NTypedefToMP1Type::SLdrHealthToHealthInfoMP1(properties.mHealth);
  const CDamageVulnerabilityMP1 vulnerability =
      NTypedefToMP1Type::SLdrVulnerabilityToVulnerabilityMP1(properties.mVulnerability);
  mEntity.emplace(
      mgr, CScriptGunTurretMP1::ETurretComponent(properties.mComponent), CEntityInfoMP1(this, kST_GunTurret),
      EntityGOC()->Placement().mTransform, *model, box, health, vulnerability, actor,
      CScriptGunTurretDataMP1(properties.mIntoDeactivateDelay, properties.mIntoActivateDelay, properties.mReloadTime,
                              properties.mReloadTimeVariance, properties.mPanStartTime, properties.mPanHoldTime, 30.f,
                              properties.mLeftMaxAngle * 0.017453292f, properties.mRightMaxAngle * 0.017453292f,
                              properties.mDownMaxAngle * 0.017453292f, properties.mTurnSpeed * 0.017453292f,
                              properties.mDetectionRange, properties.mDetectionZRange, properties.mFreezeDuration,
                              properties.mFreezeVariance, properties.mFreezeTimeout, properties.mProjectileRes,
                              NTypedefToMP1Type::SLdrContactDamageToDamageInfoMP1(properties.mProjectileDamage),
                              properties.mIdleLightRes, properties.mDeactivateLightRes, properties.mTargetingLightRes,
                              properties.mChargingEffectRes, properties.mPanningEffectRes, properties.mVisorEffectRes,
                              properties.mTrackingSoundId, properties.mLockOnSoundId, properties.mUnfreezeSoundId,
                              properties.mStopClankSoundId, properties.mChargingSoundId, properties.mVisorSoundId,
                              properties.mExtensionModelResId, properties.mExtensionDropDownDist,
                              properties.mNumInitialShots, properties.mInitialShotTableIndex,
                              properties.mNumSubsequentShots, properties.mFrenzyDuration, properties.mScriptedStartOnly,
                              properties.x321_, properties.x323_));
}

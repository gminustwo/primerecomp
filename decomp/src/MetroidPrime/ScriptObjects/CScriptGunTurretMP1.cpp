#include "MetroidPrime/ScriptObjects/CScriptGunTurretMP1.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CStaticResMPT.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Components/CEnergyProjectileMP1GOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Weapons/CEnergyProjectileMP1.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"

#include "libm.h"

const SBurst* CScriptGunTurretMP1::skBursts[] = {skBurst2InfoTemplate,    skBurst3InfoTemplate,    skBurst4InfoTemplate,
                                                 skOOVBurst2InfoTemplate, skOOVBurst3InfoTemplate, skOOVBurst4InfoTemplate,
                                                 nullptr};
const char* const CScriptGunTurretMP1::skGunLCTRName = "Gun_SDK";
const char* const CScriptGunTurretMP1::skBlastLCTRName = "Blast_LCTR";
const char* const CScriptGunTurretMP1::skLightLCTRName = "light_LCTR";

const int CScriptGunTurretMP1::skStateToLocoTypeLookup[] = {
    5, 7, 9, 0, 1, 0, 1, 2, 3, 1, 1, 1, 1,
};

const SBurst CScriptGunTurretMP1::skBurst2InfoTemplate[] = {
    {3, {1, 2, -1, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {3, {7, 6, -1, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {4, {3, 5, -1, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {60, {16, 4, -1, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {30, {4, 4, -1, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CScriptGunTurretMP1::skBurst3InfoTemplate[] = {
    {30, {4, 5, 4, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {30, {2, 3, 4, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {30, {3, 4, 5, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {5, {16, 1, 2, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {5, {8, 7, 6, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CScriptGunTurretMP1::skBurst4InfoTemplate[] = {
    {5, {16, 1, 2, 3, 0, 0, 0, 0}, 0.15f, 0.05f},
    {5, {9, 8, 7, 6, 0, 0, 0, 0}, 0.15f, 0.05f},
    {15, {2, 3, 4, 5, 0, 0, 0, 0}, 0.15f, 0.05f},
    {15, {5, 4, 3, 2, 0, 0, 0, 0}, 0.15f, 0.05f},
    {15, {10, 11, 4, 13, 0, 0, 0, 0}, 0.15f, 0.05f},
    {15, {14, 13, 4, 11, 0, 0, 0, 0}, 0.15f, 0.05f},
    {30, {2, 4, 4, 6, 0, 0, 0, 0}, 0.15f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CScriptGunTurretMP1::skOOVBurst2InfoTemplate[] = {
    {20, {16, 15, -1, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {20, {8, 9, -1, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {20, {13, 11, -1, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {20, {2, 6, -1, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {20, {3, 4, -1, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CScriptGunTurretMP1::skOOVBurst3InfoTemplate[] = {
    {10, {14, 4, 10, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {10, {15, 13, 4, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {10, {9, 11, 4, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {35, {15, 13, 11, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {35, {9, 11, 13, -1, 0, 0, 0, 0}, 0.15f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const SBurst CScriptGunTurretMP1::skOOVBurst4InfoTemplate[] = {
    {10, {14, 13, 4, 11, 0, 0, 0, 0}, 0.15f, 0.05f},
    {30, {1, 15, 13, 11, 0, 0, 0, 0}, 0.15f, 0.05f},
    {20, {16, 15, 14, 13, 0, 0, 0, 0}, 0.15f, 0.05f},
    {10, {8, 9, 11, 4, 0, 0, 0, 0}, 0.15f, 0.05f},
    {10, {1, 15, 13, 4, 0, 0, 0, 0}, 0.15f, 0.05f},
    {20, {8, 9, 10, 11, 0, 0, 0, 0}, 0.15f, 0.05f},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}, 0.f, 0.f},
};

const int CScriptGunTurretMP1::skMinBurstShots = 2;
const int CScriptGunTurretMP1::skExtraBurstShots = 3;
const float CScriptGunTurretMP1::skMinTrackSoundTime = 0.5f;
const float CScriptGunTurretMP1::skStoppedTrackSpeedRadPerSec = 0.034906585f;
const float CScriptGunTurretMP1::skExitTargettingRadDiff = 0.017453292f;
const float CScriptGunTurretMP1::skFireProjectileRadThreshold = 0.34906584f;
const float CScriptGunTurretMP1::skExitTargetTurnPer = 0.3f;
const float CScriptGunTurretMP1::skExtensionUpdatePer = 1.5f;
const float CScriptGunTurretMP1::skExtensionOverlapMaxPer = 0.9f;
const float CScriptGunTurretMP1::skGunTipCollisionRadius = 0.3f;
const float CScriptGunTurretMP1::skCollisionActorRadiusMB = 0.5f;
const float CScriptGunTurretMP1::skCollisionActorRadiusFP = 0.6f;
const float CScriptGunTurretMP1::skCollisionActorSpacing = 1.f;
const float CScriptGunTurretMP1::skCollisionActorMass = 1000.f;
const float CScriptGunTurretMP1::skShotErrorCompensationRange = 20.f;
const float CScriptGunTurretMP1::skPlayerTooCloseDist = 2.f;
const float CScriptGunTurretMP1::skExitTargettingTime = 10.f;
const float CScriptGunTurretMP1::skHaywireBurstTime = 0.15f;

static const CMaterialListMP1 skTurretMaterialList(kMT_Character, kMT_Immovable);
static const CMaterialListMP1 skGunMaterialList(kMT_Solid, kMT_Character, kMT_Target, kMT_Orbit, kMT_Immovable);
static const CMaterialFilterMP1 skLineOfSightFilter = CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_Player, kMT_CollisionActor));
[[clang::no_destroy]] static const CIncludeExcludeCollisionFilterMP1 skLineOfSightCollisionFilter(skLineOfSightFilter);

// To half a turn either way.
static inline float WrapRadians(float radians) {
  const float rest = radians - float(int(radians * (1.f / 6.2831855f))) * 6.2831855f;
  if (rest > 3.1415927f) {
    return rest - 6.2831855f;
  }
  return rest < -3.1415927f ? rest + 6.2831855f : rest;
}

static inline void SetEffectActive(const rstl::auto_ptr< CElementGen >& effect, bool active) {
  effect->SetParticleEmission(active, CParticleGen::kR_Yes);
}

static inline void SetLightActive(const rstl::auto_ptr< CElementGen >& light, bool active, bool lights) {
  light->SetParticleEmission(active, CParticleGen::kR_Yes);
  light->EnableSystemLights(lights);
}

CScriptGunTurretDataMP1::CScriptGunTurretDataMP1(
    float intoDeactivateDelay, float intoActivateDelay, float reloadTime, float reloadTimeVariance, float panStartTime,
    float panHoldTime, float totalPanSearchTime, float leftMaxAngle, float rightMaxAngle, float downMaxAngle,
    float turnSpeed, float detectionRange, float detectionZRange, float freezeDuration, float freezeVariance,
    bool freezeTimeout, CObjectId projectile, CDamageInfoMP1 projectileDamage, CObjectId idleLight,
    CObjectId deactivateLight, CObjectId targetingLight, CObjectId chargingEffect, CObjectId panningEffect,
    CObjectId visorEffect, CObjectId trackingSound, CObjectId lockOnSound, CObjectId unfreezeSound,
    CObjectId stopClankSound, CObjectId chargingSound, CObjectId visorSound, CObjectId extensionModel,
    float extensionDropDownDist, int numInitialShots, int initialShotTableIndex, int numSubsequentShots,
    float frenzyDuration, bool scriptedStartOnly, bool particleLights, bool b3)
: mIntoDeactivateDelay(intoDeactivateDelay)
, mIntoActivateDelay(intoActivateDelay)
, mReloadTime(reloadTime)
, mReloadTimeVariance(reloadTimeVariance)
, mPanStartTime(panStartTime)
, mPanHoldTime(panHoldTime)
, mTotalPanSearchTime(totalPanSearchTime)
, mLeftMaxAngle(leftMaxAngle)
, mRightMaxAngle(rightMaxAngle)
, mDownMaxAngle(downMaxAngle)
, mTurnSpeed(turnSpeed)
, mDetectionRange(detectionRange)
, mDetectionZRange(detectionZRange)
, mFreezeDuration(freezeDuration)
, mFreezeVariance(freezeVariance)
, mFreezeTimeout(freezeTimeout)
, mProjectile(projectile)
, mProjectileDamage(projectileDamage)
, mIdleLight(idleLight)
, mDeactivateLight(deactivateLight)
, mTargetingLight(targetingLight)
, mChargingEffect(chargingEffect)
, mPanningEffect(panningEffect)
, mVisorEffect(visorEffect)
, mTrackingSound(trackingSound)
, mLockOnSound(lockOnSound)
, mUnfreezeSound(unfreezeSound)
, mStopClankSound(stopClankSound)
, mChargingSound(chargingSound)
, mVisorSound(visorSound)
, mExtensionModel(extensionModel)
, mExtensionDropDownDist(extensionDropDownDist)
, mNumInitialShots(numInitialShots)
, mInitialShotTableIndex(initialShotTableIndex)
, mNumSubsequentShots(numSubsequentShots)
, mFrenzyDuration(frenzyDuration)
, mScriptedStartOnly(scriptedStartOnly)
, mParticleLights(particleLights)
, x166_(b3) {}

void* CScriptGunTurretMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptGunTurretMP1) {
    return const_cast< CScriptGunTurretMP1* >(this);
  }
  return CPhysicsActorMP1::TypesMatch(type);
}

CScriptGunTurretMP1::CScriptGunTurretMP1(CStateManager& mgr, ETurretComponent component, const CEntityInfoMP1& info,
                                         const CTransform4f& xf, const CModelDataMP1& model, const CAABox& box,
                                         const CHealthInfoMP1& health, const CDamageVulnerabilityMP1& vulnerability,
                                         const CActorParametersMP1& actor, const CScriptGunTurretDataMP1& data)
: CPhysicsActorMP1(info, xf, model, component == kTC_Base ? skTurretMaterialList : skGunMaterialList, box,
                   SMoverData(1000.f), actor, 0.3f, 0.1f)
, mExternalData(mgr)
, mType(component)
, mGunId(kInvalidUniqueId)
, mLastGunHP(0.f)
, mHealthInfo(health)
, mDamageVulnerability(vulnerability)
, mData(data)
, x5d8_(kInvalidUniqueId)
, mProjectileInfo(data.GetProjectile(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), data.mProjectileDamage)
, mBurstFire(skBursts, 1)
, mTargetPosition(CVector3f::skZeroVector)
, mIdleLightDesc(NParticleUtilsMP1::build_gen_description(data.GetIdleLight(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mDeactivateLightDesc(
      NParticleUtilsMP1::build_gen_description(data.GetDeactivateLight(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mTargetingLightDesc(
      NParticleUtilsMP1::build_gen_description(data.GetTargetingLight(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mChargingEffectDesc(
      NParticleUtilsMP1::build_gen_description(data.GetChargingEffect(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mPanningEffectDesc(
      NParticleUtilsMP1::build_gen_description(data.GetPanningEffect(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mIdleLight(NParticleUtilsMP1::elementgen_build(
      info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy(), mIdleLightDesc,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mExternalData.mData)))
, mDeactivateLight(NParticleUtilsMP1::elementgen_build(
      info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy(), mDeactivateLightDesc,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mExternalData.mData)))
, mTargetingLight(NParticleUtilsMP1::elementgen_build(
      info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy(), mTargetingLightDesc,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mExternalData.mData)))
, mChargingEffect(NParticleUtilsMP1::elementgen_build(
      info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy(), mChargingEffectDesc,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mExternalData.mData)))
, mPanningEffect(NParticleUtilsMP1::elementgen_build(
      info.GetOwner()->EntityGOC()->GetArea()->GetSceneProxy(), mPanningEffectDesc,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info, mExternalData.mData)))
, mCollisionActor(kInvalidUniqueId)
, mExtensionRange(0.f)
, mExtensionT(0.f)
, mExtensionOffset(xf.GetTranslation())
, mGunSegment()
, mTargetingSound(CAudioHandle::NullHandle())
, mTimeSinceLastTargetingSound(0.f)
, mLastFrontVector(xf.GetColumn(2))
, mState(kTS_Invalid)
, mCurStateTime(0.f)
, mCurInactiveTime(0.f)
, mCurActiveTime(0.f)
, mCurPanTime(0.f)
, mFireCycleRemainingTime(0.f)
, mHalfFireCycleDuration(0.f)
, x908_(0.f)
, mFreezeRemainingTime(0.f)
, mTurretAnim(-1)
, mOriginalFront(xf.GetColumn(2))
, mOriginalRight(-xf.GetColumn(0))
, mAdditiveChargeAnim(-1)
, mDead(false)
, mFrozen(false)
, mFiredWithSetBurst(false)
, mBurstSet(false)
, mHasBeenActivated(false)
, mScriptedStart(false)
, mNeedsStopClankSound(true)
, mFrenzyReverse(false) {
  if (component == kTC_Base && HasAnimation()) {
    AnimationData()->SetIsAnimating(true);
  }
  const CObjectId visorEffect = data.GetVisorEffect();
  if (visorEffect != CObjectId::Invalid()) {
    if (gpResourceFactory->GetTypeById(visorEffect) == CParticleElectric2Description::ResType()) {
      mVisorElectricDesc = TLockedToken< CParticleElectric2Description >(gpResourceStore->GetObj(CObjectTag(
          CParticleElectric2::StaticResType(), visorEffect, GetOwnerGOC()->EntityGOC()->GetAreaAssetId(), nullptr)));
    } else {
      mVisorEffectDesc.assign(rstl::move(*rstl::optional_object< TLockedToken< CGenDescription > >(
          NParticleUtilsMP1::build_gen_description(data.GetVisorEffect(), GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))));
    }
  }
  mProjectileInfo.Token().Lock();
  Set_x1a8_29(true);
}

CScriptGunTurretMP1::~CScriptGunTurretMP1() {}

void CScriptGunTurretMP1::Think(float dt, CStateManager& mgr) {
  if (GetActive()) {
    UpdateHealthInfo(mgr);
    if (mType == kTC_Gun) {
      if (mDead) {
        return;
      }
      const CAdvancementDeltas deltas = UpdateAnimation(dt, mgr, true);
      MoveToOR(mgr, deltas.mPosDelta, dt);
      RotateToOR(mgr, deltas.mRotDelta, dt);
      UpdateGunCollisionManager(dt, mgr);
      UpdateFrozenState(dt, mgr);
      return;
    }
    if (mType == kTC_Base) {
      if (mFrozen) {
        Stop(mgr);
      } else {
        ProcessGunStateMachine(dt, mgr);
        UpdateTurretAnimation(Area()->Random());
        UpdateGunOrientation(dt, mgr);
        const CVector3f offset = UpdateExtensionModelState(dt);
        const CAdvancementDeltas deltas = UpdateAnimation(dt, mgr, true);
        SetTranslation(GetTranslation() + deltas.mPosDelta + offset);
        RotateToOR(mgr, deltas.mRotDelta, dt);
      }
      UpdateTargettingSound(mgr, dt);
    }
  }
  if (mType == kTC_Base) {
    if (CScriptGunTurretMP1* gun = TCastToPtr< CScriptGunTurretMP1 >(GameLogicMP1(mgr).ObjectById(mGunId))) {
      gun->UpdateGunParticles(dt, mgr);
    }
  }
}

void CScriptGunTurretMP1::UpdateGunParticles(float dt, CStateManager&) {
  if (!GetActive()) {
    return;
  }
  if (mFrozen) {
    SetLightActive(mIdleLight, false, false);
    SetLightActive(mDeactivateLight, false, false);
    SetLightActive(mTargetingLight, false, false);
    SetEffectActive(mChargingEffect, false);
    SetEffectActive(mPanningEffect, false);
    mChargingEffect->Update(dt, NParticle::TUpdateFlags(1));
    return;
  }

  const CTransform4f lightXf = GetLocatorTransform(rstl::string_l(skLightLCTRName));
  const CVector3f lightPos = GetTranslation() + GetTransform().Rotate(lightXf.GetTranslation());
  switch (mState) {
  case kTS_Deactivate:
  case kTS_DeactivateFromReady:
  case kTS_Deactivating:
  case kTS_DeactivatingFromReady:
    SetLightActive(mIdleLight, false, false);
    SetLightActive(mDeactivateLight, true, mData.mParticleLights);
    SetLightActive(mTargetingLight, false, false);
    SetEffectActive(mChargingEffect, false);
    SetEffectActive(mPanningEffect, false);
    NParticleUtilsMP1::elementgen_set_orientation(*mDeactivateLight, GetTransform().GetRotation());
    NParticleUtilsMP1::elementgen_set_global_translation(*mDeactivateLight, lightPos);
    NParticleUtilsMP1::elementgen_set_global_scale(*mDeactivateLight, GetModelData()->GetScale());
    mDeactivateLight->Update(dt, NParticle::TUpdateFlags(1));
    break;
  case kTS_Inactive:
    SetLightActive(mIdleLight, true, mData.mParticleLights);
    SetLightActive(mDeactivateLight, false, false);
    SetLightActive(mTargetingLight, false, false);
    SetEffectActive(mChargingEffect, false);
    SetEffectActive(mPanningEffect, false);
    NParticleUtilsMP1::elementgen_set_orientation(*mIdleLight, GetTransform().GetRotation());
    NParticleUtilsMP1::elementgen_set_global_translation(*mIdleLight, lightPos);
    NParticleUtilsMP1::elementgen_set_global_scale(*mIdleLight, GetModelData()->GetScale());
    mIdleLight->Update(dt, NParticle::TUpdateFlags(1));
    break;
  case kTS_PanningA:
  case kTS_PanningB:
    SetLightActive(mIdleLight, false, false);
    SetLightActive(mDeactivateLight, false, false);
    SetLightActive(mTargetingLight, false, false);
    SetEffectActive(mChargingEffect, false);
    SetEffectActive(mPanningEffect, true);
    NParticleUtilsMP1::elementgen_set_orientation(*mPanningEffect, GetTransform().GetRotation());
    NParticleUtilsMP1::elementgen_set_global_translation(*mPanningEffect, lightPos);
    NParticleUtilsMP1::elementgen_set_global_scale(*mPanningEffect, GetModelData()->GetScale());
    mPanningEffect->Update(dt, NParticle::TUpdateFlags(1));
    break;
  case kTS_Ready:
  case kTS_Targeting:
  case kTS_Firing:
  case kTS_ExitTargeting:
  case kTS_Frenzy: {
    const bool charging = mState == kTS_Firing || mState == kTS_Frenzy;
    SetLightActive(mIdleLight, false, false);
    SetLightActive(mDeactivateLight, false, false);
    SetLightActive(mTargetingLight, true, mData.mParticleLights);
    SetEffectActive(mChargingEffect, charging);
    NParticleUtilsMP1::elementgen_set_orientation(*mTargetingLight, GetTransform().GetRotation());
    NParticleUtilsMP1::elementgen_set_global_translation(*mTargetingLight, lightPos);
    NParticleUtilsMP1::elementgen_set_global_scale(*mTargetingLight, GetModelData()->GetScale());
    mTargetingLight->Update(dt, NParticle::TUpdateFlags(1));
    if (charging) {
      const CTransform4f blastXf = GetLocatorTransform(rstl::string_l(skBlastLCTRName));
      const CVector3f blastPos = GetTranslation() + GetTransform().Rotate(blastXf.GetTranslation());
      NParticleUtilsMP1::elementgen_set_orientation(*mChargingEffect, GetTransform().GetRotation());
      NParticleUtilsMP1::elementgen_set_global_translation(*mChargingEffect, blastPos);
      NParticleUtilsMP1::elementgen_set_global_scale(*mChargingEffect, GetModelData()->GetScale());
      mChargingEffect->Update(dt, NParticle::TUpdateFlags(1));
    }
    break;
  }
  default:
    SetLightActive(mIdleLight, false, false);
    SetLightActive(mDeactivateLight, false, false);
    SetLightActive(mTargetingLight, false, false);
    SetEffectActive(mChargingEffect, false);
    SetEffectActive(mPanningEffect, false);
    mPanningEffect->Update(dt, NParticle::TUpdateFlags(1));
    break;
  }
}

void CScriptGunTurretMP1::UpdateHealthInfo(CStateManager& mgr) {
  switch (mType) {
  case kTC_Base:
    if (mGunId != kInvalidUniqueId) {
      if (!TCastToPtr< CScriptGunTurretMP1 >(GameLogicMP1(mgr).ObjectById(mGunId))) {
        SetTurretState(kTS_Destroyed, mgr);
        mFrozen = false;
        mGunId = kInvalidUniqueId;
        if (mTargetingSound.IsValid()) {
          mTargetingSound.Stop();
          mTargetingSound.SetNull();
        }
      }
    } else {
      SetTurretState(kTS_Destroyed, mgr);
    }
    break;
  case kTC_Gun:
    if (!mDead && mState != kTS_Frenzy && HealthInfo(mgr)->GetHP() <= 0.f) {
      mDead = true;
      SendScriptMsgs(kSS_Dead, mgr, kSM_None);
      GameLogicMP1(mgr).DeleteObjectRequest(GetUniqueId());
    }
    break;
  default:
    break;
  }
}

void CScriptGunTurretMP1::ProcessGunStateMachine(float dt, CStateManager& mgr) {
  ProcessState(kStateMsg_Update, dt, mgr);
  mCurStateTime += dt;
  PlayAdditiveChargingAnimation(mgr);
  if (mGunId == kInvalidUniqueId) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CScriptGunTurretMP1* const gun = TCastToPtr< CScriptGunTurretMP1 >(logic.ObjectById(mGunId));
  if (!gun) {
    return;
  }
  if (gun->mState != kTS_Frenzy) {
    gun->mState = mState;
    return;
  }
  if (mState == kTS_Frenzy) {
    return;
  }
  SetTurretState(kTS_Frenzy, mgr);
  gun->RemoveMaterial(kMT_Target, kMT_Orbit, mgr);
  logic.GetPlayer()->TryToBreakOrbit(GetUniqueId(), CPlayerMP1::kOB_ActivateOrbitSource, mgr);
}

void CScriptGunTurretMP1::UpdateTurretAnimation(CRandom16& random) {
  if (HasAnimation() && mState >= kTS_Destroyed && mState <= kTS_Frenzy) {
    const CPASAnimParmData parms(pas::kAS_Locomotion, CPASAnimParm::FromEnum(0),
                                 CPASAnimParm::FromEnum(skStateToLocoTypeLookup[mState]));
    const rstl::pair< float, int > best = GetAnimationData()->FindBestPASAnimation(parms, random, -1);
    if (best.first > 0.f && best.second != mTurretAnim) {
      AnimationData()->SetAnimation(CAnimPlaybackParmsMP1(best.second, CAnimPlaybackParmsMP1::kL_Yes, false));
      mTurretAnim = best.second;
    }
  }
}

void CScriptGunTurretMP1::UpdateGunOrientation(float dt, CStateManager& mgr) {
  if (mGunId == kInvalidUniqueId) {
    return;
  }
  CScriptGunTurretMP1* const gun = TCastToPtr< CScriptGunTurretMP1 >(GameLogicMP1(mgr).ObjectById(mGunId));
  if (!gun) {
    return;
  }
  const CTransform4f gunXf = GetTransform() * GetLocatorTransform(rstl::string_l(skGunLCTRName));
  switch (mState) {
  case kTS_Targeting:
  case kTS_Firing: {
    const CVector3f gunPos = gunXf.GetTranslation();
    const CRelAngle yaw = CEulerAngles::GetYaw_FromTransform4f(gunXf, CEulerAngles::kN_Yes);
    const float oldPitch = gun->GetPitch();
    float pitch = 0.f;
    if (!gun->IsPlayerTooClose(mgr)) {
      const CVector3f targetDelta = mTargetPosition - gunPos;
      const CVector3f dir = targetDelta.IsNormalizable() ? targetDelta : GetTransform().GetColumn(2);
      const float angle = float(atan2(double(dir.GetY()), double(CVector3f(dir.GetX(), 0.f, dir.GetZ()).Magnitude())));
      const float newPitch = CMath::Clamp(-0.5f * CMath::skPi, WrapRadians(-angle), mData.mDownMaxAngle);
      const float delta = newPitch - oldPitch;
      const float step = (delta > 0.f ? mData.mTurnSpeed : -mData.mTurnSpeed) * dt;
      pitch = __builtin_fabsf(delta) <= __builtin_fabsf(step) ? newPitch : oldPitch + step;
    }
    const CQuaternion rotation = CQuaternion::Multiply(
        CQuaternion::Multiply(CQuaternion::RollRotation(CRelAngle::FromRadians(0.f)), CQuaternion::YawRotation(yaw)),
        CQuaternion::PitchRotation(CRelAngle::FromRadians(pitch)));
    gun->SetTransform(CTransform4f(rotation.BuildTransform(), gunPos));
    break;
  }
  case kTS_ExitTargeting: {
    const CVector3f front = GetTransform().GetColumn(2);
    const CVector3f gunFront = gun->GetTransform().GetColumn(2);
    const float angle = dt * mData.mTurnSpeed * skExitTargetTurnPer;
    const CQuaternion gunRotation = CQuaternion::LookAt(
        CUnitVector3f(gunFront.GetX(), gunFront.GetY(), gunFront.GetZ()),
        CUnitVector3f(front.GetX(), front.GetY(), front.GetZ()), CRelAngle::FromRadians(angle));
    gun->RotateInOneFrameOR(
        mgr, CQuaternion(gunRotation.GetScalar(), gun->GetTransform().TransposeRotate(gunRotation.GetVector())), dt);
    const CVector3f originalFront = mOriginalFront;
    const CVector3f currentFront = GetTransform().GetColumn(2);
    const CQuaternion rotation = CQuaternion::LookAt(
        CUnitVector3f(currentFront.GetX(), currentFront.GetY(), currentFront.GetZ()),
        CUnitVector3f(originalFront.GetX(), originalFront.GetY(), originalFront.GetZ()), CRelAngle::FromRadians(angle));
    RotateInOneFrameOR(
        mgr, CQuaternion(rotation.GetScalar(), GetTransform().TransposeRotate(rotation.GetVector())), dt);
    break;
  }
  case kTS_Frenzy: {
    const CVector3f gunPos = gunXf.GetTranslation();
    const CRelAngle yaw = CEulerAngles::GetYaw_FromTransform4f(gunXf, CEulerAngles::kN_Yes);
    const float turnSpeed = mData.mTurnSpeed;
    const float newPitch =
        mData.mDownMaxAngle * 0.5f * (1.f - CMath::FastCosR(2.f * mCurStateTime * turnSpeed));
    const float oldPitch = gun->GetPitch();
    const float delta = newPitch - oldPitch;
    const float angle = turnSpeed * dt;
    const float step = delta > 0.f ? angle : -angle;
    float pitch = __builtin_fabsf(delta) <= __builtin_fabsf(step) ? newPitch : oldPitch + step;
    pitch = rstl::min_val(pitch, mData.mDownMaxAngle);
    const CQuaternion gunRotation = CQuaternion::Multiply(
        CQuaternion::Multiply(CQuaternion::RollRotation(CRelAngle::FromRadians(0.f)), CQuaternion::YawRotation(yaw)),
        CQuaternion::PitchRotation(CRelAngle::FromRadians(pitch)));
    gun->SetTransform(CTransform4f(gunRotation.BuildTransform(), gunPos));
    const CVector3f targetDir = mFrenzyReverse ? -mOriginalRight : mOriginalRight;
    const CVector3f currentFront = GetTransform().GetColumn(2);
    const CQuaternion rotation = CQuaternion::LookAt(
        CUnitVector3f(currentFront.GetX(), currentFront.GetY(), currentFront.GetZ()),
        CUnitVector3f(targetDir.GetX(), targetDir.GetY(), targetDir.GetZ()), CRelAngle::FromRadians(angle));
    RotateInOneFrameOR(
        mgr, CQuaternion(rotation.GetScalar(), GetTransform().TransposeRotate(rotation.GetVector())), dt);
    break;
  }
  default:
    gun->SetTransform(gunXf);
    break;
  }
}

CVector3f CScriptGunTurretMP1::UpdateExtensionModelState(float dt) {
  CVector3f offset = CVector3f::skZeroVector;
  if (mExtensionModel.valid()) {
    const float change = skExtensionUpdatePer * dt;
    switch (mState) {
    case kTS_PanningA:
    case kTS_PanningB:
    case kTS_Targeting:
    case kTS_Firing:
    case kTS_ExitTargeting:
      mExtensionT = __builtin_fminf(mExtensionT + change, skExtensionOverlapMaxPer);
      break;
    case kTS_Ready:
    case kTS_Deactivating:
    case kTS_DeactivatingFromReady:
    case kTS_Frenzy:
      break;
    default:
      mExtensionT = CMath::NeonMax(mExtensionT - change, 0.f);
      break;
    }
    offset = mExtensionOffset + mData.mExtensionDropDownDist * (mExtensionT * CVector3f::skDownVector) -
             GetTranslation();
  }
  return offset;
}

void CScriptGunTurretMP1::UpdateTargettingSound(const CStateManager& mgr, float dt) {
  mTimeSinceLastTargetingSound += dt;
  const CVector3f front = GetTransform().GetColumn(2);
  const CVector2f front2d(front.GetX(), front.GetZ());
  const CVector2f lastFront2d(mLastFrontVector.GetX(), mLastFrontVector.GetZ());
  const float angle = CVector2f::GetAngleDiff(lastFront2d, front2d);
  if (angle < skFireProjectileRadThreshold && mNeedsStopClankSound &&
      (mState == kTS_Targeting || mState == kTS_Firing)) {
    if (!mFrozen) {
      NMP1AudioUtils::CSfxManager::AddEmitter(mData.mStopClankSound, *GetOwnerGOC(), GetGunAudioEmitterId(),
                                              GetGunAudioEmitterTransform(mgr), CVector3f::skUpVector, false, false,
                                              0x7f, GetAreaId().Value());
    }
    mNeedsStopClankSound = false;
  }
  if (mTimeSinceLastTargetingSound >= skMinTrackSoundTime && !mFrozen) {
    if (mState == kTS_Targeting || mState == kTS_Firing || mState == kTS_Frenzy) {
      const bool stopped = IsStopped(dt);
      if (!stopped && !mTargetingSound.IsValid()) {
        mTargetingSound = NMP1AudioUtils::CSfxManager::AddEmitter(
            mData.mTrackingSound, *GetOwnerGOC(), GetGunAudioEmitterId(), GetGunAudioEmitterTransform(mgr),
            CVector3f::skZeroVector, false, true, 0x7f, GetAreaId().Value());
        mTimeSinceLastTargetingSound = 0.f;
      } else if (stopped && mTargetingSound.IsValid()) {
        mTargetingSound.Stop();
        mTargetingSound.SetNull();
        mTimeSinceLastTargetingSound = 0.f;
      }
      if (mTargetingSound.IsValid()) {
        const float maxAngle = mData.mTurnSpeed * dt;
        mTargetingSound.SetPitchBend(maxAngle > 0.f ? angle / maxAngle : 0.f);
      }
    } else if (mTargetingSound.IsValid()) {
      mTargetingSound.Stop();
      mTargetingSound.SetNull();
      mTimeSinceLastTargetingSound = 0.f;
    }
  } else if (mFrozen && mTargetingSound.IsValid()) {
    mTargetingSound.Stop();
    mTargetingSound.SetNull();
  }
  mLastFrontVector = GetTransform().GetColumn(2);
}

void CScriptGunTurretMP1::UpdateGunCollisionManager(float dt, CStateManager& mgr) {
  const bool firstPerson = IsPlayerInFirstPerson(mgr);
  mCollisionManager->SetActive(mgr, firstPerson);
  mBallCollisionManager->SetActive(mgr, !firstPerson);
  if (mCollisionManager.get() != nullptr) {
    mCollisionManager->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  }
  if (mBallCollisionManager.get() != nullptr) {
    mBallCollisionManager->Update(dt, mgr, CCollisionActorManagerMP1::kUO_ObjectSpace);
  }
}

void CScriptGunTurretMP1::UpdateFrozenState(float dt, CStateManager& mgr) {
  if (mFrozen) {
    if (mFreezeRemainingTime <= 0.f) {
      mFrozen = false;
      SendScriptMsgs(kSS_UnFrozen, mgr, kSM_None);
      NMP1AudioUtils::CSfxManager::AddEmitter(mData.mUnfreezeSound, *GetOwnerGOC(), GetGunAudioEmitterId(),
                                              GetGunAudioEmitterTransform(mgr), CVector3f::skUpVector, false, false,
                                              0x7f, GetAreaId().Value());
      SetMuted(false);
    } else if (mData.mFreezeTimeout) {
      mFreezeRemainingTime -= dt;
    }
  } else {
    mFreezeRemainingTime = 0.f;
  }
}

void CScriptGunTurretMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  CPhysicsActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Activate: {
    const bool firstPerson = IsPlayerInFirstPerson(mgr);
    if (mCollisionManager.get() != nullptr) {
      mCollisionManager->SetActive(mgr, firstPerson);
    }
    if (mBallCollisionManager.get() != nullptr) {
      mBallCollisionManager->SetActive(mgr, !firstPerson);
    }
    break;
  }
  case kSM_Deactivate:
    if (mCollisionManager.get() != nullptr) {
      mCollisionManager->SetActive(mgr, false);
    }
    if (mBallCollisionManager.get() != nullptr) {
      mBallCollisionManager->SetActive(mgr, false);
    }
    break;
  case kSM_SetToMax:
    mFrozen = false;
    SetMuted(false);
    break;
  case kSM_SetToZero:
    mFrozen = true;
    SetMuted(true);
    break;
  case kSM_Start:
    if (mType == kTC_Base && mState == kTS_Inactive) {
      mScriptedStart = true;
    }
    break;
  case kSM_Stop:
    if (mType == kTC_Base && mState != kTS_Deactivate && mState != kTS_DeactivateFromReady &&
        mState != kTS_Deactivating) {
      SetTurretState(mHasBeenActivated ? kTS_DeactivatingFromReady : kTS_Deactivating, mgr);
    }
    break;
  case kSM_Action:
    if (mType == kTC_Gun) {
      LaunchProjectile(mgr);
    } else if (mType == kTC_Base) {
      PlayAdditiveFlinchAnimation(mgr);
    }
    break;
  case kSM_Registered:
    mExternalData.SetupProxy(mgr, *GetOwnerGOC());
    if (mType == kTC_Gun) {
      SetupCollisionManager(mgr);
    } else if (mType == kTC_Base) {
      if (mData.mExtensionModel != CObjectId::Invalid()) {
        const CVector3f& scale = GetModelData()->GetScale();
        // assign: rstl's own class has no moving operator= yet.
        mExtensionModel.assign(rstl::move(*rstl::optional_object< CModelDataMP1 >(CModelDataMP1(
            *GetOwnerGOC(), CStaticResMPT(mData.mExtensionModel, CScale3f(scale.GetX(), scale.GetY(), scale.GetZ())),
            CModelLightingDataMP1::Default()))));
        const CAABox bounds = mExtensionModel->GetBounds();
        mExtensionRange = bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY();
      }
      SetTurretState(kTS_Inactive, mgr);
    }
    break;
  case kSM_Deleted:
    if (mTargetingSound.IsValid()) {
      mTargetingSound.Stop();
      mTargetingSound.SetNull();
    }
    if (mCollisionManager.get() != nullptr) {
      mCollisionManager->Destroy(mgr);
    }
    if (mBallCollisionManager.get() != nullptr) {
      mBallCollisionManager->Destroy(mgr);
    }
    mExtensionModel.clear();
    break;
  case kSM_InitializedInArea: {
    if (mType != kTC_Base) {
      break;
    }
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
      if (!IsMP1Connection(mgr, *it, kSS_Play, kSM_Activate, true)) {
        continue;
      }
      const TUniqueId id = logic.GetIdForScript(it->mTarget);
      if (CScriptGunTurretMP1* gun = TCastToPtr< CScriptGunTurretMP1 >(logic.ObjectById(id))) {
        mGunId = id;
        mLastGunHP = gun->HealthInfo(mgr)->GetHP();
        break;
      }
    }
    break;
  }
  case kSM_Damage: {
    if (mType != kTC_Gun || !(HealthInfo(mgr)->GetHP() <= 0.f)) {
      break;
    }
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (const CGameProjectileMP1* projectile = TCastToConstPtr< CGameProjectileMP1 >(logic.GetObjectById(sender))) {
      if ((projectile->GetAttribField() & CWeaponMP1::kPA_Wave) == CWeaponMP1::kPA_Wave) {
        mState = kTS_Frenzy;
        RemoveMaterial(kMT_Target, kMT_Orbit, mgr);
        logic.GetPlayer()->TryToBreakOrbit(GetUniqueId(), CPlayerMP1::kOB_ActivateOrbitSource, mgr);
        mFreezeRemainingTime = 0.f;
      }
    }
    break;
  }
  case kSM_SuspendedMove:
    if (mCollisionManager.get() != nullptr) {
      mCollisionManager->ProcessAIUpdateDisabled(mgr);
    }
    if (mBallCollisionManager.get() != nullptr) {
      mBallCollisionManager->ProcessAIUpdateDisabled(mgr);
    }
    break;
  default:
    break;
  }
}

bool CScriptGunTurretMP1::IsPlayerInFirstPerson(const CStateManager& mgr) const {
  return GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Morphed;
}

void CScriptGunTurretMP1::SetupCollisionManager(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const bool firstPerson = IsPlayerInFirstPerson(mgr);
  rstl::vector< SJointCollisionDescriptionMP1 > descriptions;
  descriptions.reserve(2);
  rstl::vector< SJointCollisionDescriptionMP1 > ballDescriptions;
  ballDescriptions.reserve(1);
  const CAnimDataMP1* const anim = GetAnimationData();
  mGunSegment = anim->GetLocatorSegId(rstl::string_l(skGunLCTRName));
  const CSegId blastSegment = anim->GetLocatorSegId(rstl::string_l(skBlastLCTRName));
  const SJointCollisionDescriptionMP1 gunDescription = SJointCollisionDescriptionMP1::SphereSubdivideCollision(
      mGunSegment, blastSegment, skCollisionActorRadiusFP, skCollisionActorSpacing,
      SJointCollisionDescriptionMP1::kOT_One, rstl::string_l(skGunLCTRName), skCollisionActorMass);
  descriptions.push_back(gunDescription);
  const SJointCollisionDescriptionMP1 blastDescription = SJointCollisionDescriptionMP1::SphereCollision(
      blastSegment, skGunTipCollisionRadius, rstl::string_l(skBlastLCTRName), skCollisionActorMass);
  descriptions.push_back(blastDescription);
  mCollisionManager.reset(NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), descriptions, true));
  mCollisionManager->SetActive(mgr, GetActive() && firstPerson);
  for (uint i = 0; i < mCollisionManager->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& description = mCollisionManager->GetCollisionDescFromIndex(i);
    const TUniqueId id = description.mActorId;
    if (CCollisionActorMP1* const actor = TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(id))) {
      actor->AddMaterial(kMT_ProjectilePassthrough, kMT_Immovable, mgr);
      actor->SetMaterialFilter(
          mgr, CMaterialFilterMP1::MakeIncludeExclude(
                   CMaterialListMP1(kMT_Player),
                   CMaterialListMP1(kMT_NoPlatformCollision, kMT_Character, kMT_NoStaticCollision)));
      if (description.mName == rstl::string_l(skBlastLCTRName)) {
        mCollisionActor = id;
      }
    }
  }
  const SJointCollisionDescriptionMP1 ballDescription = SJointCollisionDescriptionMP1::SphereCollision(
      mGunSegment, skCollisionActorRadiusMB, rstl::string_l(skGunLCTRName), skCollisionActorMass);
  ballDescriptions.push_back(ballDescription);
  mBallCollisionManager.reset(NEW CCollisionActorManagerMP1(mgr, GetUniqueId(), GetAreaId(), ballDescriptions, true));
  mBallCollisionManager->SetActive(mgr, GetActive() && !firstPerson);
  for (uint i = 0; i < mBallCollisionManager->GetNumCollisionActors(); ++i) {
    const SJointCollisionDescriptionMP1& description = mBallCollisionManager->GetCollisionDescFromIndex(i);
    if (CCollisionActorMP1* const actor =
            TCastToPtr< CCollisionActorMP1 >(logic.ObjectById(description.mActorId))) {
      actor->AddMaterial(kMT_ProjectilePassthrough, kMT_Immovable, mgr);
      actor->SetMaterialFilter(
          mgr, CMaterialFilterMP1::MakeIncludeExclude(
                   CMaterialListMP1(kMT_Player),
                   CMaterialListMP1(kMT_NoPlatformCollision, kMT_Character, kMT_NoStaticCollision)));
    }
  }
  CMaterialFilterMP1 filter = GetMaterialFilter();
  filter.ExcludeList().Add(kMT_CollisionActor);
  SetMaterialFilter(mgr, filter);
}

void CScriptGunTurretMP1::SetTurretState(ETurretState state, CStateManager& mgr) {
  if (state >= kTS_Destroyed && state <= kTS_Frenzy) {
    if (mState != kTS_Invalid) {
      ProcessState(kStateMsg_Deactivate, 0.f, mgr);
    }
    mState = state;
    mCurStateTime = 0.f;
    ProcessState(kStateMsg_Activate, 0.f, mgr);
  }
}

void CScriptGunTurretMP1::LaunchProjectile(CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!mProjectileInfo.Token().TryToCache() || !logic.CanCreateProjectile(GetUniqueId(), kWT_AI, 8)) {
    return;
  }
  const CTransform4f blastXf = GetLocatorTransform(rstl::string_l(skBlastLCTRName));
  const CVector3f projectilePos = GetTranslation() + GetTransform().Rotate(blastXf.GetTranslation());
  CVector3f lookPos = mTargetPosition;
  const CVector3f front = GetTransform().GetColumn(2);
  const CVector3f delta = mTargetPosition - projectilePos;
  if (CVector3f::GetAngleDiff(front, delta) > skFireProjectileRadThreshold) {
    if (delta.IsNormalizable()) {
      const CVector3f dir = CVector3f::Slerp(front, delta.AsNormalized(), CRelAngle::FromRadians(skFireProjectileRadThreshold));
      lookPos = projectilePos + delta.Magnitude() * dir;
    } else {
      lookPos = projectilePos + front;
    }
  } else if (!delta.IsNormalizable()) {
    lookPos = projectilePos + front;
  }
  const CTransform4f projectileXf =
      CTransform4f::LookAt(projectilePos, lookPos, CVector3f::skUpVector, 1.9073486e-06f);
  const TUniqueId id = CEnergyProjectileMP1GOC::CreateEnergyProjectileGameObject(
      true, mgr, mProjectileInfo.Token(), kWT_AI, projectileXf, kMT_Character, mProjectileInfo.GetDamage(),
      GetUniqueId(), GetAreaId(), kInvalidUniqueId, 0, false, CVector3f::skOneVector, mVisorEffectDesc,
      mVisorElectricDesc, mData.mVisorSound, false, 1.f);
  if (CEnergyProjectileMP1* const projectile = TCastToPtr< CEnergyProjectileMP1 >(logic.ObjectById(id))) {
    const CPASAnimParmData parms(pas::kAS_ProjectileAttack, CPASAnimParm::FromEnum(1), CPASAnimParm::FromReal32(90.f),
                                 CPASAnimParm::FromEnum(skStateToLocoTypeLookup[mState]));
    const rstl::pair< float, int > anim = GetAnimationData()->FindBestPASAnimation(parms, Area()->Random(), -1);
    if (anim.first > 0.f) {
      AnimationData()->SetAnimation(CAnimPlaybackParmsMP1(anim.second, CAnimPlaybackParmsMP1::kL_No, false));
    }
    projectile->SetHitsMorphBallShape(mData.x166_);
  }
}

void CScriptGunTurretMP1::PlayAdditiveFlinchAnimation(CStateManager&) {
  const CPASAnimParmData parms(pas::kAS_AdditiveFlinch);
  const rstl::pair< float, int > best = GetAnimationData()->FindBestPASAnimation(parms, Area()->Random(), -1);
  if (best.first > 0.f) {
    AnimationData()->AddAdditiveAnimation(best.second, 1.f, false, true);
  }
}

void CScriptGunTurretMP1::Render(const CStateManager& mgr) const {
  CPhysicsActorMP1::Render(mgr);
  if (mType == kTC_Base && mExtensionModel.valid() && mExtensionT > 0.f) {
    CTransform4f xf = GetTransform();
    xf.SetTranslation(mExtensionOffset + mExtensionRange * (0.5f * CVector3f::skDownVector));
    mExtensionModel->Render(*GameLogicMP1(mgr).RenderCommandState(), mgr, xf, CModelFlagsMPT::Normal(), nullptr);
  }
  if (mType != kTC_Gun) {
    return;
  }
  if (mFrozen) {
    const CModelDataMP1* const model = GetModelData();
    const float time = mgr.GameData()->GetRenderTime() - x908_;
    model->RenderIcy(*GameLogicMP1(mgr).RenderCommandState(), mgr, GetTransform(), Get_x1c4(), time,
                     GetIceDarkeningFactor());
    return;
  }
  switch (mState) {
  case kTS_Deactivate:
  case kTS_DeactivateFromReady:
  case kTS_Deactivating:
  case kTS_DeactivatingFromReady:
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mDeactivateLight, 1.f);
    break;
  case kTS_Inactive:
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mIdleLight, 1.f);
    break;
  case kTS_PanningA:
  case kTS_PanningB:
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mPanningEffect, 1.f);
    break;
  case kTS_Ready:
  case kTS_Targeting:
  case kTS_Firing:
  case kTS_ExitTargeting:
  case kTS_Frenzy:
    NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mTargetingLight, 1.f);
    if (mState == kTS_Firing) {
      NParticleUtilsMP1::render_particle(mgr, *GameLogicMP1(mgr).RenderCommandState(), *mChargingEffect, 1.f);
    }
    break;
  default:
    break;
  }
}

rstl::optional_object< CAABox > CScriptGunTurretMP1::GetTouchBounds() const {
  if (GetActive() && GetMaterialList().HasMaterial(kMT_Solid)) {
    return GetBoundingBox();
  }
  return rstl::optional_object< CAABox >();
}

void CScriptGunTurretMP1::Touch(CActorMP1& other, CStateManager& mgr) {
  if (mType != kTC_Gun) {
    return;
  }
  if (const CGameProjectileMP1* projectile = TCastToPtr< CGameProjectileMP1 >(other)) {
    if (projectile->GetOwnerId() == GameLogicMP1(mgr).GetPlayer()->GetUniqueId()) {
      const CDamageVulnerabilityMP1* const vulnerability = GetDamageVulnerability();
      if (!mDead && mState != kTS_Frenzy &&
          (projectile->GetAttribField() & CWeaponMP1::kPA_Ice) == CWeaponMP1::kPA_Ice &&
          vulnerability->WeaponHits(CWeaponModeMP1(kWT_Ice), CDamageVulnerabilityMP1::kRD_No)) {
        if (!mFrozen) {
          x908_ = mgr.GameData()->GetRenderTime();
        }
        mFrozen = true;
        SendScriptMsgs(kSS_Zero, mgr, kSM_None);
        mFreezeRemainingTime = mData.mFreezeDuration + Area()->Random().Float() * mData.mFreezeVariance;
        SetMuted(true);
      }
      SendScriptMsgs(kSS_Damage, mgr, kSM_None);
    }
  }
}

CVector3f CScriptGunTurretMP1::GetAimPosition(const CStateManager&, float) const {
  if (mType == kTC_Gun) {
    const CTransform4f locatorXf = GetLocatorTransform(rstl::string_l(skGunLCTRName));
    return GetTranslation() + GetTransform().Rotate(locatorXf.GetTranslation());
  }
  return GetTranslation();
}

CVector3f CScriptGunTurretMP1::GetOrbitPosition(const CStateManager& mgr) const { return GetAimPosition(mgr, 0.f); }

float CScriptGunTurretMP1::GetScanObjectIndicatorOffset(const CStateManager&) const {
  const CAABox bounds =
      HasModelData() && HasAnimation() ? GetAnimationData()->GetBoundsWS() : GetRenderBoundsCached();
  const float x = bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX();
  const float y = bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY();
  const float z = bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ();
  const float extent = y > x ? y : x;
  return (extent > z ? extent : z) * 0.62f;
}

void CScriptGunTurretMP1::ProcessState(EStateMsg msg, float dt, CStateManager& mgr) {
  switch (mState) {
  case kTS_Deactivating:
  case kTS_DeactivatingFromReady:
    ProcessDeactivatingState(msg, dt, mgr);
    break;
  case kTS_Inactive:
    ProcessInactiveState(msg, dt, mgr);
    break;
  case kTS_Ready:
    ProcessReadyState(msg, dt, mgr);
    break;
  case kTS_PanningA:
  case kTS_PanningB:
    ProcessPanningState(msg, dt, mgr);
    break;
  case kTS_Targeting:
  case kTS_Firing:
    ProcessTargettingState(msg, dt, mgr);
    break;
  case kTS_ExitTargeting:
    ProcessExitTargettingState(msg, dt, mgr);
    break;
  case kTS_Frenzy:
    ProcessHaywireState(msg, dt, mgr);
    break;
  default:
    break;
  }
}

void CScriptGunTurretMP1::ProcessDeactivatingState(EStateMsg msg, float, CStateManager& mgr) {
  if (msg == kStateMsg_Update && mCurStateTime >= mData.mIntoDeactivateDelay) {
    SetTurretState(mHasBeenActivated ? kTS_DeactivateFromReady : kTS_Deactivate, mgr);
  }
}

void CScriptGunTurretMP1::ProcessInactiveState(EStateMsg msg, float dt, CStateManager& mgr) {
  switch (msg) {
  case kStateMsg_Activate:
    mCurInactiveTime = 0.f;
    mBurstSet = false;
    if (CScriptGunTurretMP1* gun = TCastToPtr< CScriptGunTurretMP1 >(GameLogicMP1(mgr).ObjectById(mGunId))) {
      mLastGunHP = gun->HealthInfo(mgr)->GetHP();
    }
    break;
  case kStateMsg_Update: {
    bool forceActivate = false;
    if (mGunId != kInvalidUniqueId) {
      if (CScriptGunTurretMP1* gun = TCastToPtr< CScriptGunTurretMP1 >(GameLogicMP1(mgr).ObjectById(mGunId))) {
        forceActivate = gun->HealthInfo(mgr)->GetHP() < mLastGunHP;
      }
    }
    if (mData.mScriptedStartOnly ? (forceActivate || mScriptedStart)
                                 : (forceActivate || mScriptedStart || InDetectionRange(mgr))) {
      mCurInactiveTime += dt;
      if (forceActivate || mCurInactiveTime >= mData.mIntoActivateDelay) {
        SetTurretState(kTS_Ready, mgr);
      }
    } else if (mIdleLight.get() != nullptr) {
      SetLightActive(mIdleLight, true, mData.mParticleLights);
    }
    break;
  }
  case kStateMsg_Deactivate:
    mHasBeenActivated = true;
    if (mIdleLight.get() != nullptr) {
      SetLightActive(mIdleLight, false, false);
    }
    if (CScriptGunTurretMP1* gun = TCastToPtr< CScriptGunTurretMP1 >(GameLogicMP1(mgr).ObjectById(mGunId))) {
      mLastGunHP = gun->HealthInfo(mgr)->GetHP();
    }
    break;
  }
}

void CScriptGunTurretMP1::ProcessReadyState(EStateMsg msg, float dt, CStateManager& mgr) {
  switch (msg) {
  case kStateMsg_Activate:
    mCurActiveTime = 0.f;
    break;
  case kStateMsg_Update:
    mCurActiveTime += dt;
    if (mCurActiveTime >= mData.mPanStartTime) {
      if (IsPlayerInFiringRange(mgr) && InDetectionRange(mgr)) {
        SetTurretState(kTS_Targeting, mgr);
        NMP1AudioUtils::CSfxManager::AddEmitter(mData.mLockOnSound, *GetOwnerGOC(), GetGunAudioEmitterId(),
                                                GetGunAudioEmitterTransform(mgr), CVector3f::skUpVector, false, false,
                                                0x7f, GetAreaId().Value());
      } else {
        SetTurretState(kTS_PanningA, mgr);
        mCurPanTime = 0.f;
      }
    }
    break;
  default:
    break;
  }
}

void CScriptGunTurretMP1::ProcessPanningState(EStateMsg msg, float dt, CStateManager& mgr) {
  switch (msg) {
  case kStateMsg_Activate:
    mCurActiveTime = 0.f;
    break;
  case kStateMsg_Update:
    if (IsPlayerInFiringRange(mgr) && InDetectionRange(mgr)) {
      SetTurretState(kTS_Targeting, mgr);
      NMP1AudioUtils::CSfxManager::AddEmitter(mData.mLockOnSound, *GetOwnerGOC(), GetGunAudioEmitterId(),
                                              GetGunAudioEmitterTransform(mgr), CVector3f::skUpVector, false, false,
                                              0x7f, GetAreaId().Value());
    } else {
      mCurActiveTime += dt;
      mCurPanTime += dt;
      if (mCurPanTime >= mData.mTotalPanSearchTime && !mExtensionModel.valid() && !mData.mScriptedStartOnly) {
        SetTurretState(kTS_Inactive, mgr);
        mScriptedStart = mHasBeenActivated = false;
      } else if (mCurActiveTime >= mData.mPanHoldTime) {
        SetTurretState(mState == kTS_PanningA ? kTS_PanningB : kTS_PanningA, mgr);
      }
    }
    break;
  default:
    break;
  }
}

void CScriptGunTurretMP1::ProcessTargettingState(EStateMsg msg, float dt, CStateManager& mgr) {
  switch (msg) {
  case kStateMsg_Activate:
    mCurActiveTime = 0.f;
    break;
  case kStateMsg_Update:
    if (mFiredWithSetBurst || InDetectionRange(mgr)) {
      UpdateTargettingMode(dt, mgr);
      if (mGunId != kInvalidUniqueId) {
        CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
        if (CScriptGunTurretMP1* const gun = TCastToPtr< CScriptGunTurretMP1 >(logic.ObjectById(mGunId))) {
          CVector3f intercept = mTargetPosition;
          if (IsPlayerInFiringRange(mgr)) {
            const CTransform4f blastXf = gun->GetLocatorTransform(rstl::string_l(skBlastLCTRName));
            const CVector3f blastPos = gun->GetTranslation() + gun->GetTransform().Rotate(blastXf.GetTranslation());
            mTargetPosition = logic.GetPlayer()->GetAimPosition(mgr, 0.f);
            intercept = mProjectileInfo.PredictInterceptPos(mgr, blastPos, logic.GetPlayer()->GetAimPosition(mgr, 0.f),
                                                            *logic.GetPlayer(), false, dt);
          }
          const CVector3f targetDelta = mTargetPosition - gun->GetTranslation();
          const CVector3f error = gun->GetTransform().Rotate(
              mBurstFire.GetDistanceCompensatedError(targetDelta.Magnitude(), skShotErrorCompensationRange));
          gun->mTargetPosition = mTargetPosition + (intercept - mTargetPosition + error);
        }
      }

      CVector3f targetDelta = mTargetPosition - GetTranslation();
      targetDelta.SetY(0.f);
      if (targetDelta.IsNormalizable()) {
        const CVector3f targetDir = targetDelta.AsNormalized();
        const CVector3f front = GetTransform().GetColumn(2);
        const float angle = rstl::min_val(CVector3f::GetAngleDiff(targetDir, front), mData.mTurnSpeed * dt);
        const CQuaternion rotation = CQuaternion::LookAt(
            CUnitVector3f(front.GetX(), front.GetY(), front.GetZ()),
            CUnitVector3f(targetDir.GetX(), targetDir.GetY(), targetDir.GetZ()), CRelAngle::FromRadians(angle));
        RotateInOneFrameOR(
            mgr, CQuaternion(rotation.GetScalar(), GetTransform().TransposeRotate(rotation.GetVector())), dt);
      }
      if (ShouldFire(mgr)) {
        SendScriptMsgs(kSS_Attack, mgr, kSM_None);
        mFiredWithSetBurst = true;
      }
      mCurActiveTime = 0.f;
    } else {
      if (mState == kTS_Firing) {
        mState = kTS_Targeting;
        if (CScriptGunTurretMP1* const gun =
                TCastToPtr< CScriptGunTurretMP1 >(GameLogicMP1(mgr).ObjectById(mGunId))) {
          gun->mState = mState;
          gun->StopTurretChargeEffect();
        }
      }
      mCurActiveTime += dt;
      if (mCurActiveTime >= skExitTargettingTime) {
        SetTurretState(kTS_ExitTargeting, mgr);
      }
    }
    break;
  case kStateMsg_Deactivate:
    mNeedsStopClankSound = true;
    break;
  }
}

void CScriptGunTurretMP1::ProcessExitTargettingState(EStateMsg msg, float, CStateManager& mgr) {
  if (msg == kStateMsg_Update && mGunId != kInvalidUniqueId) {
    if (CScriptGunTurretMP1* const gun = TCastToPtr< CScriptGunTurretMP1 >(GameLogicMP1(mgr).ObjectById(mGunId))) {
      const CVector3f front = gun->GetTransform().GetColumn(2);
      const CVector3f originalFront = mOriginalFront;
      if (CVector3f::GetAngleDiff(front, originalFront) < skExitTargettingRadDiff) {
        SetTurretState(kTS_Ready, mgr);
      }
    }
  }
}

void CScriptGunTurretMP1::ProcessHaywireState(EStateMsg msg, float dt, CStateManager& mgr) {
  switch (msg) {
  case kStateMsg_Activate: {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    mFrenzyReverse = Area()->Random().Float() < 0.5f;
    mFireCycleRemainingTime = skHaywireBurstTime;
    RemoveMaterial(kMT_Target, kMT_Orbit, mgr);
    logic.GetPlayer()->TryToBreakOrbit(GetUniqueId(), CPlayerMP1::kOB_ActivateOrbitSource, mgr);
    break;
  }
  case kStateMsg_Update: {
    CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    if (mCurStateTime >= mData.mFrenzyDuration) {
      SetTurretState(kTS_Destroyed, mgr);
      if (CScriptGunTurretMP1* const gun = TCastToPtr< CScriptGunTurretMP1 >(logic.ObjectById(mGunId))) {
        gun->mState = kTS_Destroyed;
      }
      break;
    }
    const CVector3f front = GetTransform().GetColumn(2);
    if (mFrenzyReverse) {
      if (CVector3f::Dot(front, mOriginalRight) < 0.f &&
          CVector3f::GetAngleDiff(mOriginalFront, front) >= CMath::skPi / 4.f) {
        mFrenzyReverse = false;
      }
    } else if (CVector3f::Dot(front, mOriginalRight) > 0.f &&
               CVector3f::GetAngleDiff(mOriginalFront, front) >= CMath::skPi / 4.f) {
      mFrenzyReverse = true;
    }
    if (CScriptGunTurretMP1* const gun = TCastToPtr< CScriptGunTurretMP1 >(logic.ObjectById(mGunId))) {
      mFireCycleRemainingTime -= dt;
      if (mFireCycleRemainingTime < 0.f) {
        mTargetPosition = gun->GetTranslation() + 100.f * gun->GetTransform().GetColumn(2);
        SendScriptMsgs(kSS_Attack, mgr, kSM_None);
        mFireCycleRemainingTime = skHaywireBurstTime;
      }
    }
    break;
  }
  default:
    break;
  }
}

bool CScriptGunTurretMP1::InDetectionRange(CStateManager& mgr) const {
  const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  if (!(CVector3f::Dot(delta, CVector3f::skDownVector) >= 0.f) &&
      !(CVector3f::GetAngleDiff(GetTransform().GetColumn(2), delta) <=
        20.f * (CMath::skPi / 180.f))) {
    return false;
  }
  if (delta.MagSquared() <= mData.mDetectionRange * mData.mDetectionRange &&
      (mData.mDetectionZRange == 0.f || __builtin_fabsf(delta.GetY()) < mData.mDetectionZRange)) {
    return LineOfSightTest(mgr);
  }
  return false;
}

bool CScriptGunTurretMP1::IsPlayerInFiringRange(CStateManager& mgr) const {
  const CVector3f delta = GameLogicMP1(mgr).GetPlayer()->GetTranslation() - GetTranslation();
  const CVector3f horizontalDelta(delta.GetX(), 0.f, delta.GetZ());
  const float dot = CVector3f::Dot(delta, mOriginalRight);
  const float angle = CVector3f::GetAngleDiff(mOriginalFront, horizontalDelta);
  if (!(angle <= (dot >= 0.f ? mData.mRightMaxAngle : mData.mLeftMaxAngle))) {
    return false;
  }
  const float pitch = CVector3f::GetAngleDiff(CVector3f::skUpVector, delta) - 0.5f * CMath::skPi;
  return pitch >= -20.f * (CMath::skPi / 180.f) && pitch <= mData.mDownMaxAngle;
}

TUniqueId CScriptGunTurretMP1::GetGunAudioEmitterId() const {
  if (mType == kTC_Base && mGunId != kInvalidUniqueId) {
    return mGunId;
  }
  return GetOwnerGOC()->GetEntityUniqueId();
}

CTransform4f CScriptGunTurretMP1::GetGunAudioEmitterTransform(const CStateManager& mgr) const {
  if (mType == kTC_Base) {
    if (mGunId != kInvalidUniqueId) {
      if (const CScriptGunTurretMP1* const gun =
              TCastToConstPtr< CScriptGunTurretMP1 >(GameLogicMP1(mgr).GetObjectById(mGunId))) {
        return gun->GetAudioEmitterTransform();
      }
    }
    return GetGunLocatorTransform(mgr, skGunLCTRName);
  }
  return CPhysicsActorMP1::GetAudioEmitterTransform();
}

void CScriptGunTurretMP1::UpdateTargettingMode(float dt, CStateManager& mgr) {
  if (GameLogicMP1(mgr).GetCameraManager()->IsInCinematicCamera()) {
    mFireCycleRemainingTime = mData.mReloadTime + Area()->Random().Float() * mData.mReloadTimeVariance;
    mHalfFireCycleDuration = 0.5f * mFireCycleRemainingTime;
  }
  if (mFireCycleRemainingTime > 0.f) {
    mFireCycleRemainingTime -= dt;
    if (mFireCycleRemainingTime < mHalfFireCycleDuration && mState != kTS_Firing) {
      NMP1AudioUtils::CSfxManager::AddEmitter(mData.mChargingSound, *GetOwnerGOC(), GetGunAudioEmitterId(),
                                              GetGunLocatorTransform(mgr, skBlastLCTRName), CVector3f::skZeroVector,
                                              false, false, 0x7f, GetAreaId().Value());
      SetTurretState(kTS_Firing, mgr);
    }
  } else {
    if (mState != kTS_Targeting) {
      SetTurretState(kTS_Targeting, mgr);
    }
    if (!mBurstFire.IsBurstSet()) {
      UpdateBurstType(mgr);
      mFireCycleRemainingTime = mData.mReloadTime + Area()->Random().Float() * mData.mReloadTimeVariance;
      mHalfFireCycleDuration = 0.5f * mFireCycleRemainingTime;
    } else {
      mBurstFire.Update(mgr, dt, *this);
    }
  }
}

bool CScriptGunTurretMP1::ShouldFire(CStateManager& mgr) const {
  if (mState == kTS_Targeting && mFireCycleRemainingTime <= 0.f && mBurstFire.ShouldFire()) {
    return IsPlayerInFiringRange(mgr);
  }
  return false;
}

void CScriptGunTurretMP1::StopTurretChargeEffect() { SetEffectActive(mChargingEffect, false); }

CTransform4f CScriptGunTurretMP1::GetGunLocatorTransform(const CStateManager& mgr, const char* locator) const {
  const CScriptGunTurretMP1* turret = this;
  if (mType == kTC_Base && mGunId != kInvalidUniqueId) {
    if (const CScriptGunTurretMP1* const gun =
            TCastToConstPtr< CScriptGunTurretMP1 >(GameLogicMP1(mgr).GetObjectById(mGunId))) {
      turret = gun;
    }
  }
  return turret->GetTransform() * turret->GetLocatorTransform(rstl::string_l(locator));
}

void CScriptGunTurretMP1::UpdateBurstType(CStateManager& mgr) {
  if (mBurstSet) {
    const CPlayerMP1* const player = GameLogicMP1(mgr).GetPlayer();
    const bool inView =
        player->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed ||
        CVector3f::Dot(GetTransform().GetColumn(2), player->GetTransform().GetColumn(2)) < 0.f;
    const int viewOffset = inView ? 0 : 3;
    const int shots = Area()->Random().RangeI(0, skExtraBurstShots) + skMinBurstShots;
    int type;
    if (shots <= 2 || mData.mNumSubsequentShots < 3) {
      type = 0;
    } else if (shots >= 5 && mData.mNumSubsequentShots > 3) {
      type = 2;
    } else {
      type = 1;
    }
    mBurstFire.SetBurstType(type + viewOffset);
  } else {
    mBurstFire.SetBurstType(mData.mNumInitialShots - skMinBurstShots);
    mBurstFire.SetFirstBurstIndex(mData.mInitialShotTableIndex);
  }
  mBurstFire.Start(mgr, *this);
  mFiredWithSetBurst = false;
  mBurstSet = true;
}

bool CScriptGunTurretMP1::IsPlayerTooClose(const CStateManager& mgr) const {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (const CCollisionActorMP1* const actor =
          TCastToConstPtr< CCollisionActorMP1 >(logic.GetObjectById(mCollisionActor))) {
    if (actor->GetActive()) {
      const CVector3f delta = logic.GetPlayer()->GetAimPosition(mgr, 0.f) - GetTranslation();
      if (delta.GetY() < 0.f) {
        const CVector3f actorDelta = actor->GetTranslation() - GetTranslation();
        float playerRadius = 0.5f;
        if (logic.GetPlayer()->GetCollisionPrimitive()) {
          const CAABox box = logic.GetPlayer()->GetCollisionPrimitive()->GetAABox();
          playerRadius = (box.GetMaxPoint().GetX() - box.GetMinPoint().GetX()) * 0.5f * 1.4142135f;
        }
        const float distance = playerRadius + (actorDelta.Magnitude() + actor->GetSphereRadius());
        return delta.MagSquared() < distance * distance;
      }
    }
  }
  return false;
}

bool CScriptGunTurretMP1::IsStopped(float dt) const {
  const CVector3f front = GetTransform().GetColumn(2);
  const CVector2f front2d(front.GetX(), front.GetZ());
  const CVector2f lastFront2d(mLastFrontVector.GetX(), mLastFrontVector.GetZ());
  return CVector2f::GetAngleDiff(lastFront2d, front2d) < dt * skStoppedTrackSpeedRadPerSec;
}

bool CScriptGunTurretMP1::LineOfSightTest(CStateManager& mgr) const {
  if (mGunId == kInvalidUniqueId) {
    return false;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CScriptGunTurretMP1* const gun = TCastToPtr< CScriptGunTurretMP1 >(logic.ObjectById(mGunId));
  if (!gun) {
    return false;
  }
  if (mBurstSet || (mState == kTS_Inactive && mExtensionModel.valid())) {
    return true;
  }
  const CTransform4f blastXf = gun->GetLocatorTransform(rstl::string_l(skBlastLCTRName));
  const CVector3f muzzlePos = gun->GetTranslation() + gun->GetTransform().Rotate(blastXf.GetTranslation());
  CVector3f dir = logic.GetPlayer()->GetAimPosition(mgr, 0.f) - muzzlePos;
  const float distance = dir.Magnitude();
  dir *= 1.f / distance;
  TEntityList nearList;
  logic.BuildNearList(nearList, muzzlePos, dir, distance, skLineOfSightFilter, gun);
  TUniqueId id = kInvalidUniqueId;
  return !logic.RayWorldIntersection(id, muzzlePos, dir, distance, skLineOfSightCollisionFilter, nearList).IsValid();
}

CHealthInfoMP1* CScriptGunTurretMP1::HealthInfo(CStateManager&) { return &mHealthInfo; }

const CDamageVulnerabilityMP1* CScriptGunTurretMP1::GetDamageVulnerability() const { return &mDamageVulnerability; }

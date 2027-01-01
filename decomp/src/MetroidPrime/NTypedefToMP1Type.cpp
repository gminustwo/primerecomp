#include "MetroidPrime/NTypedefToMP1Type.hpp"

#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CAnimationParametersMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CGrappleParametersMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/Cameras/CCameraShakeDataMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPoisonInfoMP1.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/NScriptLoader_TypedefMPT.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAmplitudeEnvelope_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAmplitude_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags2_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags3_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags4_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags5_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags6_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags7_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags9_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlameThrowerInfo_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlare1_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGrappleInfo_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealth_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHorizontalMotion2_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHorizontalMotion_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIdleCameraShakeData_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInterpolateFlags_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntroBossAttack_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLighting_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrNearFarPlane_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPoisonMissileCloud_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScannable_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSecondaryEffect_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVisor_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"
#include "MetroidPrime/Weapons/CBeamInfoMP1.hpp"
#include "MetroidPrime/Weapons/CFlameInfoMP1.hpp"
#include "MetroidPrime/Weapons/CWeaponAssetInfoMP1.hpp"
#include "rstl/string.inl"

namespace NTypedefToMP1Type {

CVector3f SLdrMP1BasisVectorToRS14BasisVector3f(const SLdrVector_MP1Typedef& from) {
  return CVector3f(-from.mX, from.mZ, from.mY);
}

CVector3f SLdrXYZVectorToXZYVector3f(const SLdrVector_MP1Typedef& from) {
  return CVector3f(from.mX, from.mZ, from.mY);
}

CDamageInfoMP1 SLdrContactDamageToDamageInfoMP1(const SLdrContactDamage_MP1Typedef& from) {
  return CDamageInfoMP1(CWeaponModeMP1(EWeaponType(from.mWeaponType)), from.mDamage, from.mRadius, from.mKnockback,
                        from.x0_, from.x20_, CDataEnumValue::Invalid(), false);
}

CHealthInfoMP1 SLdrHealthToHealthInfoMP1(const SLdrHealth_MP1Typedef& from) {
  return CHealthInfoMP1(from.mHealth, from.mKnockbackResistance);
}

CDamageVulnerabilityMP1
SLdrVulnerabilityToVulnerabilityMP1(const SLdrVulnerability_MP1Typedef& from) {
  return CDamageVulnerabilityMP1(from);
}

CColor4f SLdrColorToColor4f(const SLdrColor_MP1Typedef& from) {
  return CColor4f(from.mR, from.mG, from.mB, from.mA);
}

CLightParametersMP1
SLdrLighting_MP1TypedefToLightParametersMP1(const SLdrLighting_MP1Typedef& from) {
  return CLightParametersMP1(SLdrColorToColor4f(from.mColor),
                             CColor4f::ScaleRGB(from.x1c_, from.x50_), from.x58_, from.x59_,
                             from.x5a_);
}

CScannableParametersMP1
SLdrScannable_MP1TypedefToScannableParametersMP1(const SLdrScannable_MP1Typedef& from) {
  return CScannableParametersMP1(from.mScanId);
}

CVisorParametersMP1 SLdrVisor_MP1TypedefToVisorParametersMP1(const SLdrVisor_MP1Typedef& from) {
  return CVisorParametersMP1(from.mMask, from.x5_, from.mScanPassthrough);
}

CActorParametersMP1
SLdrActorInformation_MP1TypedefToActorParametersMP1(const SLdrActorInformation_MP1Typedef& from) {
  return CActorParametersMP1(
      SLdrLighting_MP1TypedefToLightParametersMP1(from.mLighting),
      SLdrScannable_MP1TypedefToScannableParametersMP1(from.mScannable),
      CActorParametersMP1::TModelIds(from.mXRayModel, from.mXRaySkin),
      CActorParametersMP1::TModelIds(from.mInfraModel, from.mInfraSkin), from.mFrozenModel,
      SLdrVisor_MP1TypedefToVisorParametersMP1(from.mVisor), from.mUseGlobalRenderTime, from.mFadeInTime, from.mFadeOutTime,
      from.xdf_, from.mHotInThermal, from.mForceRenderUnsorted, from.xe4_, from.xe5_, from.mNoSortThermal, from.xe6_, from.mThermalHeat,
      from.mParticleThermalHeat, from.mSortBias, NGameWater::EWaterSortType(from.mWaterSortType));
}

CAnimationParametersMP1
SLdrAnimSet_MP1TypedefToAnimationParametersMP1(const SLdrAnimSet_MP1Typedef& from) {
  return CAnimationParametersMP1(from.mACSFile, from.mCharacter, from.mDefaultAnim);
}

rstl::optional_object< CVisorFlareMP1::CFlareDefMP1 >
SLdrFlare1_MP1TypeDefToFlareDefMP1(const CObjectId& owner, const SLdrFlare1_MP1Typedef& from) {
  if (from.mTexture == CObjectId::Invalid()) {
    return rstl::optional_object< CVisorFlareMP1::CFlareDefMP1 >();
  }
  return CVisorFlareMP1::CFlareDefMP1(owner, from.mTexture, from.mPosition, from.mScale,
                                      SLdrColorToColor4f(from.mColor));
}

CCameraShakeEnvelope
SLdrAmplitude_MP1TypedefToCameraShakeEnvelope(const SLdrAmplitude_MP1Typedef& from) {
  return CCameraShakeEnvelope(SLdrFlags4_MP1TypedefToFlags(from.mFlags4), from.mAttackTime, from.mSustainTime,
                              from.mDuration, from.mMagnitude);
}

uint SLdrFlags4_MP1TypedefToFlags(const SLdrFlags4_MP1Typedef& from) { return from.x1_; }

CCameraShakeAxisData SLdrHorizontalMotion2_MP1TypedefToCameraShakeAxisData(
    const SLdrHorizontalMotion2_MP1Typedef& from) {
  return CCameraShakeAxisData(SLdrFlags3_MP1TypedefToFlags(from.mFlags3),
                              SLdrAmplitude_MP1TypedefToCameraShakeEnvelope(from.mAM),
                              SLdrAmplitude_MP1TypedefToCameraShakeEnvelope(from.mFM));
}

uint SLdrFlags3_MP1TypedefToFlags(const SLdrFlags3_MP1Typedef& from) { return from.x1_; }

CGrappleParametersMP1
SLdrGrappleInfo_MP1TypedefToGrappleParametersMP1(const SLdrGrappleInfo_MP1Typedef& from) {
  return CGrappleParametersMP1(from.x0_, from.x4_, from.x8_, from.xc_, from.x10_, from.x14_,
                               from.x18_, from.x1c_, from.x20_, from.x24_, from.x28_,
                               from.mLockSwingTurn);
}

CVector2f SLdrNearFarPlaneToVector2f(const SLdrNearFarPlane_MP1Typedef& from) {
  return CVector2f(from.mNearPlane, from.mFarPlane);
}

uint SLdrFlags_MP1TypedefToFlags(const SLdrFlags_MP1Typedef& from) {
  return NScriptLoader_TypedefMPT::ordered_bools_to_flags(
      {from.x1_, from.x2_, from.x3_, from.x4_, from.x5_, from.x6_, from.x7_, from.x8_, from.x9_, from.xa_, from.xb_, from.xc_, from.xd_, from.xe_, from.xf_, from.x10_, from.x11_, from.x12_, from.x13_, from.x14_, from.x15_, from.x16_});
}

CPatternedInfoMP1 SLdrPatterned_MP1TypedefToPatternedInfoMP1(const SLdrPatterned_MP1Typedef& from) {
  const CDamageInfoMP1 contactDamage = SLdrContactDamageToDamageInfoMP1(from.mContactDamage);
  const CHealthInfoMP1 health = SLdrHealthToHealthInfoMP1(from.mHealth);
  const CDamageVulnerabilityMP1 vulnerability =
      SLdrVulnerabilityToVulnerabilityMP1(from.mVulnerability);
  // Remastered has a size and a place of its own for the collision.
  const float halfExtent = from.x201_ ? from.x1d4_ : from.mHalfExtent;
  const float height = from.x201_ ? from.x1d8_ : from.mHeight;
  const CVector3f bodyOrigin =
      from.x202_ ? from.xc_ : SLdrMP1BasisVectorToRS14BasisVector3f(from.mBodyOrigin);
  const CObjectId deathSfx = from.mDeathSfx;
  const CAnimationParametersMP1 anim = SLdrAnimSet_MP1TypedefToAnimationParametersMP1(from.mAnimSet);
  return CPatternedInfoMP1(
      from.mMass, from.mSpeed, from.mTurnSpeed, from.mDetectionRange, from.mDetectionHeightRange, from.mDetectionAngle, from.mMinAttackRange,
      from.mMaxAttackRange, from.mAverageAttackTime, from.mAttackTimeVariation, from.mLeashRadius, from.mPlayerLeashRadius, from.mPlayerLeashTime, contactDamage,
      from.mDamageWaitTime, health, vulnerability, halfExtent, height, bodyOrigin, from.x203_, from.mStepUpHeight,
      from.mXDamage, from.mFrozenXDamage, from.mXDamageDelay, deathSfx, anim.GetACSFile(), anim.GetCharacter(),
      anim.GetInitialAnimation(), from.mActive, from.mStateMachineId, from.mIntoFreezeDur, from.mOutOfFreezeDur, from.mFreezeDur,
      from.mPathfindingIndex, SLdrMP1BasisVectorToRS14BasisVector3f(from.mParticle1Scale), from.mParticle1, from.mElectric,
      SLdrMP1BasisVectorToRS14BasisVector3f(from.mParticle2Scale), from.mParticle2, from.mIceShatterSfx, from.x88_, from.x205_,
      from.x206_, from.mShadowStrength, from.x207_, from.x208_, from.x209_);
}

CBeamInfoMP1
SLdrIntroBossAttack_MP1TypedefToBeamInfoMP1(const SLdrIntroBossAttack_MP1Typedef& from) {
  return CBeamInfoMP1(from.mBeamAttributes, from.mContactFxId, from.mPulseFxId, from.mTextureId, from.mGlowTextureId, int(from.mLength),
                      from.mRadius, from.mExpansionSpeed, from.mLifeTime, from.mPulseSpeed, from.mShutdownTime, from.mContactFxScale, from.mPulseFxScale,
                      from.mTravelSpeed, SLdrColorToColor4f(from.mInnerColor), SLdrColorToColor4f(from.mOuterColor));
}

CFlameInfoMP1
SLdrFlameThrowerInfo_MP1TypedefToFlameInfoMP1(const SLdrFlameThrowerInfo_MP1Typedef& from) {
  return CFlameInfoMP1(6, from.mAttributes, from.mFlameFxId, CObjectId::Invalid(), from.x10_, from.mLength,
                       from.x28_, from.x2c_, from.x30_);
}

CCameraShakeDataMP1 SLdrIdleCameraShakeData_MP1TypedefToCameraShakeDataMP1(
    const SLdrIdleCameraShakeData_MP1Typedef& from) {
  return CCameraShakeDataMP1::CreateFromData(
      SLdrHorizontalMotion_MP1TypedefToCameraShakeAxisData(from.mShakerX),
      SLdrHorizontalMotion_MP1TypedefToCameraShakeAxisData(from.mShakerY),
      SLdrHorizontalMotion_MP1TypedefToCameraShakeAxisData(from.mShakerZ), from.mDuration, from.mUseDistance,
      from.mSfxDist, from.mOverrideDuration, from.mOverrideDistance, from.mUseOverride,
      NCameraShakeDataMP1::ECameraShakerOverrideType(from.mCameraShakerOverrideTypeMP1), from.mOverrideMagnitude,
      from.mOscillationMagnitude, from.mOscillationPeriod, from.mUseRotation, from.x8c_, from.x90_, from.x94_,
      NCameraShakeDataMP1::ECameraShakerRotationOverrideDirection(
          from.mCameraShakerRotationOverrideDirection));
}

CCameraShakeAxisData
SLdrHorizontalMotion_MP1TypedefToCameraShakeAxisData(const SLdrHorizontalMotion_MP1Typedef& from) {
  return CCameraShakeAxisData(from.mUseModulation,
                              SLdrAmplitudeEnvelope_MP1TypedefToCameraShakeEnvelope(from.mAM),
                              SLdrAmplitudeEnvelope_MP1TypedefToCameraShakeEnvelope(from.mFM));
}

CCameraShakeEnvelope SLdrAmplitudeEnvelope_MP1TypedefToCameraShakeEnvelope(
    const SLdrAmplitudeEnvelope_MP1Typedef& from) {
  return CCameraShakeEnvelope(0, from.mAttackTime, from.mSustainTime, from.mDuration, from.mMagnitude);
}

CWeaponAssetInfoMP1
SLdrSecondaryEffect_MP1TypedefToWeaponAssetInfo(const SLdrSecondaryEffect_MP1Typedef& from) {
  return CWeaponAssetInfoMP1(from.x0_, from.x10_, from.x20_, from.x30_, from.x40_, from.x50_,
                             from.x60_, from.x70_);
}

CPoisonInfoMP1 SLdrPoisonMissileCloud_MP1TypedefToPoisonInfo(
    const SLdrPoisonMissileCloud_MP1Typedef& from, const CObjectId& owner) {
  return CPoisonInfoMP1(NParticleUtilsMP1::build_gen_description(from.mParticle, owner),
                        SLdrContactDamageToDamageInfoMP1(from.mContactDamage), from.mSpline,
                        from.x90_, from.x80_, from.mTexture, from.x84_, from.x88_, from.x8d_, from.x8e_,
                        from.x8f_);
}

uint SLdrFlags2_MP1TypedefToFlags(const SLdrFlags2_MP1Typedef& from) { return from.x1_; }

uint SLdrFlags5_MP1TypedefToFlags(const SLdrFlags5_MP1Typedef& from) {
  return NScriptLoader_TypedefMPT::ordered_bools_to_flags(
      {from.x1_, from.x2_, from.x3_, from.x4_, from.x5_, from.x6_});
}

uint SLdrFlags6_MP1TypedefToFlags(const SLdrFlags6_MP1Typedef& from) {
  return NScriptLoader_TypedefMPT::ordered_bools_to_flags(
      {from.x1_, from.x2_, from.x3_, from.x4_, from.x5_, from.x6_});
}

uint SLdrFlags7_MP1TypedefToFlags(const SLdrFlags7_MP1Typedef& from) {
  return NScriptLoader_TypedefMPT::ordered_bools_to_flags(
      {from.x1_, from.x2_, from.x3_, from.x4_, from.x5_, from.x6_, from.x7_, from.x8_, from.x9_, from.xa_, from.xb_, from.xc_, from.xd_, from.xe_, from.xf_, from.x10_});
}

uint SLdrFlags9_MP1TypedefToFlags(const SLdrFlags9_MP1Typedef& from) {
  return NScriptLoader_TypedefMPT::ordered_bools_to_flags(
      {from.x1_, from.x2_, from.x3_, from.x4_, from.x5_, from.x6_, from.x7_, from.x8_, from.x9_, from.xa_, from.xb_, from.xc_, from.xd_, from.xe_, from.xf_});
}

uint SLdrInterpolateFlags_MP1TypedefToFlags(const SLdrInterpolateFlags_MP1Typedef& from) {
  return NScriptLoader_TypedefMPT::ordered_bools_to_flags(
      {from.x1_, from.x2_});
}

} // namespace NTypedefToMP1Type

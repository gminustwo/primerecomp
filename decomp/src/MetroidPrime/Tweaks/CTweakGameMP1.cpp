#include "MetroidPrime/Tweaks/CTweakGameMP1.hpp"

#include "MetroidPrime/ScriptLoader/SLdrTwk_Game_MP1Typedef.hpp"

CTweakGameMP1::CTweakGameMP1(const SLdrTwk_Game_MP1Typedef& from)
: mWorldPrefix(from.mWorldPrefix)
, mDefaultRoom(from.mDefaultRoom)
, mFov(from.mFov)
, mUnknown1(from.mUnknown1)
, mUnknown2(from.mUnknown2)
, mUnknown3(from.mUnknown3)
, mSplashScreensDisabled(from.mSplashScreensDisabled)
, mUnknown5(from.mUnknown5)
, mPressStartDelay(from.mPressStartDelay)
, mWavecapIntensityNormal(from.mWavecapIntensityNormal)
, mWavecapIntensityPoison(from.mWavecapIntensityPoison)
, mWavecapIntensityLava(from.mWavecapIntensityLava)
, mRippleIntensityNormal(from.mRippleIntensityNormal)
, mRippleIntensityPoison(from.mRippleIntensityPoison)
, mRippleIntensityLava(from.mRippleIntensityLava)
, mFluidEnvBumpScale(from.mFluidEnvBumpScale)
, mWaterFogDistanceBase(from.mWaterFogDistanceBase)
, mWaterFogDistanceRange(from.mWaterFogDistanceRange)
, mGravityWaterFogDistanceBase(from.mGravityWaterFogDistanceBase)
, mGravityWaterFogDistanceRange(from.mGravityWaterFogDistanceRange)
, mHardmodeDamageMult(from.mHardmodeDamageMult)
, mHardmodeWeaponMult(from.mHardmodeWeaponMult)
, mCasualModeDamageMult(0.5f)
, mCasualModeWeaponMult(1.3f)
, x84_(from.x74_) {
  mSplashScreensDisabled = false;
}

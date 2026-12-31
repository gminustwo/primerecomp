#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrTwk_Targeting_MP1Typedef;

class CTweakTargetingMP1 : public ITweakObjectMP1, public TOneStatic< CTweakTargetingMP1 > {
public:
  struct SColorAlpha {
    CColor4f mColor;
    float mAlpha;

    inline SColorAlpha() : mColor(0.0f, 0.0f, 0.0f) {}
    inline SColorAlpha(const CColor4f& color, float alpha) : mColor(color), mAlpha(alpha) {}
  };

  // New in Remastered, and mostly constants. The members are for its reticle classes, CReticle...
  struct SReticuleTweaks {
    SReticuleTweaks();

    float x0_;
    SColorAlpha x4_;
    SColorAlpha x18_;
    SColorAlpha x2c_;
    CVector3f x40_;
    float x4c_;
    CMayaSpline x50_;
    CMayaSpline x88_;
    float xc0_;
    float xc4_;
    float xc8_;
    SColorAlpha xcc_;
    SColorAlpha xe0_;
    CVector3f xf4_;
    CVector3f x100_;
    float x10c_;
    float x110_;
    float x114_;
    float x118_;
    float x11c_;
    float x120_;
    CColor4f x124_;
    float x134_;
    SColorAlpha x138_;
    float x14c_;
    float x150_;
    float x154_;
    SColorAlpha x158_;
    SColorAlpha x16c_;
    SColorAlpha x180_;
    SColorAlpha x194_;
    float x1a8_;
    float x1ac_;
    float x1b0_;
    float x1b4_;
    float x1b8_;
    float x1bc_;
    float x1c0_;
    float x1c4_;
    float x1c8_;
    float x1cc_;
    float x1d0_;
    float x1d4_;
    float x1d8_;
    float x1dc_;
    float x1e0_;
    float x1e4_;
    CColor4f x1e8_;
    CColor4f x1f8_;
    CColor4f x208_;
    CColor4f x218_;
    CColor4f x228_;
    CColor4f x238_;
    CColor4f x248_;
    float x258_;
  };

  CTweakTargetingMP1(const SLdrTwk_Targeting_MP1Typedef& from);

  float GetMinCombatCenterScale() const;
  float GetMaxCombatCenterScale() const;
  float GetMinCombatArmScale() const;
  float GetMaxCombatArmScale() const;

  uint mTargetRadiusMode;
  float mCurrLockOnExitDuration;
  float mCurrLockOnEnterDuration;
  float mCurrLockOnSwitchDuration;
  float mLockConfirmScale;
  float mNextLockOnEnterDuration;
  float mNextLockOnExitDuration;
  float mNextLockOnSwitchDuration;
  float mSeekerScale;
  float mSeekerAngleSpeed;
  float mXrayRetAngleSpeed;
  CVector3f x34_;
  CVector3f x40_;
  float x4c_;
  float x50_;
  float mOrbitPointZOffset;
  float mOrbitPointInTime;
  float mOrbitPointOutTime;
  float x60_;
  CVector3f x64_;
  CVector3f x70_;
  CVector3f x7c_;
  CVector3f x88_;
  float x94_;
  float x98_;
  float x9c_;
  float xa0_;
  float xa4_;
  float xa8_;
  float xac_;
  float xb0_;
  CColor4f mThermalReticuleColor;
  float mTargetFlowerScale;
  CColor4f mTargetFlowerColor;
  float mMissileBracketDuration;
  float mMissileBracketScaleStart;
  float mMissileBracketScaleEnd;
  float mMissileBracketScaleDuration;
  CColor4f mMissileBracketColor;
  float mLockonDuration;
  float mInnerBeamScale;
  CColor4f mInnerBeamColorPower;
  CColor4f mInnerBeamColorIce;
  CColor4f mInnerBeamColorWave;
  CColor4f mInnerBeamColorPlasma;
  float mChargeGaugeOvershootOffset;
  float mChargeGaugeOvershootDuration;
  float mOuterBeamSquaresScale;
  CColor4f mOuterBeamSquareColor;
  rstl::vector< rstl::vector< float > > mOuterBeamSquareAngles;
  rstl::vector< float > mChargeGaugeAngles;
  float mChargeGaugeScale;
  CColor4f mChargeGaugeNonFullColor;
  int mChargeTickCount;
  float mChargeTickAnglePitch;
  float mLockFireScale;
  float mLockFireDuration;
  CColor4f mLockFireColor;
  float mLockDaggerScaleStart;
  float mLockDaggerScaleEnd;
  CColor4f mLockDaggerColor;
  float mLockDaggerAngle0;
  float mLockDaggerAngle1;
  float mLockDaggerAngle2;
  CColor4f mLockConfirmColor;
  CColor4f mSeekerColor;
  float mLockConfirmClampMin;
  float mLockConfirmClampMax;
  float mTargetFlowerClampMin;
  float mTargetFlowerClampMax;
  float mSeekerClampMin;
  float mSeekerClampMax;
  float mMissileBracketClampMin;
  float mMissileBracketClampMax;
  float mInnerBeamClampMin;
  float mInnerBeamClampMax;
  float mChargeGaugeClampMin;
  float mChargeGaugeClampMax;
  float mLockFireClampMin;
  float mLockFireClampMax;
  float mLockDaggerClampMin;
  float mLockDaggerClampMax;
  float mGrappleSelectScale;
  float mGrappleScale;
  float x240_;
  float mGrappleClampMin;
  float mGrappleClampMax;
  CColor4f mGrapplePointSelectColor;
  CColor4f mGrapplePointColor;
  CColor4f mLockedGrapplePointSelectColor;
  float mGrappleMinClampScale;
  CColor4f mChargeGaugePulseColorHigh;
  float mFullChargeFadeDuration;
  CColor4f mOrbitPointColor;
  CColor4f mCrosshairsColor;
  float mCrosshairsScaleDur;
  bool mDrawOrbitPoint;
  CColor4f mChargeGaugePulseColorLow;
  float mChargeGaugePulsePeriod;
  CColor4f x2d0_;
  CColor4f x2e0_;
  CColor4f x2f0_;
  float x300_;
  float x304_;
  float x308_;
  float x30c_;
  float x310_;
  float x314_;
  float x318_;
  float x31c_;
  float x320_;
  float x324_;
  float x328_;
  float mReticuleClampMin;
  float mReticuleClampMax;
  CColor4f mXrayRetRingColor;
  float mReticuleScale;
  float mScanTargetClampMin;
  float mScanTargetClampMax;
  float mAngularLagSpeed;
  SReticuleTweaks mReticule; // name is a guess
};

CHECK_OFFSETOF(CTweakTargetingMP1, mThermalReticuleColor, 0xb4);
CHECK_OFFSETOF(CTweakTargetingMP1, mOuterBeamSquareAngles, 0x160);
CHECK_OFFSETOF(CTweakTargetingMP1, mChargeGaugeScale, 0x180);
CHECK_OFFSETOF(CTweakTargetingMP1, mInnerBeamClampMin, 0x218);
CHECK_OFFSETOF(CTweakTargetingMP1, x324_, 0x324);
CHECK_OFFSETOF(CTweakTargetingMP1, mReticule, 0x358);
CHECK_SIZEOF(CTweakTargetingMP1, 0x5b8);

extern CTweakTargetingMP1* gpTweakTargeting;

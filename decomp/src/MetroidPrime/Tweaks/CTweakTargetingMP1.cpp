#include "MetroidPrime/Tweaks/CTweakTargetingMP1.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_Targeting_MP1Typedef.hpp"

static inline CTweakTargetingMP1::SColorAlpha ToColorAlpha(const SLdrColor_MP1Typedef& from) {
  const CColor4f color = NTypedefToMP1Type::SLdrColorToColor4f(from);
  return CTweakTargetingMP1::SColorAlpha(color, color.GetAlpha());
}

CTweakTargetingMP1::SReticuleTweaks::SReticuleTweaks()
: x40_(CVector3f::skZeroVector)
, x50_(CMayaSpline::BuildLinearSpline(0.0f, 0.0f, 1.0f, 1.0f))
, x88_(CMayaSpline::BuildLinearSpline(0.0f, 0.0f, 1.0f, 1.0f))
, xf4_(CVector3f::skZeroVector)
, x100_(CVector3f::skZeroVector)
, x124_(0.0f, 0.0f, 0.0f)
, x1e8_(0.0f, 0.0f, 0.0f)
, x1f8_(0.0f, 0.0f, 0.0f)
, x208_(0.0f, 0.0f, 0.0f)
, x218_(0.0f, 0.0f, 0.0f)
, x228_(0.0f, 0.0f, 0.0f)
, x238_(0.0f, 0.0f, 0.0f)
, x248_(0.0f, 0.0f, 0.0f) {}

CTweakTargetingMP1::CTweakTargetingMP1(const SLdrTwk_Targeting_MP1Typedef& from)
: mTargetRadiusMode(from.mTargetRadiusMode)
, mCurrLockOnExitDuration(from.mCurrLockOnExitDuration)
, mCurrLockOnEnterDuration(from.mCurrLockOnEnterDuration)
, mCurrLockOnSwitchDuration(from.mCurrLockOnSwitchDuration)
, mLockConfirmScale(from.mLockConfirmScale)
, mNextLockOnEnterDuration(from.mNextLockOnEnterDuration)
, mNextLockOnExitDuration(from.mNextLockOnExitDuration)
, mNextLockOnSwitchDuration(from.mNextLockOnSwitchDuration)
, mSeekerScale(from.mSeekerScale)
, mSeekerAngleSpeed(from.mSeekerAngleSpeed)
, mXrayRetAngleSpeed(from.mXrayRetAngleSpeed)
, x34_(from.x27c_, from.x280_, from.x284_)
, x40_(from.x288_, from.x28c_, from.x290_)
, x4c_(from.x294_)
, x50_(from.x298_)
, mOrbitPointZOffset(from.mOrbitPointZOffset)
, mOrbitPointInTime(from.mOrbitPointInTime)
, mOrbitPointOutTime(from.mOrbitPointOutTime)
, x60_(from.x2a8_)
, x64_(from.x2ac_, from.x2b0_, from.x2b4_)
, x70_(from.x2b8_, from.x2bc_, from.x2c0_)
, x7c_(from.x2c4_, from.x2c8_, from.x2cc_)
, x88_(from.x2d0_, from.x2d4_, from.x2d8_)
, x94_(from.x2dc_)
, x98_(from.x2e0_)
, x9c_(from.x2e4_)
, xa0_(from.x2e8_)
, xa4_(from.x2ec_)
, xa8_(from.x2f0_)
, xac_(from.x2f4_)
, xb0_(from.x2f8_)
, mThermalReticuleColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mThermalReticuleColor))
, mTargetFlowerScale(from.mTargetFlowerScale)
, mTargetFlowerColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mTargetFlowerColor))
, mMissileBracketDuration(from.mMissileBracketDuration)
, mMissileBracketScaleStart(from.mMissileBracketScaleStart)
, mMissileBracketScaleEnd(from.mMissileBracketScaleEnd)
, mMissileBracketScaleDuration(from.mMissileBracketScaleDuration)
, mMissileBracketColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileBracketColor))
, mLockonDuration(from.mLockonDuration)
, mInnerBeamScale(from.mInnerBeamScale)
, mInnerBeamColorPower(NTypedefToMP1Type::SLdrColorToColor4f(from.mInnerBeamColorPower))
, mInnerBeamColorIce(NTypedefToMP1Type::SLdrColorToColor4f(from.mInnerBeamColorIce))
, mInnerBeamColorWave(NTypedefToMP1Type::SLdrColorToColor4f(from.mInnerBeamColorWave))
, mInnerBeamColorPlasma(NTypedefToMP1Type::SLdrColorToColor4f(from.mInnerBeamColorPlasma))
, mChargeGaugeOvershootOffset(from.mChargeGaugeOvershootOffset)
, mChargeGaugeOvershootDuration(from.mChargeGaugeOvershootDuration)
, mOuterBeamSquaresScale(from.mOuterBeamSquaresScale)
, mOuterBeamSquareColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mOuterBeamSquareColor))
, mChargeGaugeScale(from.mChargeGaugeScale)
, mChargeGaugeNonFullColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mChargeGaugeNonFullColor))
, mChargeTickCount(from.mChargeTickCount)
, mChargeTickAnglePitch(-CMath::Deg2Rad(from.mChargeTickAnglePitch))
, mLockFireScale(from.mLockFireScale)
, mLockFireDuration(from.mLockFireDuration)
, mLockFireColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mLockFireColor))
, mLockDaggerScaleStart(from.mLockDaggerScaleStart)
, mLockDaggerScaleEnd(from.mLockDaggerScaleEnd)
, mLockDaggerColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mLockDaggerColor))
, mLockDaggerAngle0(CMath::Deg2Rad(from.mLockDaggerAngle0))
, mLockDaggerAngle1(CMath::Deg2Rad(from.mLockDaggerAngle1))
, mLockDaggerAngle2(CMath::Deg2Rad(from.mLockDaggerAngle2))
, mLockConfirmColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mLockConfirmColor))
, mSeekerColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mSeekerColor))
, mLockConfirmClampMin(from.mLockConfirmClampMin)
, mLockConfirmClampMax(from.mLockConfirmClampMax)
, mTargetFlowerClampMin(from.mTargetFlowerClampMin)
, mTargetFlowerClampMax(from.mTargetFlowerClampMax)
, mSeekerClampMin(from.mSeekerClampMin)
, mSeekerClampMax(from.mSeekerClampMax)
, mMissileBracketClampMin(from.mMissileBracketClampMin)
, mMissileBracketClampMax(from.mMissileBracketClampMax)
, mInnerBeamClampMin(from.mInnerBeamClampMin)
, mInnerBeamClampMax(from.mInnerBeamClampMax)
, mChargeGaugeClampMin(from.mChargeGaugeClampMin)
, mChargeGaugeClampMax(from.mChargeGaugeClampMax)
, mLockFireClampMin(from.mLockFireClampMin)
, mLockFireClampMax(from.mLockConfirmClampMax)
, mLockDaggerClampMin(from.mLockDaggerClampMin)
, mLockDaggerClampMax(from.mLockDaggerClampMax)
, mGrappleSelectScale(from.mGrappleSelectScale)
, mGrappleScale(from.mGrappleScale)
, x240_(from.x44c_)
, mGrappleClampMin(from.mGrappleClampMin)
, mGrappleClampMax(from.mGrappleClampMax)
, mGrapplePointSelectColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mGrapplePointSelectColor))
, mGrapplePointColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mGrapplePointColor))
, mLockedGrapplePointSelectColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mLockedGrapplePointSelectColor))
, mGrappleMinClampScale(from.mGrappleMinClampScale)
, mChargeGaugePulseColorHigh(NTypedefToMP1Type::SLdrColorToColor4f(from.mChargeGaugePulseColorHigh))
, mFullChargeFadeDuration(from.mFullChargeFadeDuration)
, mOrbitPointColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mOrbitPointColor))
, mCrosshairsColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mCrosshairsColor))
, mCrosshairsScaleDur(from.mCrosshairsScaleDur)
, mDrawOrbitPoint(from.mDrawOrbitPoint)
, mChargeGaugePulseColorLow(NTypedefToMP1Type::SLdrColorToColor4f(from.mChargeGaugePulseColorLow))
, mChargeGaugePulsePeriod(from.mChargeGaugePulsePeriod)
, x2d0_(NTypedefToMP1Type::SLdrColorToColor4f(from.x140_))
, x2e0_(NTypedefToMP1Type::SLdrColorToColor4f(from.x150_))
, x2f0_(NTypedefToMP1Type::SLdrColorToColor4f(from.x160_))
, x300_(from.x468_)
, x304_(from.x46c_)
, x308_(from.x470_)
, x30c_(from.x474_)
, x310_(from.x478_)
, x314_(from.x47c_)
, x318_(from.x480_)
, x31c_(from.x484_)
, x320_(from.x488_)
, x324_(from.x48c_)
, x328_(from.x490_)
, mReticuleClampMin(from.mReticuleClampMin)
, mReticuleClampMax(from.mReticuleClampMax)
, mXrayRetRingColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mXrayRetRingColor))
, mReticuleScale(from.mReticuleScale)
, mScanTargetClampMin(from.mScanTargetClampMin)
, mScanTargetClampMax(from.mScanTargetClampMax)
, mAngularLagSpeed(from.mAngularLagSpeed) {
  mOuterBeamSquareAngles.reserve(4);
  {
    rstl::vector< float > angles0(9, 0.0f);
    angles0[0] = from.mOuterBeamSquareAngles0_0;
    angles0[1] = from.mOuterBeamSquareAngles0_1;
    angles0[2] = from.mOuterBeamSquareAngles0_2;
    angles0[3] = from.mOuterBeamSquareAngles0_3;
    angles0[4] = from.mOuterBeamSquareAngles0_4;
    angles0[5] = from.mOuterBeamSquareAngles0_5;
    angles0[6] = from.mOuterBeamSquareAngles0_6;
    angles0[7] = from.mOuterBeamSquareAngles0_7;
    angles0[8] = from.mOuterBeamSquareAngles0_8;
    mOuterBeamSquareAngles.push_back(angles0);
    rstl::vector< float > angles1(9, 0.0f);
    angles1[0] = from.mOuterBeamSquareAngles1_0;
    angles1[1] = from.mOuterBeamSquareAngles1_1;
    angles1[2] = from.mOuterBeamSquareAngles1_2;
    angles1[3] = from.mOuterBeamSquareAngles1_3;
    angles1[4] = from.mOuterBeamSquareAngles1_4;
    angles1[5] = from.mOuterBeamSquareAngles1_5;
    angles1[6] = from.mOuterBeamSquareAngles1_6;
    angles1[7] = from.mOuterBeamSquareAngles1_7;
    angles1[8] = from.mOuterBeamSquareAngles1_8;
    mOuterBeamSquareAngles.push_back(angles1);
    rstl::vector< float > angles2(9, 0.0f);
    angles2[0] = from.mOuterBeamSquareAngles2_0;
    angles2[1] = from.mOuterBeamSquareAngles2_1;
    angles2[2] = from.mOuterBeamSquareAngles2_2;
    angles2[3] = from.mOuterBeamSquareAngles2_3;
    angles2[4] = from.mOuterBeamSquareAngles2_4;
    angles2[5] = from.mOuterBeamSquareAngles2_5;
    angles2[6] = from.mOuterBeamSquareAngles2_6;
    angles2[7] = from.mOuterBeamSquareAngles2_7;
    angles2[8] = from.mOuterBeamSquareAngles2_8;
    mOuterBeamSquareAngles.push_back(angles2);
    rstl::vector< float > angles3(9, 0.0f);
    angles3[0] = from.mOuterBeamSquareAngles3_0;
    angles3[1] = from.mOuterBeamSquareAngles3_1;
    angles3[2] = from.mOuterBeamSquareAngles3_2;
    angles3[3] = from.mOuterBeamSquareAngles3_3;
    angles3[4] = from.mOuterBeamSquareAngles3_4;
    angles3[5] = from.mOuterBeamSquareAngles3_5;
    angles3[6] = from.mOuterBeamSquareAngles3_6;
    angles3[7] = from.mOuterBeamSquareAngles3_7;
    angles3[8] = from.mOuterBeamSquareAngles3_8;
    mOuterBeamSquareAngles.push_back(angles3);
  }
  x328_ = CMath::Deg2Rad(x328_);
  for (int i = 0; i < 4; ++i) {
    for (int k = 0; k < 9; ++k) {
      mOuterBeamSquareAngles[i][k] = CMath::Deg2Rad(mOuterBeamSquareAngles[i][k]);
    }
  }
  mChargeGaugeAngles.reserve(4);
  mChargeGaugeAngles.push_back(CMath::Deg2Rad(from.mChargeGaugeAngles0));
  mChargeGaugeAngles.push_back(CMath::Deg2Rad(from.mChargeGaugeAngles1));
  mChargeGaugeAngles.push_back(CMath::Deg2Rad(from.mChargeGaugeAngles2));
  mChargeGaugeAngles.push_back(CMath::Deg2Rad(from.mChargeGaugeAngles3));

  mReticule.x4_ = ToColorAlpha(from.x180_);
  mReticule.x18_ = ToColorAlpha(from.x190_);
  mReticule.x218_ = NTypedefToMP1Type::SLdrColorToColor4f(from.x1a0_);
  mReticule.x228_ = NTypedefToMP1Type::SLdrColorToColor4f(from.x1b0_);
  mReticule.x238_ = NTypedefToMP1Type::SLdrColorToColor4f(from.x1c0_);
  mReticule.x248_ = NTypedefToMP1Type::SLdrColorToColor4f(from.x1d0_);
  mReticule.x16c_ = ToColorAlpha(from.x200_);
  mReticule.xcc_ = ToColorAlpha(from.x1e0_);
  mReticule.xe0_ = ToColorAlpha(from.x210_);
  mReticule.x194_ = ToColorAlpha(from.x220_);
  mReticule.x158_ = ToColorAlpha(from.x230_);
  mReticule.x138_ = ToColorAlpha(from.x240_);
  mReticule.x180_ = ToColorAlpha(from.x1f0_);

  mReticule.x0_ = 0.45f;
  mReticule.x40_ = CVector3f(0.0f, 0.1f, 0.0f);
  mReticule.x50_ = CMayaSpline::BuildLinearSpline(1.0f, 1.0f, 50.0f, 0.45f);
  mReticule.x88_ = CMayaSpline::BuildLinearSpline(1.0f, 1.0f, 50.0f, 0.33f);
  mReticule.xc0_ = 0.25f;
  mReticule.xc4_ = 0.35f;
  mReticule.xc8_ = 0.35f;
  mReticule.xf4_ = CVector3f(0.0f, 0.033f, 0.0f);
  mReticule.x100_ = CVector3f(0.0f, 0.2f, 0.0f);
  mReticule.x10c_ = 0.25f;
  mReticule.x110_ = 0.25f;
  mReticule.x114_ = 120.0f;
  mReticule.x118_ = 0.25f;
  mReticule.x11c_ = 3.5f;
  mReticule.x120_ = 0.35f;
  mReticule.x124_ = CColor4f::FromBytes(168, 42, 0, 255);
  mReticule.x134_ = 200.0f / 255.0f;
  mReticule.x14c_ = 11.25f;
  mReticule.x150_ = 0.25f;
  mReticule.x154_ = 0.125f;
  mReticule.x1a8_ = 0.0f;
  mReticule.x1ac_ = 0.25f;
  mReticule.x1b0_ = 4.0f;
  mReticule.x1b4_ = 0.4f;
  mReticule.x1b8_ = 0.25f;
  mReticule.x1bc_ = 0.25f;
  mReticule.x1c0_ = 0.405f;
  mReticule.x1c4_ = 0.25f;
  mReticule.x1c8_ = 0.25f;
  mReticule.x1cc_ = 45.0f;
  mReticule.x1d0_ = 0.5f;
  mReticule.x1d4_ = 0.65f;
  mReticule.x1d8_ = 1.5f;
  mReticule.x1dc_ = 1.0f;
  mReticule.x1e0_ = 0.3f;
  mReticule.x1e4_ = 0.25f;
  mReticule.x1e8_ = CColor4f::FromBytes(86, 193, 251, 159);
  mReticule.x1f8_ = CColor4f::FromBytes(73, 195, 246, 160);
  mReticule.x208_ = CColor4f::FromBytes(73, 195, 246, 49);
  mReticule.x258_ = 0.75f;
}

float CTweakTargetingMP1::GetMinCombatCenterScale() const { return 0.33f; }

float CTweakTargetingMP1::GetMaxCombatCenterScale() const { return 1.0f; }

float CTweakTargetingMP1::GetMinCombatArmScale() const { return 0.45f; }

float CTweakTargetingMP1::GetMaxCombatArmScale() const { return 1.0f; }

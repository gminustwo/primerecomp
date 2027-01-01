// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_Targeting_MP1Typedef.hpp"

SLdrTwk_Targeting_MP1Typedef::SLdrTwk_Targeting_MP1Typedef()
: mTargetRadiusMode(2)
, mCurrLockOnExitDuration(0.15f)
, mCurrLockOnEnterDuration(0.3f)
, mCurrLockOnSwitchDuration(0.15f)
, mLockConfirmScale(1.0f)
, mNextLockOnEnterDuration(0.4f)
, mNextLockOnExitDuration(0.4f)
, mNextLockOnSwitchDuration(0.2f)
, mSeekerScale(0.5f)
, mSeekerAngleSpeed(-1.2e+02f)
, mXrayRetAngleSpeed(1.2e+02f)
, x27c_(0.96f)
, x280_(0.46f)
, x284_(0.17f)
, x288_(1.0f)
, x28c_(1.0f)
, x290_(1.0f)
, x294_(0.0f)
, x298_(0.0f)
, mOrbitPointZOffset(-0.4f)
, mOrbitPointInTime(0.1f)
, mOrbitPointOutTime(0.3f)
, x2a8_(0.3f)
, x2ac_(0.0f)
, x2b0_(1.0f)
, x2b4_(0.0f)
, x2b8_(1.0f)
, x2bc_(1.0f)
, x2c0_(1.0f)
, x2c4_(1.0f)
, x2c8_(1.0f)
, x2cc_(0.0f)
, x2d0_(1.0f)
, x2d4_(1.0f)
, x2d8_(1.0f)
, x2dc_(0.4f)
, x2e0_(0.7f)
, x2e4_(0.8f)
, x2e8_(0.4f)
, x2ec_(0.3f)
, x2f0_(0.3f)
, x2f4_(2.0f)
, x2f8_(0.0f)
, mTargetFlowerScale(1.0f)
, mMissileBracketDuration(0.5f)
, mMissileBracketScaleStart(1.0f)
, mMissileBracketScaleEnd(0.9f)
, mMissileBracketScaleDuration(0.15f)
, mLockonDuration(0.5f)
, mInnerBeamScale(1.0f)
, mChargeGaugeOvershootOffset(1.1f)
, mChargeGaugeOvershootDuration(0.8f)
, mOuterBeamSquaresScale(1.0f)
, mOuterBeamSquareAngleSetCount(4)
, mOuterBeamSquareAngleCount0(9)
, mOuterBeamSquareAngles0_0(0.0f)
, mOuterBeamSquareAngles0_1(0.0f)
, mOuterBeamSquareAngles0_2(0.0f)
, mOuterBeamSquareAngles0_3(0.0f)
, mOuterBeamSquareAngles0_4(0.0f)
, mOuterBeamSquareAngles0_5(0.0f)
, mOuterBeamSquareAngles0_6(0.0f)
, mOuterBeamSquareAngles0_7(0.0f)
, mOuterBeamSquareAngles0_8(0.0f)
, mOuterBeamSquareAngleCount1(9)
, mOuterBeamSquareAngles1_0(9e+01f)
, mOuterBeamSquareAngles1_1(9e+01f)
, mOuterBeamSquareAngles1_2(9e+01f)
, mOuterBeamSquareAngles1_3(9e+01f)
, mOuterBeamSquareAngles1_4(9e+01f)
, mOuterBeamSquareAngles1_5(9e+01f)
, mOuterBeamSquareAngles1_6(9e+01f)
, mOuterBeamSquareAngles1_7(9e+01f)
, mOuterBeamSquareAngles1_8(9e+01f)
, mOuterBeamSquareAngleCount2(9)
, mOuterBeamSquareAngles2_0(1.5e+02f)
, mOuterBeamSquareAngles2_1(1.5e+02f)
, mOuterBeamSquareAngles2_2(1.5e+02f)
, mOuterBeamSquareAngles2_3(1.5e+02f)
, mOuterBeamSquareAngles2_4(1.5e+02f)
, mOuterBeamSquareAngles2_5(1.5e+02f)
, mOuterBeamSquareAngles2_6(1.5e+02f)
, mOuterBeamSquareAngles2_7(1.5e+02f)
, mOuterBeamSquareAngles2_8(1.5e+02f)
, mOuterBeamSquareAngleCount3(9)
, mOuterBeamSquareAngles3_0(2.1e+02f)
, mOuterBeamSquareAngles3_1(2.1e+02f)
, mOuterBeamSquareAngles3_2(2.1e+02f)
, mOuterBeamSquareAngles3_3(2.1e+02f)
, mOuterBeamSquareAngles3_4(2.1e+02f)
, mOuterBeamSquareAngles3_5(2.1e+02f)
, mOuterBeamSquareAngles3_6(2.1e+02f)
, mOuterBeamSquareAngles3_7(2.1e+02f)
, mOuterBeamSquareAngles3_8(2.1e+02f)
, mChargeGaugeAngleCount(4)
, mChargeGaugeAngles0(0.0f)
, mChargeGaugeAngles1(9e+01f)
, mChargeGaugeAngles2(1.5e+02f)
, mChargeGaugeAngles3(2.1e+02f)
, mChargeGaugeScale(1.0f)
, mChargeTickCount(14)
, mChargeTickAnglePitch(8.5f)
, mLockFireScale(1.0f)
, mLockFireDuration(0.3f)
, mLockDaggerScaleStart(1.0f)
, mLockDaggerScaleEnd(0.8f)
, mLockDaggerAngle0(0.0f)
, mLockDaggerAngle1(1.2e+02f)
, mLockDaggerAngle2(2.4e+02f)
, mLockConfirmClampMin(1.6e+02f)
, mLockConfirmClampMax(2.4e+02f)
, mTargetFlowerClampMin(1.6e+02f)
, mTargetFlowerClampMax(2.4e+02f)
, mSeekerClampMin(1.6e+02f)
, mSeekerClampMax(2.4e+02f)
, mMissileBracketClampMin(1.6e+02f)
, mMissileBracketClampMax(2.4e+02f)
, mInnerBeamClampMin(1.6e+02f)
, mInnerBeamClampMax(2.4e+02f)
, mChargeGaugeClampMin(1.6e+02f)
, mChargeGaugeClampMax(2.4e+02f)
, mLockFireClampMin(1.6e+02f)
, mLockFireClampMax(2.4e+02f)
, mLockDaggerClampMin(1.6e+02f)
, mLockDaggerClampMax(2.4e+02f)
, mGrappleSelectScale(1.0f)
, mGrappleScale(0.5f)
, x44c_(1.0f)
, mGrappleClampMin(8e+01f)
, mGrappleClampMax(2.4e+02f)
, mGrappleMinClampScale(0.5f)
, mFullChargeFadeDuration(0.5f)
, mCrosshairsScaleDur(0.3f)
, mChargeGaugePulsePeriod(0.8f)
, x468_(1.0f)
, x46c_(1.0f)
, x470_(1.0f)
, x474_(1.6e+02f)
, x478_(2.4e+02f)
, x47c_(1.6e+02f)
, x480_(2.4e+02f)
, x484_(1.6e+02f)
, x488_(2.4e+02f)
, x48c_(6e+01f)
, x490_(-6.0f)
, mReticuleClampMin(8e+01f)
, mReticuleClampMax(8e+01f)
, mReticuleScale(1.0f)
, mScanTargetClampMin(32.0f)
, mScanTargetClampMax(1.2e+02f)
, mAngularLagSpeed(18.0f)
, mDrawOrbitPoint(true) {}

SLdrTwk_Targeting_MP1Typedef::~SLdrTwk_Targeting_MP1Typedef() {}

void SLdrTwk_Targeting_MP1Typedef::Load(SLdrTwk_Targeting_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf5df5bf4:
      SLdrColor_MP1Typedef::Load(to.mThermalReticuleColor, in, context);
      break;
    case 0x55cf0806:
      SLdrColor_MP1Typedef::Load(to.mTargetFlowerColor, in, context);
      break;
    case 0x720c47b6:
      SLdrColor_MP1Typedef::Load(to.mMissileBracketColor, in, context);
      break;
    case 0x80f54f8e:
      SLdrColor_MP1Typedef::Load(to.mInnerBeamColorPower, in, context);
      break;
    case 0x580d25f4:
      SLdrColor_MP1Typedef::Load(to.mInnerBeamColorIce, in, context);
      break;
    case 0xc0cd06a1:
      SLdrColor_MP1Typedef::Load(to.mInnerBeamColorWave, in, context);
      break;
    case 0x4ce30fbd:
      SLdrColor_MP1Typedef::Load(to.mInnerBeamColorPlasma, in, context);
      break;
    case 0x2bd8add5:
      SLdrColor_MP1Typedef::Load(to.mOuterBeamSquareColor, in, context);
      break;
    case 0x5e6b5ecd:
      SLdrColor_MP1Typedef::Load(to.mChargeGaugeNonFullColor, in, context);
      break;
    case 0x13d26411:
      SLdrColor_MP1Typedef::Load(to.mLockFireColor, in, context);
      break;
    case 0x23cf8320:
      SLdrColor_MP1Typedef::Load(to.mLockDaggerColor, in, context);
      break;
    case 0x25362968:
      SLdrColor_MP1Typedef::Load(to.mLockConfirmColor, in, context);
      break;
    case 0xdd62e580:
      SLdrColor_MP1Typedef::Load(to.mSeekerColor, in, context);
      break;
    case 0xec11fb01:
      SLdrColor_MP1Typedef::Load(to.mGrapplePointSelectColor, in, context);
      break;
    case 0x23bbe7e7:
      SLdrColor_MP1Typedef::Load(to.mGrapplePointColor, in, context);
      break;
    case 0xc27a8d05:
      SLdrColor_MP1Typedef::Load(to.mLockedGrapplePointSelectColor, in, context);
      break;
    case 0x2c10a00c:
      SLdrColor_MP1Typedef::Load(to.mChargeGaugePulseColorHigh, in, context);
      break;
    case 0xd9957236:
      SLdrColor_MP1Typedef::Load(to.mOrbitPointColor, in, context);
      break;
    case 0x65bed653:
      SLdrColor_MP1Typedef::Load(to.mCrosshairsColor, in, context);
      break;
    case 0x1f5d0029:
      SLdrColor_MP1Typedef::Load(to.mChargeGaugePulseColorLow, in, context);
      break;
    case 0x6aba5ae7:
      SLdrColor_MP1Typedef::Load(to.x140_, in, context);
      break;
    case 0x6ed144f8:
      SLdrColor_MP1Typedef::Load(to.x150_, in, context);
      break;
    case 0x4460a665:
      SLdrColor_MP1Typedef::Load(to.x160_, in, context);
      break;
    case 0x0351574d:
      SLdrColor_MP1Typedef::Load(to.mXrayRetRingColor, in, context);
      break;
    case 0x9702cc0b:
      SLdrColor_MP1Typedef::Load(to.x180_, in, context);
      break;
    case 0xb8a99257:
      SLdrColor_MP1Typedef::Load(to.x190_, in, context);
      break;
    case 0xbf88a411:
      SLdrColor_MP1Typedef::Load(to.x1a0_, in, context);
      break;
    case 0x08e54890:
      SLdrColor_MP1Typedef::Load(to.x1b0_, in, context);
      break;
    case 0xb26ea168:
      SLdrColor_MP1Typedef::Load(to.x1c0_, in, context);
      break;
    case 0x84c5e1cd:
      SLdrColor_MP1Typedef::Load(to.x1d0_, in, context);
      break;
    case 0x3a280d7a:
      SLdrColor_MP1Typedef::Load(to.x1e0_, in, context);
      break;
    case 0x2a4c633f:
      SLdrColor_MP1Typedef::Load(to.x1f0_, in, context);
      break;
    case 0x83c5631b:
      SLdrColor_MP1Typedef::Load(to.x200_, in, context);
      break;
    case 0xe4875f88:
      SLdrColor_MP1Typedef::Load(to.x210_, in, context);
      break;
    case 0xbbb59280:
      SLdrColor_MP1Typedef::Load(to.x220_, in, context);
      break;
    case 0x96bb2327:
      SLdrColor_MP1Typedef::Load(to.x230_, in, context);
      break;
    case 0xd0934ba3:
      SLdrColor_MP1Typedef::Load(to.x240_, in, context);
      break;
    case 0x70472f72:
      to.mTargetRadiusMode = in.ReadInt32();
      break;
    case 0x61118a50:
      to.mCurrLockOnExitDuration = in.ReadReal32();
      break;
    case 0x55e63f2a:
      to.mCurrLockOnEnterDuration = in.ReadReal32();
      break;
    case 0x080efae0:
      to.mCurrLockOnSwitchDuration = in.ReadReal32();
      break;
    case 0x0cf3728b:
      to.mLockConfirmScale = in.ReadReal32();
      break;
    case 0x15c4ca47:
      to.mNextLockOnEnterDuration = in.ReadReal32();
      break;
    case 0x339f2268:
      to.mNextLockOnExitDuration = in.ReadReal32();
      break;
    case 0x900dad8d:
      to.mNextLockOnSwitchDuration = in.ReadReal32();
      break;
    case 0x4cebfb9f:
      to.mSeekerScale = in.ReadReal32();
      break;
    case 0x27f0758b:
      to.mSeekerAngleSpeed = in.ReadReal32();
      break;
    case 0x838d85e6:
      to.mXrayRetAngleSpeed = in.ReadReal32();
      break;
    case 0xa8383810:
      to.x27c_ = in.ReadReal32();
      break;
    case 0x118025c4:
      to.x280_ = in.ReadReal32();
      break;
    case 0x27a32f77:
      to.x284_ = in.ReadReal32();
      break;
    case 0xba798a11:
      to.x288_ = in.ReadReal32();
      break;
    case 0xfc99e586:
      to.x28c_ = in.ReadReal32();
      break;
    case 0xab036954:
      to.x290_ = in.ReadReal32();
      break;
    case 0x6eb5c28e:
      to.x294_ = in.ReadReal32();
      break;
    case 0x9c45e513:
      to.x298_ = in.ReadReal32();
      break;
    case 0x1754bf32:
      to.mOrbitPointZOffset = in.ReadReal32();
      break;
    case 0xfc7ef27c:
      to.mOrbitPointInTime = in.ReadReal32();
      break;
    case 0xfcfe860f:
      to.mOrbitPointOutTime = in.ReadReal32();
      break;
    case 0x9bde151a:
      to.x2a8_ = in.ReadReal32();
      break;
    case 0x4c21c990:
      to.x2ac_ = in.ReadReal32();
      break;
    case 0xaa360359:
      to.x2b0_ = in.ReadReal32();
      break;
    case 0xc17c42ae:
      to.x2b4_ = in.ReadReal32();
      break;
    case 0xfde8a1fa:
      to.x2b8_ = in.ReadReal32();
      break;
    case 0x85fd517c:
      to.x2bc_ = in.ReadReal32();
      break;
    case 0x519649a1:
      to.x2c0_ = in.ReadReal32();
      break;
    case 0xc57832d6:
      to.x2c4_ = in.ReadReal32();
      break;
    case 0x5199d92d:
      to.x2c8_ = in.ReadReal32();
      break;
    case 0xc1f4a93d:
      to.x2cc_ = in.ReadReal32();
      break;
    case 0xff2bc2ba:
      to.x2d0_ = in.ReadReal32();
      break;
    case 0xb08d8e8f:
      to.x2d4_ = in.ReadReal32();
      break;
    case 0x3871f49e:
      to.x2d8_ = in.ReadReal32();
      break;
    case 0x34c53fb4:
      to.x2dc_ = in.ReadReal32();
      break;
    case 0x358b6b46:
      to.x2e0_ = in.ReadReal32();
      break;
    case 0x0cc99c83:
      to.x2e4_ = in.ReadReal32();
      break;
    case 0xa0ca560a:
      to.x2e8_ = in.ReadReal32();
      break;
    case 0xe991683e:
      to.x2ec_ = in.ReadReal32();
      break;
    case 0x9c3dc4a1:
      to.x2f0_ = in.ReadReal32();
      break;
    case 0x11518421:
      to.x2f4_ = in.ReadReal32();
      break;
    case 0x95ffed5d:
      to.x2f8_ = in.ReadReal32();
      break;
    case 0x7d16ec63:
      to.mTargetFlowerScale = in.ReadReal32();
      break;
    case 0xccb48ba4:
      to.mMissileBracketDuration = in.ReadReal32();
      break;
    case 0xcd162c65:
      to.mMissileBracketScaleStart = in.ReadReal32();
      break;
    case 0xeb9ff12d:
      to.mMissileBracketScaleEnd = in.ReadReal32();
      break;
    case 0xff4f4404:
      to.mMissileBracketScaleDuration = in.ReadReal32();
      break;
    case 0x3c9b15c0:
      to.mLockonDuration = in.ReadReal32();
      break;
    case 0xb11e2d41:
      to.mInnerBeamScale = in.ReadReal32();
      break;
    case 0xee83a00f:
      to.mChargeGaugeOvershootOffset = in.ReadReal32();
      break;
    case 0xc99b648a:
      to.mChargeGaugeOvershootDuration = in.ReadReal32();
      break;
    case 0xdcb76009:
      to.mOuterBeamSquaresScale = in.ReadReal32();
      break;
    case 0xe00dbe33:
      to.mOuterBeamSquareAngleSetCount = in.ReadInt32();
      break;
    case 0x4a9700b8:
      to.mOuterBeamSquareAngleCount0 = in.ReadInt32();
      break;
    case 0xb8fd1f33:
      to.mOuterBeamSquareAngles0_0 = in.ReadReal32();
      break;
    case 0xd118c2ae:
      to.mOuterBeamSquareAngles0_1 = in.ReadReal32();
      break;
    case 0xf1f46538:
      to.mOuterBeamSquareAngles0_2 = in.ReadReal32();
      break;
    case 0x61cfe704:
      to.mOuterBeamSquareAngles0_3 = in.ReadReal32();
      break;
    case 0xe1217a8e:
      to.mOuterBeamSquareAngles0_4 = in.ReadReal32();
      break;
    case 0x38ce47bd:
      to.mOuterBeamSquareAngles0_5 = in.ReadReal32();
      break;
    case 0xadedba77:
      to.mOuterBeamSquareAngles0_6 = in.ReadReal32();
      break;
    case 0xa2b3c9f2:
      to.mOuterBeamSquareAngles0_7 = in.ReadReal32();
      break;
    case 0xba54bfa3:
      to.mOuterBeamSquareAngles0_8 = in.ReadReal32();
      break;
    case 0x3166d534:
      to.mOuterBeamSquareAngleCount1 = in.ReadInt32();
      break;
    case 0x74d39754:
      to.mOuterBeamSquareAngles1_0 = in.ReadReal32();
      break;
    case 0x0cc26a3b:
      to.mOuterBeamSquareAngles1_1 = in.ReadReal32();
      break;
    case 0x6d9c0135:
      to.mOuterBeamSquareAngles1_2 = in.ReadReal32();
      break;
    case 0x9829ee38:
      to.mOuterBeamSquareAngles1_3 = in.ReadReal32();
      break;
    case 0xc14cfe3f:
      to.mOuterBeamSquareAngles1_4 = in.ReadReal32();
      break;
    case 0x40bbc9a3:
      to.mOuterBeamSquareAngles1_5 = in.ReadReal32();
      break;
    case 0xd7e814a1:
      to.mOuterBeamSquareAngles1_6 = in.ReadReal32();
      break;
    case 0x402b7944:
      to.mOuterBeamSquareAngles1_7 = in.ReadReal32();
      break;
    case 0x5822a483:
      to.mOuterBeamSquareAngles1_8 = in.ReadReal32();
      break;
    case 0x1f5b7eb8:
      to.mOuterBeamSquareAngleCount2 = in.ReadInt32();
      break;
    case 0x2c89c89d:
      to.mOuterBeamSquareAngles2_0 = in.ReadReal32();
      break;
    case 0x797f18aa:
      to.mOuterBeamSquareAngles2_1 = in.ReadReal32();
      break;
    case 0xb7a539aa:
      to.mOuterBeamSquareAngles2_2 = in.ReadReal32();
      break;
    case 0xe88d4d27:
      to.mOuterBeamSquareAngles2_3 = in.ReadReal32();
      break;
    case 0xe042d3d2:
      to.mOuterBeamSquareAngles2_4 = in.ReadReal32();
      break;
    case 0x19b88195:
      to.mOuterBeamSquareAngles2_5 = in.ReadReal32();
      break;
    case 0x21650a1c:
      to.mOuterBeamSquareAngles2_6 = in.ReadReal32();
      break;
    case 0x900f0a5b:
      to.mOuterBeamSquareAngles2_7 = in.ReadReal32();
      break;
    case 0xf9741b60:
      to.mOuterBeamSquareAngles2_8 = in.ReadReal32();
      break;
    case 0xeacaaa6a:
      to.mOuterBeamSquareAngleCount3 = in.ReadInt32();
      break;
    case 0xa3d8f617:
      to.mOuterBeamSquareAngles3_0 = in.ReadReal32();
      break;
    case 0x29c5bca0:
      to.mOuterBeamSquareAngles3_1 = in.ReadReal32();
      break;
    case 0x67c90a9e:
      to.mOuterBeamSquareAngles3_2 = in.ReadReal32();
      break;
    case 0x504c73c4:
      to.mOuterBeamSquareAngles3_3 = in.ReadReal32();
      break;
    case 0xaa4d6ea7:
      to.mOuterBeamSquareAngles3_4 = in.ReadReal32();
      break;
    case 0xde2a018c:
      to.mOuterBeamSquareAngles3_5 = in.ReadReal32();
      break;
    case 0x8e3f44a0:
      to.mOuterBeamSquareAngles3_6 = in.ReadReal32();
      break;
    case 0x22d115fc:
      to.mOuterBeamSquareAngles3_7 = in.ReadReal32();
      break;
    case 0xac1ca76b:
      to.mOuterBeamSquareAngles3_8 = in.ReadReal32();
      break;
    case 0x69438666:
      to.mChargeGaugeAngleCount = in.ReadInt32();
      break;
    case 0x54526cb0:
      to.mChargeGaugeAngles0 = in.ReadReal32();
      break;
    case 0x495fc7e8:
      to.mChargeGaugeAngles1 = in.ReadReal32();
      break;
    case 0xc997a0c1:
      to.mChargeGaugeAngles2 = in.ReadReal32();
      break;
    case 0x870ee7a1:
      to.mChargeGaugeAngles3 = in.ReadReal32();
      break;
    case 0x6502347b:
      to.mChargeGaugeScale = in.ReadReal32();
      break;
    case 0xf67a4b24:
      to.mChargeTickCount = in.ReadInt32();
      break;
    case 0x3495bd0c:
      to.mChargeTickAnglePitch = in.ReadReal32();
      break;
    case 0x23f3aab0:
      to.mLockFireScale = in.ReadReal32();
      break;
    case 0x159febf5:
      to.mLockFireDuration = in.ReadReal32();
      break;
    case 0x6df42678:
      to.mLockDaggerScaleStart = in.ReadReal32();
      break;
    case 0xdbff4b69:
      to.mLockDaggerScaleEnd = in.ReadReal32();
      break;
    case 0x74c05ff8:
      to.mLockDaggerAngle0 = in.ReadReal32();
      break;
    case 0x98c88286:
      to.mLockDaggerAngle1 = in.ReadReal32();
      break;
    case 0xe1b168c3:
      to.mLockDaggerAngle2 = in.ReadReal32();
      break;
    case 0x8d741d67:
      to.mLockConfirmClampMin = in.ReadReal32();
      break;
    case 0x3ff83f78:
      to.mLockConfirmClampMax = in.ReadReal32();
      break;
    case 0x0e3e9cfa:
      to.mTargetFlowerClampMin = in.ReadReal32();
      break;
    case 0x3f7c80c6:
      to.mTargetFlowerClampMax = in.ReadReal32();
      break;
    case 0x771c8c76:
      to.mSeekerClampMin = in.ReadReal32();
      break;
    case 0x1ff5f92a:
      to.mSeekerClampMax = in.ReadReal32();
      break;
    case 0x2a2e780f:
      to.mMissileBracketClampMin = in.ReadReal32();
      break;
    case 0x635883e6:
      to.mMissileBracketClampMax = in.ReadReal32();
      break;
    case 0x95292ece:
      to.mInnerBeamClampMin = in.ReadReal32();
      break;
    case 0x872ebd6a:
      to.mInnerBeamClampMax = in.ReadReal32();
      break;
    case 0x33fc584a:
      to.mChargeGaugeClampMin = in.ReadReal32();
      break;
    case 0x8c20f91a:
      to.mChargeGaugeClampMax = in.ReadReal32();
      break;
    case 0xdca3827e:
      to.mLockFireClampMin = in.ReadReal32();
      break;
    case 0x94718fb0:
      to.mLockFireClampMax = in.ReadReal32();
      break;
    case 0x2c397a1c:
      to.mLockDaggerClampMin = in.ReadReal32();
      break;
    case 0x2c235565:
      to.mLockDaggerClampMax = in.ReadReal32();
      break;
    case 0xe2830665:
      to.mGrappleSelectScale = in.ReadReal32();
      break;
    case 0x738f9660:
      to.mGrappleScale = in.ReadReal32();
      break;
    case 0x139bee63:
      to.x44c_ = in.ReadReal32();
      break;
    case 0xe394251d:
      to.mGrappleClampMin = in.ReadReal32();
      break;
    case 0xb380844c:
      to.mGrappleClampMax = in.ReadReal32();
      break;
    case 0x8ef239c9:
      to.mGrappleMinClampScale = in.ReadReal32();
      break;
    case 0x73aa36f4:
      to.mFullChargeFadeDuration = in.ReadReal32();
      break;
    case 0x208f0f62:
      to.mCrosshairsScaleDur = in.ReadReal32();
      break;
    case 0x55e7f5aa:
      to.mChargeGaugePulsePeriod = in.ReadReal32();
      break;
    case 0xba91b3ae:
      to.x468_ = in.ReadReal32();
      break;
    case 0x5f7cd165:
      to.x46c_ = in.ReadReal32();
      break;
    case 0x6412b9e9:
      to.x470_ = in.ReadReal32();
      break;
    case 0xf22028ea:
      to.x474_ = in.ReadReal32();
      break;
    case 0x66a69dd5:
      to.x478_ = in.ReadReal32();
      break;
    case 0x39a9360d:
      to.x47c_ = in.ReadReal32();
      break;
    case 0x3f235ce6:
      to.x480_ = in.ReadReal32();
      break;
    case 0x6a91be42:
      to.x484_ = in.ReadReal32();
      break;
    case 0x88f685a5:
      to.x488_ = in.ReadReal32();
      break;
    case 0xe72adfbf:
      to.x48c_ = in.ReadReal32();
      break;
    case 0x5e0b23cf:
      to.x490_ = in.ReadReal32();
      break;
    case 0x758de706:
      to.mReticuleClampMin = in.ReadReal32();
      break;
    case 0x33874251:
      to.mReticuleClampMax = in.ReadReal32();
      break;
    case 0x001364ce:
      to.mReticuleScale = in.ReadReal32();
      break;
    case 0xe673976b:
      to.mScanTargetClampMin = in.ReadReal32();
      break;
    case 0x45f4ad7a:
      to.mScanTargetClampMax = in.ReadReal32();
      break;
    case 0xfee2f621:
      to.mAngularLagSpeed = in.ReadReal32();
      break;
    case 0x2cd9efd5:
      to.mDrawOrbitPoint = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_Targeting_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf5df5bf4:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x55cf0806:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x720c47b6:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x80f54f8e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x580d25f4:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc0cd06a1:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4ce30fbd:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2bd8add5:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5e6b5ecd:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x13d26411:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x23cf8320:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x25362968:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xdd62e580:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xec11fb01:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x23bbe7e7:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc27a8d05:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2c10a00c:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd9957236:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x65bed653:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1f5d0029:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6aba5ae7:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6ed144f8:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4460a665:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0351574d:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9702cc0b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb8a99257:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xbf88a411:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x08e54890:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb26ea168:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x84c5e1cd:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3a280d7a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2a4c633f:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x83c5631b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe4875f88:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xbbb59280:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x96bb2327:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd0934ba3:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_Targeting_MP1Typedef::DeepCopyTo(const SLdrTwk_Targeting_MP1Typedef& from, SLdrTwk_Targeting_MP1Typedef& to) {
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThermalReticuleColor, to.mThermalReticuleColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mTargetFlowerColor, to.mTargetFlowerColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileBracketColor, to.mMissileBracketColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mInnerBeamColorPower, to.mInnerBeamColorPower);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mInnerBeamColorIce, to.mInnerBeamColorIce);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mInnerBeamColorWave, to.mInnerBeamColorWave);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mInnerBeamColorPlasma, to.mInnerBeamColorPlasma);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mOuterBeamSquareColor, to.mOuterBeamSquareColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mChargeGaugeNonFullColor, to.mChargeGaugeNonFullColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mLockFireColor, to.mLockFireColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mLockDaggerColor, to.mLockDaggerColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mLockConfirmColor, to.mLockConfirmColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mSeekerColor, to.mSeekerColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mGrapplePointSelectColor, to.mGrapplePointSelectColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mGrapplePointColor, to.mGrapplePointColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mLockedGrapplePointSelectColor, to.mLockedGrapplePointSelectColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mChargeGaugePulseColorHigh, to.mChargeGaugePulseColorHigh);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mOrbitPointColor, to.mOrbitPointColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mCrosshairsColor, to.mCrosshairsColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mChargeGaugePulseColorLow, to.mChargeGaugePulseColorLow);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x140_, to.x140_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x150_, to.x150_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x160_, to.x160_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mXrayRetRingColor, to.mXrayRetRingColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x180_, to.x180_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x190_, to.x190_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1a0_, to.x1a0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1b0_, to.x1b0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1c0_, to.x1c0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1d0_, to.x1d0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1e0_, to.x1e0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1f0_, to.x1f0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x200_, to.x200_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x210_, to.x210_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x220_, to.x220_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x230_, to.x230_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x240_, to.x240_);
  to.mTargetRadiusMode = from.mTargetRadiusMode;
  to.mCurrLockOnExitDuration = from.mCurrLockOnExitDuration;
  to.mCurrLockOnEnterDuration = from.mCurrLockOnEnterDuration;
  to.mCurrLockOnSwitchDuration = from.mCurrLockOnSwitchDuration;
  to.mLockConfirmScale = from.mLockConfirmScale;
  to.mNextLockOnEnterDuration = from.mNextLockOnEnterDuration;
  to.mNextLockOnExitDuration = from.mNextLockOnExitDuration;
  to.mNextLockOnSwitchDuration = from.mNextLockOnSwitchDuration;
  to.mSeekerScale = from.mSeekerScale;
  to.mSeekerAngleSpeed = from.mSeekerAngleSpeed;
  to.mXrayRetAngleSpeed = from.mXrayRetAngleSpeed;
  to.x27c_ = from.x27c_;
  to.x280_ = from.x280_;
  to.x284_ = from.x284_;
  to.x288_ = from.x288_;
  to.x28c_ = from.x28c_;
  to.x290_ = from.x290_;
  to.x294_ = from.x294_;
  to.x298_ = from.x298_;
  to.mOrbitPointZOffset = from.mOrbitPointZOffset;
  to.mOrbitPointInTime = from.mOrbitPointInTime;
  to.mOrbitPointOutTime = from.mOrbitPointOutTime;
  to.x2a8_ = from.x2a8_;
  to.x2ac_ = from.x2ac_;
  to.x2b0_ = from.x2b0_;
  to.x2b4_ = from.x2b4_;
  to.x2b8_ = from.x2b8_;
  to.x2bc_ = from.x2bc_;
  to.x2c0_ = from.x2c0_;
  to.x2c4_ = from.x2c4_;
  to.x2c8_ = from.x2c8_;
  to.x2cc_ = from.x2cc_;
  to.x2d0_ = from.x2d0_;
  to.x2d4_ = from.x2d4_;
  to.x2d8_ = from.x2d8_;
  to.x2dc_ = from.x2dc_;
  to.x2e0_ = from.x2e0_;
  to.x2e4_ = from.x2e4_;
  to.x2e8_ = from.x2e8_;
  to.x2ec_ = from.x2ec_;
  to.x2f0_ = from.x2f0_;
  to.x2f4_ = from.x2f4_;
  to.x2f8_ = from.x2f8_;
  to.mTargetFlowerScale = from.mTargetFlowerScale;
  to.mMissileBracketDuration = from.mMissileBracketDuration;
  to.mMissileBracketScaleStart = from.mMissileBracketScaleStart;
  to.mMissileBracketScaleEnd = from.mMissileBracketScaleEnd;
  to.mMissileBracketScaleDuration = from.mMissileBracketScaleDuration;
  to.mLockonDuration = from.mLockonDuration;
  to.mInnerBeamScale = from.mInnerBeamScale;
  to.mChargeGaugeOvershootOffset = from.mChargeGaugeOvershootOffset;
  to.mChargeGaugeOvershootDuration = from.mChargeGaugeOvershootDuration;
  to.mOuterBeamSquaresScale = from.mOuterBeamSquaresScale;
  to.mOuterBeamSquareAngleSetCount = from.mOuterBeamSquareAngleSetCount;
  to.mOuterBeamSquareAngleCount0 = from.mOuterBeamSquareAngleCount0;
  to.mOuterBeamSquareAngles0_0 = from.mOuterBeamSquareAngles0_0;
  to.mOuterBeamSquareAngles0_1 = from.mOuterBeamSquareAngles0_1;
  to.mOuterBeamSquareAngles0_2 = from.mOuterBeamSquareAngles0_2;
  to.mOuterBeamSquareAngles0_3 = from.mOuterBeamSquareAngles0_3;
  to.mOuterBeamSquareAngles0_4 = from.mOuterBeamSquareAngles0_4;
  to.mOuterBeamSquareAngles0_5 = from.mOuterBeamSquareAngles0_5;
  to.mOuterBeamSquareAngles0_6 = from.mOuterBeamSquareAngles0_6;
  to.mOuterBeamSquareAngles0_7 = from.mOuterBeamSquareAngles0_7;
  to.mOuterBeamSquareAngles0_8 = from.mOuterBeamSquareAngles0_8;
  to.mOuterBeamSquareAngleCount1 = from.mOuterBeamSquareAngleCount1;
  to.mOuterBeamSquareAngles1_0 = from.mOuterBeamSquareAngles1_0;
  to.mOuterBeamSquareAngles1_1 = from.mOuterBeamSquareAngles1_1;
  to.mOuterBeamSquareAngles1_2 = from.mOuterBeamSquareAngles1_2;
  to.mOuterBeamSquareAngles1_3 = from.mOuterBeamSquareAngles1_3;
  to.mOuterBeamSquareAngles1_4 = from.mOuterBeamSquareAngles1_4;
  to.mOuterBeamSquareAngles1_5 = from.mOuterBeamSquareAngles1_5;
  to.mOuterBeamSquareAngles1_6 = from.mOuterBeamSquareAngles1_6;
  to.mOuterBeamSquareAngles1_7 = from.mOuterBeamSquareAngles1_7;
  to.mOuterBeamSquareAngles1_8 = from.mOuterBeamSquareAngles1_8;
  to.mOuterBeamSquareAngleCount2 = from.mOuterBeamSquareAngleCount2;
  to.mOuterBeamSquareAngles2_0 = from.mOuterBeamSquareAngles2_0;
  to.mOuterBeamSquareAngles2_1 = from.mOuterBeamSquareAngles2_1;
  to.mOuterBeamSquareAngles2_2 = from.mOuterBeamSquareAngles2_2;
  to.mOuterBeamSquareAngles2_3 = from.mOuterBeamSquareAngles2_3;
  to.mOuterBeamSquareAngles2_4 = from.mOuterBeamSquareAngles2_4;
  to.mOuterBeamSquareAngles2_5 = from.mOuterBeamSquareAngles2_5;
  to.mOuterBeamSquareAngles2_6 = from.mOuterBeamSquareAngles2_6;
  to.mOuterBeamSquareAngles2_7 = from.mOuterBeamSquareAngles2_7;
  to.mOuterBeamSquareAngles2_8 = from.mOuterBeamSquareAngles2_8;
  to.mOuterBeamSquareAngleCount3 = from.mOuterBeamSquareAngleCount3;
  to.mOuterBeamSquareAngles3_0 = from.mOuterBeamSquareAngles3_0;
  to.mOuterBeamSquareAngles3_1 = from.mOuterBeamSquareAngles3_1;
  to.mOuterBeamSquareAngles3_2 = from.mOuterBeamSquareAngles3_2;
  to.mOuterBeamSquareAngles3_3 = from.mOuterBeamSquareAngles3_3;
  to.mOuterBeamSquareAngles3_4 = from.mOuterBeamSquareAngles3_4;
  to.mOuterBeamSquareAngles3_5 = from.mOuterBeamSquareAngles3_5;
  to.mOuterBeamSquareAngles3_6 = from.mOuterBeamSquareAngles3_6;
  to.mOuterBeamSquareAngles3_7 = from.mOuterBeamSquareAngles3_7;
  to.mOuterBeamSquareAngles3_8 = from.mOuterBeamSquareAngles3_8;
  to.mChargeGaugeAngleCount = from.mChargeGaugeAngleCount;
  to.mChargeGaugeAngles0 = from.mChargeGaugeAngles0;
  to.mChargeGaugeAngles1 = from.mChargeGaugeAngles1;
  to.mChargeGaugeAngles2 = from.mChargeGaugeAngles2;
  to.mChargeGaugeAngles3 = from.mChargeGaugeAngles3;
  to.mChargeGaugeScale = from.mChargeGaugeScale;
  to.mChargeTickCount = from.mChargeTickCount;
  to.mChargeTickAnglePitch = from.mChargeTickAnglePitch;
  to.mLockFireScale = from.mLockFireScale;
  to.mLockFireDuration = from.mLockFireDuration;
  to.mLockDaggerScaleStart = from.mLockDaggerScaleStart;
  to.mLockDaggerScaleEnd = from.mLockDaggerScaleEnd;
  to.mLockDaggerAngle0 = from.mLockDaggerAngle0;
  to.mLockDaggerAngle1 = from.mLockDaggerAngle1;
  to.mLockDaggerAngle2 = from.mLockDaggerAngle2;
  to.mLockConfirmClampMin = from.mLockConfirmClampMin;
  to.mLockConfirmClampMax = from.mLockConfirmClampMax;
  to.mTargetFlowerClampMin = from.mTargetFlowerClampMin;
  to.mTargetFlowerClampMax = from.mTargetFlowerClampMax;
  to.mSeekerClampMin = from.mSeekerClampMin;
  to.mSeekerClampMax = from.mSeekerClampMax;
  to.mMissileBracketClampMin = from.mMissileBracketClampMin;
  to.mMissileBracketClampMax = from.mMissileBracketClampMax;
  to.mInnerBeamClampMin = from.mInnerBeamClampMin;
  to.mInnerBeamClampMax = from.mInnerBeamClampMax;
  to.mChargeGaugeClampMin = from.mChargeGaugeClampMin;
  to.mChargeGaugeClampMax = from.mChargeGaugeClampMax;
  to.mLockFireClampMin = from.mLockFireClampMin;
  to.mLockFireClampMax = from.mLockFireClampMax;
  to.mLockDaggerClampMin = from.mLockDaggerClampMin;
  to.mLockDaggerClampMax = from.mLockDaggerClampMax;
  to.mGrappleSelectScale = from.mGrappleSelectScale;
  to.mGrappleScale = from.mGrappleScale;
  to.x44c_ = from.x44c_;
  to.mGrappleClampMin = from.mGrappleClampMin;
  to.mGrappleClampMax = from.mGrappleClampMax;
  to.mGrappleMinClampScale = from.mGrappleMinClampScale;
  to.mFullChargeFadeDuration = from.mFullChargeFadeDuration;
  to.mCrosshairsScaleDur = from.mCrosshairsScaleDur;
  to.mChargeGaugePulsePeriod = from.mChargeGaugePulsePeriod;
  to.x468_ = from.x468_;
  to.x46c_ = from.x46c_;
  to.x470_ = from.x470_;
  to.x474_ = from.x474_;
  to.x478_ = from.x478_;
  to.x47c_ = from.x47c_;
  to.x480_ = from.x480_;
  to.x484_ = from.x484_;
  to.x488_ = from.x488_;
  to.x48c_ = from.x48c_;
  to.x490_ = from.x490_;
  to.mReticuleClampMin = from.mReticuleClampMin;
  to.mReticuleClampMax = from.mReticuleClampMax;
  to.mReticuleScale = from.mReticuleScale;
  to.mScanTargetClampMin = from.mScanTargetClampMin;
  to.mScanTargetClampMax = from.mScanTargetClampMax;
  to.mAngularLagSpeed = from.mAngularLagSpeed;
  to.mDrawOrbitPoint = from.mDrawOrbitPoint;
}

SLdrTwk_Targeting_MP1Typedef SLdrTwk_Targeting_MP1Typedef::MakeCopy(const SLdrTwk_Targeting_MP1Typedef& from) {
  SLdrTwk_Targeting_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}

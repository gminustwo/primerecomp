// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_Gui_MP1Typedef.hpp"

SLdrTwk_Gui_MP1Typedef::SLdrTwk_Gui_MP1Typedef()
: x0_(rstl::string_l("Warning"))
, x18_(rstl::string_l("Damage"))
, x30_(rstl::string_l("Energy Low"))
, x48_(rstl::string_l("Missiles Low"))
, x60_(rstl::string_l("Depleted"))
, mCreditsTable(rstl::string_l("STRG_Credits"))
, mCreditsFont(rstl::string_l("FONT_Deface"))
, mJapaneseCreditsFont(rstl::string_l("FONT_Deface"))
, x190_(rstl::string_l("STRG_CompletionScreen"))
, x1a8_(rstl::string_l("FONT_Deface"))
, x1c0_(rstl::string_l("FONT_Deface"))
, mScanDataDotTexture(CObjectId::Invalid())
, x248_(CObjectId::Invalid())
, x258_(rstl::string_l("FONT_Deface"))
, mMapAlphaInterp(0.3f)
, mPauseBlurFactor(4.0f)
, mRadarXYRadius(5e+01f)
, x29c_(2e+02f)
, x2a0_(1.0f)
, x2a4_(1.0f)
, x2a8_(0.75f)
, mRadarZRadius(3e+01f)
, mRadarZCloseRadius(1e+01f)
, x2b4_(3e+01f)
, mEnergyBarFilledSpeed(99.0f)
, mEnergyBarShadowSpeed(2e+01f)
, mEnergyBarDrainDelay(0.7f)
, mHudDamagePracticalsGainConstant(0.0f)
, mHudDamagePracticalsGainLinear(0.2f)
, mHudDamagePracticalsInitConstant(0.0f)
, mHudDamagePracticalsInitLinear(0.3f)
, mHudDamageLightSpotAngle(5e+01f)
, mDamageLightAngleC(0.0f)
, mDamageLightAngleL(1.0f)
, mDamageLightAngleQ(0.0f)
, mDamageLightPreTranslateX(0.0f)
, mDamageLightPreTranslateY(-4.0f)
, mDamageLightPreTranslateZ(0.8f)
, mDamageLightCenterTranslateX(0.0f)
, mDamageLightCenterTranslateY(-4.0f)
, mDamageLightCenterTranslateZ(0.0f)
, mDamageLightXfXAngle(7e+01f)
, mDamageLightXfZAngle(45.0f)
, mHudDecoShakeTranslateVelConstant(0.0f)
, mHudDecoShakeTranslateVelLinear(0.01f)
, mMaxDecoDamageShakeTranslate(1.5f)
, mDecoDamageShakeDeceleration(0.005f)
, mDecoShakeGainConstant(0.0f)
, mDecoShakeGainLinear(0.01f)
, mDecoShakeInitConstant(0.02f)
, mDecoShakeInitLinear(0.05f)
, mMaxDecoDamageShakeRotate(0.2f)
, mHudCamFovTweak(5)
, mHudCamYTweak(40)
, mHudCamZTweak(16)
, x334_(5.0f)
, x338_(1.0f)
, mVisorBeamMenuDecorFadeTime(0.3f)
, mBeamVisorMenuAnimTime(2.0f)
, mVisorBeamMenuItemActiveScale(1.7f)
, mVisorBeamMenuItemInactiveScale(1.2f)
, mVisorBeamMenuItemTranslate(1.8f)
, x350_(0.5f)
, x354_(0.0f)
, x358_(5.0f)
, x35c_(77.0f)
, x360_(0.9f)
, mThreatRange(1e+01f)
, mRadarScopeCoordRadius(1.65f)
, mRadarPlayerPaintRadius(0.04f)
, mRadarEnemyPaintRadius(0.04f)
, mMissileArrowVisTime(0.5f)
, mHudVisMode(3)
, mHelmetVisMode(4)
, mEnableAutoMapper(1)
, x384_(1)
, mEnableTargetingManager(1)
, mEnablePlayerVisor(1)
, mThreatWarningFraction(0.8f)
, mMissileWarningFraction(0.2f)
, mFreeLookFadeTime(0.3f)
, x39c_(1.0f)
, x3a0_(0.5f)
, x3a4_(-2.0f)
, x3a8_(4.0f)
, mFreeLookSfxPitchScale(3e+03f)
, x3b0_(8.0f)
, x3b4_(0.3f)
, mFaceReflectionOrthoWidth(15)
, mFaceReflectionOrthoHeight(10)
, mFaceReflectionDistance(6)
, mFaceReflectionHeight(9)
, mFaceReflectionAspect(1)
, x3cc_(0.5f)
, mMissileWarningPulseTime(7.0f)
, mExplosionLightFalloffMultConstant(1.0f)
, mExplosionLightFalloffMultLinear(3.0f)
, mExplosionLightFalloffMultQuadratic(0.7f)
, x3e0_(0.7f)
, mHudDamagePeakFactor(0.8f)
, mHudDamageFilterGainConstant(0.0f)
, mHudDamageFilterGainLinear(0.05f)
, mHudDamageFilterInitConstant(0.05f)
, mHudDamageFilterInitLinear(0.05f)
, mEnergyDrainModPeriod(1.0f)
, mHudDamagePulseDuration(1.0f)
, mHudDamageColorGain(1.5f)
, mHudDecoShakeTranslateGain(0.0f)
, mHudLagOffsetScale(1.0f)
, x40c_(0.0f)
, x410_(0.1f)
, x414_(0.1f)
, x418_(5e+01f)
, x41c_(0.7f)
, x420_(1.5f)
, x424_(1.5f)
, x428_(1.2f)
, x42c_(0.0f)
, mScanSidesAngle(6e+01f)
, mScanSidesXScale(0.8f)
, mScanSidesPositionEnd(0.0f)
, x43c_(0.9f)
, mScanSidesDuration(0.3f)
, mScanSidesStartTime(0.2f)
, mScanDataDotRadius(6.0f)
, x44c_(1.0f)
, x450_(0.91f)
, mScanDataDotPosRandMag(144.0f)
, mScanDataDotSeekDurationMin(0.4f)
, mScanDataDotSeekDurationMax(0.8f)
, mScanDataDotHoldDurationMin(0.2f)
, mScanDataDotHoldDurationMax(0.8f)
, mScanAppearanceDuration(0.25f)
, mScanPaneFlashFactor(0.2f)
, mScanPaneFadeInTime(0.1f)
, mScanPaneFadeOutTime(0.1f)
, mBallViewportYReduction(0.2f)
, mScanWindowIdleW(2.0f)
, mScanWindowIdleH(0.8f)
, mScanWindowActiveW(1.1f)
, mScanWindowActiveH(1.1f)
, mScanWindowMagnification(1.35f)
, mScanWindowScanningAspect(1.75f)
, mScanSidesPositionStart(-1e+01f)
, mWtMgrCharsPerSfx(1.0f)
, mXrayFogMode(1)
, mXrayFogNearZ(1e+01f)
, mXrayFogFarZ(5e+01f)
, mThermalVisorLevel(0.3f)
, mHudLightAttMulConstant(1.0f)
, mHudLightAttMulLinear(0.7f)
, mHudLightAttMulQuadratic(0.7f)
, mScanSpeedCount(2)
, mScanSpeeds0(1.0f)
, mScanSpeeds1(3.0f)
, x4c4_(191.0f)
, x4c8_(2.0f)
, x4cc_(2.0f)
, x4d0_(0)
, x4d4_(0.25f)
, x4d8_(0.3f)
, x4dc_(1.0f)
, x4e0_(5)
, x4e4_(4)
, x4e8_(5)
, x4ec_(4)
, x4f0_(1.0f)
, x4f4_(0)
, x4f8_(1.0f)
, x4fc_(0.15f)
, x500_(0.05f)
, x504_(0.05f)
, x508_(0.025f)
, x50c_(0.5f)
, x510_(false)
, mEnergyBarAlwaysResetDelay(false)
, mNoAbsoluteFreeLookSfxPitch(true)
, mEnergyDrainSinusoidalPulse(false)
, mEnergyDrainFilterAdditive(true)
, mShowAutomapperInMorphball(false) {}

SLdrTwk_Gui_MP1Typedef::~SLdrTwk_Gui_MP1Typedef() {}

void SLdrTwk_Gui_MP1Typedef::Load(SLdrTwk_Gui_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x571f07ac:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x0d300def:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x3cf6e6c5:
      to.x30_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x376793d9:
      to.x48_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x86c38937:
      to.x60_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xef034f17:
      SLdrColor_MP1Typedef::Load(to.mXrayFogColor, in, context);
      break;
    case 0xb87d57ad:
      SLdrColor_MP1Typedef::Load(to.mThermalVisorColor, in, context);
      break;
    case 0x46f773b1:
      SLdrColor_MP1Typedef::Load(to.mCombatVisorHudLightAdd, in, context);
      break;
    case 0x102b6af9:
      SLdrColor_MP1Typedef::Load(to.mXRayVisorHudLightAdd, in, context);
      break;
    case 0xcc820594:
      SLdrColor_MP1Typedef::Load(to.mScanVisorHudLightAdd, in, context);
      break;
    case 0xea0dbca7:
      SLdrColor_MP1Typedef::Load(to.mThermalVisorHudLightAdd, in, context);
      break;
    case 0xd97278d9:
      SLdrColor_MP1Typedef::Load(to.mCombatVisorHudLightMultiply, in, context);
      break;
    case 0x842523fd:
      SLdrColor_MP1Typedef::Load(to.mXRayVisorHudLightMultiply, in, context);
      break;
    case 0xc0a2d58e:
      SLdrColor_MP1Typedef::Load(to.mScanVisorHudLightMultiply, in, context);
      break;
    case 0x89d20ba5:
      SLdrColor_MP1Typedef::Load(to.mThermalVisorHudLightMultiply, in, context);
      break;
    case 0x99ff8d35:
      SLdrColor_MP1Typedef::Load(to.mHudReflectivityLightColor, in, context);
      break;
    case 0x038096ff:
      to.mCreditsTable = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xd9d6460f:
      to.mCreditsFont = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xd8bd7b7e:
      to.mJapaneseCreditsFont = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xe633953f:
      SLdrColor_MP1Typedef::Load(to.mCreditsTextFontColor, in, context);
      break;
    case 0xef113e7d:
      SLdrColor_MP1Typedef::Load(to.mCreditsTextBorderColor, in, context);
      break;
    case 0x3fc60b00:
      to.x190_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x3c6058f5:
      to.x1a8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x65f79a4f:
      to.x1c0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x11d15ca2:
      SLdrColor_MP1Typedef::Load(to.mCompletionTitleColor, in, context);
      break;
    case 0x7d5a57fe:
      SLdrColor_MP1Typedef::Load(to.mCompletionTitleOutlineColor, in, context);
      break;
    case 0x6d872ded:
      SLdrColor_MP1Typedef::Load(to.mCompletionBodyColor, in, context);
      break;
    case 0xadb3f0aa:
      SLdrColor_MP1Typedef::Load(to.mCompletionBodyOutlineColor, in, context);
      break;
    case 0xa6428120:
      SLdrColor_MP1Typedef::Load(to.mCompletionUnlockColor, in, context);
      break;
    case 0xd750f450:
      SLdrColor_MP1Typedef::Load(to.mCompletionUnlockOutlineColor, in, context);
      break;
    case 0xd4d8f38e:
      to.mScanDataDotTexture = CObjectId(in);
      break;
    case 0x6d031b91:
      to.x248_ = CObjectId(in);
      break;
    case 0xae9861d5:
      to.x258_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x96bbc566:
      SLdrColor_MP1Typedef::Load(to.x270_, in, context);
      break;
    case 0x9ea3c668:
      SLdrColor_MP1Typedef::Load(to.x280_, in, context);
      break;
    case 0x33f0af79:
      to.mMapAlphaInterp = in.ReadReal32();
      break;
    case 0xf5193253:
      to.mPauseBlurFactor = in.ReadReal32();
      break;
    case 0x65fae12d:
      to.mRadarXYRadius = in.ReadReal32();
      break;
    case 0x30af8f8d:
      to.x29c_ = in.ReadReal32();
      break;
    case 0xc9ef30c1:
      to.x2a0_ = in.ReadReal32();
      break;
    case 0xb56d73db:
      to.x2a4_ = in.ReadReal32();
      break;
    case 0x0fc51714:
      to.x2a8_ = in.ReadReal32();
      break;
    case 0xe46e307c:
      to.mRadarZRadius = in.ReadReal32();
      break;
    case 0x725259ea:
      to.mRadarZCloseRadius = in.ReadReal32();
      break;
    case 0x66485abb:
      to.x2b4_ = in.ReadReal32();
      break;
    case 0x74ec0bfa:
      to.mEnergyBarFilledSpeed = in.ReadReal32();
      break;
    case 0x43bfe8c2:
      to.mEnergyBarShadowSpeed = in.ReadReal32();
      break;
    case 0xdc8f2076:
      to.mEnergyBarDrainDelay = in.ReadReal32();
      break;
    case 0x684d5c84:
      to.mHudDamagePracticalsGainConstant = in.ReadReal32();
      break;
    case 0x905e10bc:
      to.mHudDamagePracticalsGainLinear = in.ReadReal32();
      break;
    case 0x199758f4:
      to.mHudDamagePracticalsInitConstant = in.ReadReal32();
      break;
    case 0x06158dbd:
      to.mHudDamagePracticalsInitLinear = in.ReadReal32();
      break;
    case 0xb39e051a:
      to.mHudDamageLightSpotAngle = in.ReadReal32();
      break;
    case 0x33af74b3:
      to.mDamageLightAngleC = in.ReadReal32();
      break;
    case 0x939b3255:
      to.mDamageLightAngleL = in.ReadReal32();
      break;
    case 0x65978468:
      to.mDamageLightAngleQ = in.ReadReal32();
      break;
    case 0xbe2ee3b7:
      to.mDamageLightPreTranslateX = in.ReadReal32();
      break;
    case 0x749dd35e:
      to.mDamageLightPreTranslateY = in.ReadReal32();
      break;
    case 0x5f88bfc0:
      to.mDamageLightPreTranslateZ = in.ReadReal32();
      break;
    case 0x2641d386:
      to.mDamageLightCenterTranslateX = in.ReadReal32();
      break;
    case 0x5ddfdbbd:
      to.mDamageLightCenterTranslateY = in.ReadReal32();
      break;
    case 0xb18d38f6:
      to.mDamageLightCenterTranslateZ = in.ReadReal32();
      break;
    case 0x987ad3fe:
      to.mDamageLightXfXAngle = in.ReadReal32();
      break;
    case 0xb467ae5e:
      to.mDamageLightXfZAngle = in.ReadReal32();
      break;
    case 0x939e8b49:
      to.mHudDecoShakeTranslateVelConstant = in.ReadReal32();
      break;
    case 0x832a51aa:
      to.mHudDecoShakeTranslateVelLinear = in.ReadReal32();
      break;
    case 0xed932323:
      to.mMaxDecoDamageShakeTranslate = in.ReadReal32();
      break;
    case 0x69d5cc52:
      to.mDecoDamageShakeDeceleration = in.ReadReal32();
      break;
    case 0x36c0999c:
      to.mDecoShakeGainConstant = in.ReadReal32();
      break;
    case 0x069e0bfc:
      to.mDecoShakeGainLinear = in.ReadReal32();
      break;
    case 0xa9f77dc1:
      to.mDecoShakeInitConstant = in.ReadReal32();
      break;
    case 0xc640930a:
      to.mDecoShakeInitLinear = in.ReadReal32();
      break;
    case 0xde52ca54:
      to.mMaxDecoDamageShakeRotate = in.ReadReal32();
      break;
    case 0x54ccb1c3:
      to.mHudCamFovTweak = in.ReadInt32();
      break;
    case 0x1040d6ee:
      to.mHudCamYTweak = in.ReadInt32();
      break;
    case 0xf70cebcf:
      to.mHudCamZTweak = in.ReadInt32();
      break;
    case 0xa4868bd2:
      to.x334_ = in.ReadReal32();
      break;
    case 0x20af4613:
      to.x338_ = in.ReadReal32();
      break;
    case 0xda7afd3f:
      to.mVisorBeamMenuDecorFadeTime = in.ReadReal32();
      break;
    case 0x730115e2:
      to.mBeamVisorMenuAnimTime = in.ReadReal32();
      break;
    case 0x90a9e252:
      to.mVisorBeamMenuItemActiveScale = in.ReadReal32();
      break;
    case 0xd890cf9b:
      to.mVisorBeamMenuItemInactiveScale = in.ReadReal32();
      break;
    case 0x46af7043:
      to.mVisorBeamMenuItemTranslate = in.ReadReal32();
      break;
    case 0x58898cef:
      to.x350_ = in.ReadReal32();
      break;
    case 0x2ecbf10b:
      to.x354_ = in.ReadReal32();
      break;
    case 0x5f74d551:
      to.x358_ = in.ReadReal32();
      break;
    case 0x441ab585:
      to.x35c_ = in.ReadReal32();
      break;
    case 0xc90989d1:
      to.x360_ = in.ReadReal32();
      break;
    case 0x2a141e05:
      to.mThreatRange = in.ReadReal32();
      break;
    case 0x050ab17a:
      to.mRadarScopeCoordRadius = in.ReadReal32();
      break;
    case 0xbd861ff5:
      to.mRadarPlayerPaintRadius = in.ReadReal32();
      break;
    case 0x14fd34bd:
      to.mRadarEnemyPaintRadius = in.ReadReal32();
      break;
    case 0xc0a6ffb1:
      to.mMissileArrowVisTime = in.ReadReal32();
      break;
    case 0xc63bbddf:
      to.mHudVisMode = in.ReadInt32();
      break;
    case 0x31c33618:
      to.mHelmetVisMode = in.ReadInt32();
      break;
    case 0x9a7e2e41:
      to.mEnableAutoMapper = in.ReadInt32();
      break;
    case 0xafee3bf3:
      to.x384_ = in.ReadInt32();
      break;
    case 0x3f259a0a:
      to.mEnableTargetingManager = in.ReadInt32();
      break;
    case 0x4fff0b79:
      to.mEnablePlayerVisor = in.ReadInt32();
      break;
    case 0x4fe9bfab:
      to.mThreatWarningFraction = in.ReadReal32();
      break;
    case 0xfe0488d2:
      to.mMissileWarningFraction = in.ReadReal32();
      break;
    case 0xc3497340:
      to.mFreeLookFadeTime = in.ReadReal32();
      break;
    case 0xf5cfc51d:
      to.x39c_ = in.ReadReal32();
      break;
    case 0xb6353dc0:
      to.x3a0_ = in.ReadReal32();
      break;
    case 0x80895793:
      to.x3a4_ = in.ReadReal32();
      break;
    case 0x22ed197f:
      to.x3a8_ = in.ReadReal32();
      break;
    case 0x76b68897:
      to.mFreeLookSfxPitchScale = in.ReadReal32();
      break;
    case 0x1cc981de:
      to.x3b0_ = in.ReadReal32();
      break;
    case 0x61747f4c:
      to.x3b4_ = in.ReadReal32();
      break;
    case 0x76684816:
      to.mFaceReflectionOrthoWidth = in.ReadInt32();
      break;
    case 0x80f4b2b5:
      to.mFaceReflectionOrthoHeight = in.ReadInt32();
      break;
    case 0x3cf30f9d:
      to.mFaceReflectionDistance = in.ReadInt32();
      break;
    case 0xc3ca40da:
      to.mFaceReflectionHeight = in.ReadInt32();
      break;
    case 0x954fa874:
      to.mFaceReflectionAspect = in.ReadInt32();
      break;
    case 0xa8bb9d52:
      to.x3cc_ = in.ReadReal32();
      break;
    case 0x8dc87a46:
      to.mMissileWarningPulseTime = in.ReadReal32();
      break;
    case 0x173e2b5f:
      to.mExplosionLightFalloffMultConstant = in.ReadReal32();
      break;
    case 0xea56dc63:
      to.mExplosionLightFalloffMultLinear = in.ReadReal32();
      break;
    case 0xce8b9086:
      to.mExplosionLightFalloffMultQuadratic = in.ReadReal32();
      break;
    case 0xa042507a:
      to.x3e0_ = in.ReadReal32();
      break;
    case 0x73251181:
      to.mHudDamagePeakFactor = in.ReadReal32();
      break;
    case 0x6eda409a:
      to.mHudDamageFilterGainConstant = in.ReadReal32();
      break;
    case 0xd0ef08eb:
      to.mHudDamageFilterGainLinear = in.ReadReal32();
      break;
    case 0x14373ff2:
      to.mHudDamageFilterInitConstant = in.ReadReal32();
      break;
    case 0x51a14d05:
      to.mHudDamageFilterInitLinear = in.ReadReal32();
      break;
    case 0xa63984f4:
      to.mEnergyDrainModPeriod = in.ReadReal32();
      break;
    case 0x1a08ea3f:
      to.mHudDamagePulseDuration = in.ReadReal32();
      break;
    case 0x1bc37c52:
      to.mHudDamageColorGain = in.ReadReal32();
      break;
    case 0xfb05d603:
      to.mHudDecoShakeTranslateGain = in.ReadReal32();
      break;
    case 0x3d96bc07:
      to.mHudLagOffsetScale = in.ReadReal32();
      break;
    case 0x67d4ba08:
      to.x40c_ = in.ReadReal32();
      break;
    case 0x8622a81b:
      to.x410_ = in.ReadReal32();
      break;
    case 0xe59daa30:
      to.x414_ = in.ReadReal32();
      break;
    case 0xd73fc30e:
      to.x418_ = in.ReadReal32();
      break;
    case 0x220f788c:
      to.x41c_ = in.ReadReal32();
      break;
    case 0x0062b29b:
      to.x420_ = in.ReadReal32();
      break;
    case 0x5740ed36:
      to.x424_ = in.ReadReal32();
      break;
    case 0x41c62b72:
      to.x428_ = in.ReadReal32();
      break;
    case 0x9ead12c9:
      to.x42c_ = in.ReadReal32();
      break;
    case 0x61d4b63c:
      to.mScanSidesAngle = in.ReadReal32();
      break;
    case 0x20baa61f:
      to.mScanSidesXScale = in.ReadReal32();
      break;
    case 0x67eaf145:
      to.mScanSidesPositionEnd = in.ReadReal32();
      break;
    case 0xdd25114d:
      to.x43c_ = in.ReadReal32();
      break;
    case 0x43aaf7e7:
      to.mScanSidesDuration = in.ReadReal32();
      break;
    case 0x76ea9408:
      to.mScanSidesStartTime = in.ReadReal32();
      break;
    case 0x863f5444:
      to.mScanDataDotRadius = in.ReadReal32();
      break;
    case 0x6927e5b9:
      to.x44c_ = in.ReadReal32();
      break;
    case 0x1255b193:
      to.x450_ = in.ReadReal32();
      break;
    case 0x4eed144e:
      to.mScanDataDotPosRandMag = in.ReadReal32();
      break;
    case 0x97242cc7:
      to.mScanDataDotSeekDurationMin = in.ReadReal32();
      break;
    case 0x43e4c8e6:
      to.mScanDataDotSeekDurationMax = in.ReadReal32();
      break;
    case 0xafb56915:
      to.mScanDataDotHoldDurationMin = in.ReadReal32();
      break;
    case 0x214e6cbb:
      to.mScanDataDotHoldDurationMax = in.ReadReal32();
      break;
    case 0x474648af:
      to.mScanAppearanceDuration = in.ReadReal32();
      break;
    case 0x023877fe:
      to.mScanPaneFlashFactor = in.ReadReal32();
      break;
    case 0x6d74c84d:
      to.mScanPaneFadeInTime = in.ReadReal32();
      break;
    case 0x3f8284d6:
      to.mScanPaneFadeOutTime = in.ReadReal32();
      break;
    case 0xbed4fd05:
      to.mBallViewportYReduction = in.ReadReal32();
      break;
    case 0x89fb5f6e:
      to.mScanWindowIdleW = in.ReadReal32();
      break;
    case 0x1ea390f9:
      to.mScanWindowIdleH = in.ReadReal32();
      break;
    case 0x70070f27:
      to.mScanWindowActiveW = in.ReadReal32();
      break;
    case 0x4722cfe8:
      to.mScanWindowActiveH = in.ReadReal32();
      break;
    case 0xc36932e8:
      to.mScanWindowMagnification = in.ReadReal32();
      break;
    case 0xa29a82a5:
      to.mScanWindowScanningAspect = in.ReadReal32();
      break;
    case 0xdf06aa24:
      to.mScanSidesPositionStart = in.ReadReal32();
      break;
    case 0x9d2df313:
      to.mWtMgrCharsPerSfx = in.ReadReal32();
      break;
    case 0x9115b9f1:
      to.mXrayFogMode = in.ReadInt32();
      break;
    case 0x55871617:
      to.mXrayFogNearZ = in.ReadReal32();
      break;
    case 0x6e21ec41:
      to.mXrayFogFarZ = in.ReadReal32();
      break;
    case 0x7c81b0c6:
      to.mThermalVisorLevel = in.ReadReal32();
      break;
    case 0x5e346e27:
      to.mHudLightAttMulConstant = in.ReadReal32();
      break;
    case 0xee72539a:
      to.mHudLightAttMulLinear = in.ReadReal32();
      break;
    case 0x21f5e29d:
      to.mHudLightAttMulQuadratic = in.ReadReal32();
      break;
    case 0xade63ecf:
      to.mScanSpeedCount = in.ReadInt32();
      break;
    case 0x6ff9e922:
      to.mScanSpeeds0 = in.ReadReal32();
      break;
    case 0x272a689b:
      to.mScanSpeeds1 = in.ReadReal32();
      break;
    case 0x424c4754:
      to.x4c4_ = in.ReadReal32();
      break;
    case 0xa23da87d:
      to.x4c8_ = in.ReadReal32();
      break;
    case 0xa6adc803:
      to.x4cc_ = in.ReadReal32();
      break;
    case 0x42b34589:
      to.x4d0_ = in.ReadUint32();
      break;
    case 0xcb79d453:
      to.x4d4_ = in.ReadReal32();
      break;
    case 0x092d6f75:
      to.x4d8_ = in.ReadReal32();
      break;
    case 0xf3f35382:
      to.x4dc_ = in.ReadReal32();
      break;
    case 0x40ee05f5:
      to.x4e0_ = in.ReadInt32();
      break;
    case 0xf93e966f:
      to.x4e4_ = in.ReadInt32();
      break;
    case 0x14afb3f4:
      to.x4e8_ = in.ReadInt32();
      break;
    case 0x0cee1091:
      to.x4ec_ = in.ReadInt32();
      break;
    case 0x3b1eff46:
      to.x4f0_ = in.ReadReal32();
      break;
    case 0x5f50e766:
      to.x4f4_ = in.ReadUint32();
      break;
    case 0xd45f4eb7:
      to.x4f8_ = in.ReadReal32();
      break;
    case 0x8364b92e:
      to.x4fc_ = in.ReadReal32();
      break;
    case 0xefeaf607:
      to.x500_ = in.ReadReal32();
      break;
    case 0xb5cfb99e:
      to.x504_ = in.ReadReal32();
      break;
    case 0x774310d1:
      to.x508_ = in.ReadReal32();
      break;
    case 0xe409a3c2:
      to.x50c_ = in.ReadReal32();
      break;
    case 0x80c035bc:
      to.x510_ = in.ReadBool();
      break;
    case 0x02b20dc0:
      to.mEnergyBarAlwaysResetDelay = in.ReadBool();
      break;
    case 0x1b80626b:
      to.mNoAbsoluteFreeLookSfxPitch = in.ReadBool();
      break;
    case 0xbe8a24dc:
      to.mEnergyDrainSinusoidalPulse = in.ReadBool();
      break;
    case 0x2f90e8b9:
      to.mEnergyDrainFilterAdditive = in.ReadBool();
      break;
    case 0x772fdb86:
      to.mShowAutomapperInMorphball = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_Gui_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xef034f17:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb87d57ad:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x46f773b1:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x102b6af9:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xcc820594:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xea0dbca7:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd97278d9:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x842523fd:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc0a2d58e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x89d20ba5:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x99ff8d35:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe633953f:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xef113e7d:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x11d15ca2:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7d5a57fe:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6d872ded:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xadb3f0aa:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa6428120:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd750f450:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x96bbc566:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9ea3c668:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_Gui_MP1Typedef::DeepCopyTo(const SLdrTwk_Gui_MP1Typedef& from, SLdrTwk_Gui_MP1Typedef& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  NScriptLoader::DeepCopy(from.x48_, to.x48_);
  NScriptLoader::DeepCopy(from.x60_, to.x60_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mXrayFogColor, to.mXrayFogColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThermalVisorColor, to.mThermalVisorColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mCombatVisorHudLightAdd, to.mCombatVisorHudLightAdd);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mXRayVisorHudLightAdd, to.mXRayVisorHudLightAdd);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanVisorHudLightAdd, to.mScanVisorHudLightAdd);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThermalVisorHudLightAdd, to.mThermalVisorHudLightAdd);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mCombatVisorHudLightMultiply, to.mCombatVisorHudLightMultiply);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mXRayVisorHudLightMultiply, to.mXRayVisorHudLightMultiply);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanVisorHudLightMultiply, to.mScanVisorHudLightMultiply);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThermalVisorHudLightMultiply, to.mThermalVisorHudLightMultiply);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mHudReflectivityLightColor, to.mHudReflectivityLightColor);
  NScriptLoader::DeepCopy(from.mCreditsTable, to.mCreditsTable);
  NScriptLoader::DeepCopy(from.mCreditsFont, to.mCreditsFont);
  NScriptLoader::DeepCopy(from.mJapaneseCreditsFont, to.mJapaneseCreditsFont);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mCreditsTextFontColor, to.mCreditsTextFontColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mCreditsTextBorderColor, to.mCreditsTextBorderColor);
  NScriptLoader::DeepCopy(from.x190_, to.x190_);
  NScriptLoader::DeepCopy(from.x1a8_, to.x1a8_);
  NScriptLoader::DeepCopy(from.x1c0_, to.x1c0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mCompletionTitleColor, to.mCompletionTitleColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mCompletionTitleOutlineColor, to.mCompletionTitleOutlineColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mCompletionBodyColor, to.mCompletionBodyColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mCompletionBodyOutlineColor, to.mCompletionBodyOutlineColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mCompletionUnlockColor, to.mCompletionUnlockColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mCompletionUnlockOutlineColor, to.mCompletionUnlockOutlineColor);
  to.mScanDataDotTexture = from.mScanDataDotTexture;
  to.x248_ = from.x248_;
  NScriptLoader::DeepCopy(from.x258_, to.x258_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x270_, to.x270_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x280_, to.x280_);
  to.mMapAlphaInterp = from.mMapAlphaInterp;
  to.mPauseBlurFactor = from.mPauseBlurFactor;
  to.mRadarXYRadius = from.mRadarXYRadius;
  to.x29c_ = from.x29c_;
  to.x2a0_ = from.x2a0_;
  to.x2a4_ = from.x2a4_;
  to.x2a8_ = from.x2a8_;
  to.mRadarZRadius = from.mRadarZRadius;
  to.mRadarZCloseRadius = from.mRadarZCloseRadius;
  to.x2b4_ = from.x2b4_;
  to.mEnergyBarFilledSpeed = from.mEnergyBarFilledSpeed;
  to.mEnergyBarShadowSpeed = from.mEnergyBarShadowSpeed;
  to.mEnergyBarDrainDelay = from.mEnergyBarDrainDelay;
  to.mHudDamagePracticalsGainConstant = from.mHudDamagePracticalsGainConstant;
  to.mHudDamagePracticalsGainLinear = from.mHudDamagePracticalsGainLinear;
  to.mHudDamagePracticalsInitConstant = from.mHudDamagePracticalsInitConstant;
  to.mHudDamagePracticalsInitLinear = from.mHudDamagePracticalsInitLinear;
  to.mHudDamageLightSpotAngle = from.mHudDamageLightSpotAngle;
  to.mDamageLightAngleC = from.mDamageLightAngleC;
  to.mDamageLightAngleL = from.mDamageLightAngleL;
  to.mDamageLightAngleQ = from.mDamageLightAngleQ;
  to.mDamageLightPreTranslateX = from.mDamageLightPreTranslateX;
  to.mDamageLightPreTranslateY = from.mDamageLightPreTranslateY;
  to.mDamageLightPreTranslateZ = from.mDamageLightPreTranslateZ;
  to.mDamageLightCenterTranslateX = from.mDamageLightCenterTranslateX;
  to.mDamageLightCenterTranslateY = from.mDamageLightCenterTranslateY;
  to.mDamageLightCenterTranslateZ = from.mDamageLightCenterTranslateZ;
  to.mDamageLightXfXAngle = from.mDamageLightXfXAngle;
  to.mDamageLightXfZAngle = from.mDamageLightXfZAngle;
  to.mHudDecoShakeTranslateVelConstant = from.mHudDecoShakeTranslateVelConstant;
  to.mHudDecoShakeTranslateVelLinear = from.mHudDecoShakeTranslateVelLinear;
  to.mMaxDecoDamageShakeTranslate = from.mMaxDecoDamageShakeTranslate;
  to.mDecoDamageShakeDeceleration = from.mDecoDamageShakeDeceleration;
  to.mDecoShakeGainConstant = from.mDecoShakeGainConstant;
  to.mDecoShakeGainLinear = from.mDecoShakeGainLinear;
  to.mDecoShakeInitConstant = from.mDecoShakeInitConstant;
  to.mDecoShakeInitLinear = from.mDecoShakeInitLinear;
  to.mMaxDecoDamageShakeRotate = from.mMaxDecoDamageShakeRotate;
  to.mHudCamFovTweak = from.mHudCamFovTweak;
  to.mHudCamYTweak = from.mHudCamYTweak;
  to.mHudCamZTweak = from.mHudCamZTweak;
  to.x334_ = from.x334_;
  to.x338_ = from.x338_;
  to.mVisorBeamMenuDecorFadeTime = from.mVisorBeamMenuDecorFadeTime;
  to.mBeamVisorMenuAnimTime = from.mBeamVisorMenuAnimTime;
  to.mVisorBeamMenuItemActiveScale = from.mVisorBeamMenuItemActiveScale;
  to.mVisorBeamMenuItemInactiveScale = from.mVisorBeamMenuItemInactiveScale;
  to.mVisorBeamMenuItemTranslate = from.mVisorBeamMenuItemTranslate;
  to.x350_ = from.x350_;
  to.x354_ = from.x354_;
  to.x358_ = from.x358_;
  to.x35c_ = from.x35c_;
  to.x360_ = from.x360_;
  to.mThreatRange = from.mThreatRange;
  to.mRadarScopeCoordRadius = from.mRadarScopeCoordRadius;
  to.mRadarPlayerPaintRadius = from.mRadarPlayerPaintRadius;
  to.mRadarEnemyPaintRadius = from.mRadarEnemyPaintRadius;
  to.mMissileArrowVisTime = from.mMissileArrowVisTime;
  to.mHudVisMode = from.mHudVisMode;
  to.mHelmetVisMode = from.mHelmetVisMode;
  to.mEnableAutoMapper = from.mEnableAutoMapper;
  to.x384_ = from.x384_;
  to.mEnableTargetingManager = from.mEnableTargetingManager;
  to.mEnablePlayerVisor = from.mEnablePlayerVisor;
  to.mThreatWarningFraction = from.mThreatWarningFraction;
  to.mMissileWarningFraction = from.mMissileWarningFraction;
  to.mFreeLookFadeTime = from.mFreeLookFadeTime;
  to.x39c_ = from.x39c_;
  to.x3a0_ = from.x3a0_;
  to.x3a4_ = from.x3a4_;
  to.x3a8_ = from.x3a8_;
  to.mFreeLookSfxPitchScale = from.mFreeLookSfxPitchScale;
  to.x3b0_ = from.x3b0_;
  to.x3b4_ = from.x3b4_;
  to.mFaceReflectionOrthoWidth = from.mFaceReflectionOrthoWidth;
  to.mFaceReflectionOrthoHeight = from.mFaceReflectionOrthoHeight;
  to.mFaceReflectionDistance = from.mFaceReflectionDistance;
  to.mFaceReflectionHeight = from.mFaceReflectionHeight;
  to.mFaceReflectionAspect = from.mFaceReflectionAspect;
  to.x3cc_ = from.x3cc_;
  to.mMissileWarningPulseTime = from.mMissileWarningPulseTime;
  to.mExplosionLightFalloffMultConstant = from.mExplosionLightFalloffMultConstant;
  to.mExplosionLightFalloffMultLinear = from.mExplosionLightFalloffMultLinear;
  to.mExplosionLightFalloffMultQuadratic = from.mExplosionLightFalloffMultQuadratic;
  to.x3e0_ = from.x3e0_;
  to.mHudDamagePeakFactor = from.mHudDamagePeakFactor;
  to.mHudDamageFilterGainConstant = from.mHudDamageFilterGainConstant;
  to.mHudDamageFilterGainLinear = from.mHudDamageFilterGainLinear;
  to.mHudDamageFilterInitConstant = from.mHudDamageFilterInitConstant;
  to.mHudDamageFilterInitLinear = from.mHudDamageFilterInitLinear;
  to.mEnergyDrainModPeriod = from.mEnergyDrainModPeriod;
  to.mHudDamagePulseDuration = from.mHudDamagePulseDuration;
  to.mHudDamageColorGain = from.mHudDamageColorGain;
  to.mHudDecoShakeTranslateGain = from.mHudDecoShakeTranslateGain;
  to.mHudLagOffsetScale = from.mHudLagOffsetScale;
  to.x40c_ = from.x40c_;
  to.x410_ = from.x410_;
  to.x414_ = from.x414_;
  to.x418_ = from.x418_;
  to.x41c_ = from.x41c_;
  to.x420_ = from.x420_;
  to.x424_ = from.x424_;
  to.x428_ = from.x428_;
  to.x42c_ = from.x42c_;
  to.mScanSidesAngle = from.mScanSidesAngle;
  to.mScanSidesXScale = from.mScanSidesXScale;
  to.mScanSidesPositionEnd = from.mScanSidesPositionEnd;
  to.x43c_ = from.x43c_;
  to.mScanSidesDuration = from.mScanSidesDuration;
  to.mScanSidesStartTime = from.mScanSidesStartTime;
  to.mScanDataDotRadius = from.mScanDataDotRadius;
  to.x44c_ = from.x44c_;
  to.x450_ = from.x450_;
  to.mScanDataDotPosRandMag = from.mScanDataDotPosRandMag;
  to.mScanDataDotSeekDurationMin = from.mScanDataDotSeekDurationMin;
  to.mScanDataDotSeekDurationMax = from.mScanDataDotSeekDurationMax;
  to.mScanDataDotHoldDurationMin = from.mScanDataDotHoldDurationMin;
  to.mScanDataDotHoldDurationMax = from.mScanDataDotHoldDurationMax;
  to.mScanAppearanceDuration = from.mScanAppearanceDuration;
  to.mScanPaneFlashFactor = from.mScanPaneFlashFactor;
  to.mScanPaneFadeInTime = from.mScanPaneFadeInTime;
  to.mScanPaneFadeOutTime = from.mScanPaneFadeOutTime;
  to.mBallViewportYReduction = from.mBallViewportYReduction;
  to.mScanWindowIdleW = from.mScanWindowIdleW;
  to.mScanWindowIdleH = from.mScanWindowIdleH;
  to.mScanWindowActiveW = from.mScanWindowActiveW;
  to.mScanWindowActiveH = from.mScanWindowActiveH;
  to.mScanWindowMagnification = from.mScanWindowMagnification;
  to.mScanWindowScanningAspect = from.mScanWindowScanningAspect;
  to.mScanSidesPositionStart = from.mScanSidesPositionStart;
  to.mWtMgrCharsPerSfx = from.mWtMgrCharsPerSfx;
  to.mXrayFogMode = from.mXrayFogMode;
  to.mXrayFogNearZ = from.mXrayFogNearZ;
  to.mXrayFogFarZ = from.mXrayFogFarZ;
  to.mThermalVisorLevel = from.mThermalVisorLevel;
  to.mHudLightAttMulConstant = from.mHudLightAttMulConstant;
  to.mHudLightAttMulLinear = from.mHudLightAttMulLinear;
  to.mHudLightAttMulQuadratic = from.mHudLightAttMulQuadratic;
  to.mScanSpeedCount = from.mScanSpeedCount;
  to.mScanSpeeds0 = from.mScanSpeeds0;
  to.mScanSpeeds1 = from.mScanSpeeds1;
  to.x4c4_ = from.x4c4_;
  to.x4c8_ = from.x4c8_;
  to.x4cc_ = from.x4cc_;
  to.x4d0_ = from.x4d0_;
  to.x4d4_ = from.x4d4_;
  to.x4d8_ = from.x4d8_;
  to.x4dc_ = from.x4dc_;
  to.x4e0_ = from.x4e0_;
  to.x4e4_ = from.x4e4_;
  to.x4e8_ = from.x4e8_;
  to.x4ec_ = from.x4ec_;
  to.x4f0_ = from.x4f0_;
  to.x4f4_ = from.x4f4_;
  to.x4f8_ = from.x4f8_;
  to.x4fc_ = from.x4fc_;
  to.x500_ = from.x500_;
  to.x504_ = from.x504_;
  to.x508_ = from.x508_;
  to.x50c_ = from.x50c_;
  to.x510_ = from.x510_;
  to.mEnergyBarAlwaysResetDelay = from.mEnergyBarAlwaysResetDelay;
  to.mNoAbsoluteFreeLookSfxPitch = from.mNoAbsoluteFreeLookSfxPitch;
  to.mEnergyDrainSinusoidalPulse = from.mEnergyDrainSinusoidalPulse;
  to.mEnergyDrainFilterAdditive = from.mEnergyDrainFilterAdditive;
  to.mShowAutomapperInMorphball = from.mShowAutomapperInMorphball;
}

SLdrTwk_Gui_MP1Typedef SLdrTwk_Gui_MP1Typedef::MakeCopy(const SLdrTwk_Gui_MP1Typedef& from) {
  SLdrTwk_Gui_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}

#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"

struct SLdrTwk_Gui_MP1Typedef;

class CTweakGuiMP1 : public ITweakObjectMP1, public TOneStatic< CTweakGuiMP1 > {
public:
  CTweakGuiMP1(const SLdrTwk_Gui_MP1Typedef& from);

  static float FaceReflectionDistanceDebugValueToActualValue(float value);
  static float FaceReflectionHeightDebugValueToActualValue(float value);
  static float FaceReflectionAspectDebugValueToActualValue(float value);
  static float FaceReflectionOrthoWidthDebugValueToActualValue(float value);
  static float FaceReflectionOrthoHeightDebugValueToActualValue(float value);

  inline float GetMapAlphaInterpolant() const { return mMapAlphaInterp; }
  inline float GetPauseBlurFactor() const { return mPauseBlurFactor; }
  inline float GetRadarXYRadius() const { return mRadarXYRadius; }
  inline float GetRadarZRadius() const { return mRadarZRadius; }
  inline float GetRadarZCloseRadius() const { return mRadarZCloseRadius; }
  inline float GetEnergyBarFilledSpeed() const { return mEnergyBarFilledSpeed; }
  inline float GetEnergyBarShadowSpeed() const { return mEnergyBarShadowSpeed; }
  inline float GetEnergyBarDrainDelay() const { return mEnergyBarDrainDelay; }
  inline bool GetEnergyBarAlwaysResetDelay() const { return mEnergyBarAlwaysResetDelay; }
  inline float GetHudDamagePracticalsGainConstant() const {
    return mHudDamagePracticalsGainConstant;
  }
  inline float GetHudDamagePracticalsGainLinear() const { return mHudDamagePracticalsGainLinear; }
  inline float GetHudDamagePracticalsInitConstant() const {
    return mHudDamagePracticalsInitConstant;
  }
  inline float GetHudDamagePracticalsInitLinear() const { return mHudDamagePracticalsInitLinear; }
  inline float GetHudDamageLightSpotAngle() const { return mHudDamageLightSpotAngle; }
  inline float GetDamageLightAngleC() const { return mDamageLightAngleC; }
  inline float GetDamageLightAngleL() const { return mDamageLightAngleL; }
  inline float GetDamageLightAngleQ() const { return mDamageLightAngleQ; }
  inline const CVector3f& GetDamageLightPreTranslate() const { return mDamageLightPreTranslate; }
  inline const CVector3f& GetDamageLightCenterTranslate() const {
    return mDamageLightCenterTranslate;
  }
  inline float GetDamageLightXfXAngle() const { return mDamageLightXfXAngle; }
  inline float GetDamageLightXfZAngle() const { return mDamageLightXfZAngle; }
  inline float GetHudDecoShakeTranslateVelConstant() const {
    return mHudDecoShakeTranslateVelConstant;
  }
  inline float GetHudDecoShakeTranslateVelLinear() const { return mHudDecoShakeTranslateVelLinear; }
  inline const float& GetMaxDecoDamageShakeTranslate() const {
    return mMaxDecoDamageShakeTranslate;
  }
  inline float GetDecoDamageShakeDeceleration() const { return mDecoDamageShakeDeceleration; }
  inline float GetDecoShakeGainConstant() const { return mDecoShakeGainConstant; }
  inline float GetDecoShakeGainLinear() const { return mDecoShakeGainLinear; }
  inline float GetDecoShakeInitConstant() const { return mDecoShakeInitConstant; }
  inline float GetDecoShakeInitLinear() const { return mDecoShakeInitLinear; }
  inline const float& GetMaxDecoDamageShakeRotate() const { return mMaxDecoDamageShakeRotate; }
  inline int GetHudCamFovTweak() const { return mHudCamFovTweak; }
  inline int GetHudCamYTweak() const { return mHudCamYTweak; }
  inline int GetHudCamZTweak() const { return mHudCamZTweak; }
  inline float GetVisorBeamMenuDecorFadeTime() const { return mVisorBeamMenuDecorFadeTime; }
  inline float GetBeamVisorMenuAnimTime() const { return mBeamVisorMenuAnimTime; }
  inline float GetVisorBeamMenuItemActiveScale() const { return mVisorBeamMenuItemActiveScale; }
  inline float GetVisorBeamMenuItemInactiveScale() const { return mVisorBeamMenuItemInactiveScale; }
  inline float GetVisorBeamMenuItemTranslate() const { return mVisorBeamMenuItemTranslate; }
  inline float GetThreatRange() const { return mThreatRange; }
  inline const float& GetRadarScopeCoordRadius() const { return mRadarScopeCoordRadius; }
  inline const float& GetRadarPlayerPaintRadius() const { return mRadarPlayerPaintRadius; }
  inline const float& GetRadarEnemyPaintRadius() const { return mRadarEnemyPaintRadius; }
  inline float GetMissileArrowVisTime() const { return mMissileArrowVisTime; }
  inline int GetHudVisMode() const { return mHudVisMode; }
  inline int GetHelmetVisMode() const { return mHelmetVisMode; }
  inline int GetEnableAutoMapper() const { return mEnableAutoMapper; }
  inline int GetEnableTargetingManager() const { return mEnableTargetingManager; }
  inline int GetEnablePlayerVisor() const { return mEnablePlayerVisor; }
  inline float GetThreatWarningFraction() const { return mThreatWarningFraction; }
  inline float GetMissileWarningFraction() const { return mMissileWarningFraction; }
  inline float GetFreeLookFadeTime() const { return mFreeLookFadeTime; }
  inline float GetFreeLookSfxPitchScale() const { return mFreeLookSfxPitchScale; }
  inline bool GetNoAbsoluteFreeLookSfxPitch() const { return mNoAbsoluteFreeLookSfxPitch; }
  inline float GetFaceReflectionOrthoWidth() const { return mFaceReflectionOrthoWidth; }
  inline float GetFaceReflectionOrthoHeight() const { return mFaceReflectionOrthoHeight; }
  inline float GetFaceReflectionDistance() const { return mFaceReflectionDistance; }
  inline float GetFaceReflectionHeight() const { return mFaceReflectionHeight; }
  inline float GetFaceReflectionAspect() const { return mFaceReflectionAspect; }
  inline float GetFaceReflectionLookSpeedScale() const { return x154_; } // guess
  inline float GetMissileWarningPulseTime() const { return mMissileWarningPulseTime; }
  inline float GetExplosionLightFalloffMultConstant() const {
    return mExplosionLightFalloffMultConstant;
  }
  inline float GetExplosionLightFalloffMultLinear() const {
    return mExplosionLightFalloffMultLinear;
  }
  inline float GetExplosionLightFalloffMultQuadratic() const {
    return mExplosionLightFalloffMultQuadratic;
  }
  inline float GetHudDamagePeakFactor() const { return mHudDamagePeakFactor; }
  inline float GetHudDamageFilterGainConstant() const { return mHudDamageFilterGainConstant; }
  inline float GetHudDamageFilterGainLinear() const { return mHudDamageFilterGainLinear; }
  inline float GetHudDamageFilterInitConstant() const { return mHudDamageFilterInitConstant; }
  inline float GetHudDamageFilterInitLinear() const { return mHudDamageFilterInitLinear; }
  inline float GetEnergyDrainModPeriod() const { return mEnergyDrainModPeriod; }
  inline bool GetEnergyDrainSinusoidalPulse() const { return mEnergyDrainSinusoidalPulse; }
  inline bool GetEnergyDrainFilterAdditive() const { return mEnergyDrainFilterAdditive; }
  inline float GetHudDamagePulseDuration() const { return mHudDamagePulseDuration; }
  inline float GetHudDamageColorGain() const { return mHudDamageColorGain; }
  // For the ball, like the four before.
  inline float GetX1f8() const { return x1f8_; }
  inline float GetX1fc() const { return x1fc_; }
  inline float GetX200() const { return x200_; }
  inline float GetX204() const { return x204_; }
  inline const float& GetX208() const { return x208_; }
  inline float GetHudDecoShakeTranslateGain() const { return mHudDecoShakeTranslateGain; }
  inline float GetHudLagOffsetScale() const { return mHudLagOffsetScale; }
  inline float GetXrayBlurScaleLinear() const { return mXrayBlurScaleLinear; }
  inline float GetXrayBlurScaleQuadratic() const { return mXrayBlurScaleQuadratic; }
  inline float GetScanSidesAngle() const { return mScanSidesAngle; }
  inline float GetScanSidesXScale() const { return mScanSidesXScale; }
  inline float GetScanSidesPositionEnd() const { return mScanSidesPositionEnd; }
  inline const float& GetScanSidesDuration() const { return mScanSidesDuration; }
  inline const float& GetScanSidesStartTime() const { return mScanSidesStartTime; }
  inline const float& GetScanSidesEndTime() const { return mScanSidesEndTime; }
  inline float GetScanDataDotRadius() const { return mScanDataDotRadius; }
  inline const CObjectId& GetScanDataDotTexture() const { return mScanDataDotTexture; }
  inline const float& GetScanDataDotPosRandMagnitude() const { return mScanDataDotPosRandMag; }
  inline float GetScanDataDotSeekDurationMin() const { return mScanDataDotSeekDurationMin; }
  inline float GetScanDataDotSeekDurationMax() const { return mScanDataDotSeekDurationMax; }
  inline float GetScanDataDotHoldDurationMin() const { return mScanDataDotHoldDurationMin; }
  inline float GetScanDataDotHoldDurationMax() const { return mScanDataDotHoldDurationMax; }
  inline float GetScanAppearanceDuration() const { return mScanAppearanceDuration; }
  inline float GetScanPaneFlashFactor() const { return mScanPaneFlashFactor; }
  inline float GetScanPaneFadeInTime() const { return mScanPaneFadeInTime; }
  inline float GetScanPaneFadeOutTime() const { return mScanPaneFadeOutTime; }
  inline float GetBallViewportYReduction() const { return mBallViewportYReduction; }
  inline float GetScanWindowIdleWidth() const { return mScanWindowIdleW; }
  inline float GetScanWindowIdleHeight() const { return mScanWindowIdleH; }
  inline float GetScanWindowActiveWidth() const { return mScanWindowActiveW; }
  inline float GetScanWindowActiveHeight() const { return mScanWindowActiveH; }
  inline float GetScanWindowMagnification() const { return mScanWindowMagnification; }
  inline float GetScanWindowScanningAspect() const { return mScanWindowScanningAspect; }
  inline float GetScanSidesPositionStart() const { return mScanSidesPositionStart; }
  inline bool GetShowAutomapperInMorphball() const { return mShowAutomapperInMorphball; }
  inline bool GetLatchArticleText() const { return mLatchArticleText; }
  inline float GetWorldTransManagerCharsPerSfx() const { return mWtMgrCharsPerSfx; }
  inline float GetXRayFogNearZ() const { return mXrayFogNearZ; }
  inline float GetXRayFogFarZ() const { return mXrayFogFarZ; }
  inline const CColor4f& GetXRayFogColor() const { return mXrayFogColor; }
  inline float GetThermalVisorLevel() const { return mThermalVisorLevel; }
  inline const CColor4f& GetThermalVisorColor() const { return mThermalVisorColor; }
  inline const CColor4f& GetCombatVisorHudLightAdd() const { return mCombatVisorHudLightAdd; }
  inline const CColor4f& GetXRayVisorHudLightAdd() const { return mXRayVisorHudLightAdd; }
  inline const CColor4f& GetScanVisorHudLightAdd() const { return mScanVisorHudLightAdd; }
  inline const CColor4f& GetThermalVisorHudLightAdd() const { return mThermalVisorHudLightAdd; }
  inline const CColor4f& GetCombatVisorHudLightMultiply() const {
    return mCombatVisorHudLightMultiply;
  }
  inline const CColor4f& GetXRayVisorHudLightMultiply() const { return mXRayVisorHudLightMultiply; }
  inline const CColor4f& GetScanVisorHudLightMultiply() const { return mScanVisorHudLightMultiply; }
  inline const CColor4f& GetThermalVisorHudLightMultiply() const {
    return mThermalVisorHudLightMultiply;
  }
  inline const CColor4f& GetHudReflectivityLightColor() const { return mHudReflectivityLightColor; }
  inline float GetHudLightAttMulConstant() const { return mHudLightAttMulConstant; }
  inline float GetHudLightAttMulLinear() const { return mHudLightAttMulLinear; }
  inline float GetHudLightAttMulQuadratic() const { return mHudLightAttMulQuadratic; }
  inline const float& GetScanSpeed(int speed) const { return mScanSpeeds[speed]; }
  inline const rstl::string& GetCreditsTable() const { return mCreditsTable; }
  inline const rstl::string& GetCreditsFont() const { return mCreditsFont; }
  inline const rstl::string& GetJapaneseCreditsFont() const { return mJapaneseCreditsFont; }
  inline const CColor4f& GetCreditsTextFontColor() const { return mCreditsTextFontColor; }
  inline const CColor4f& GetCreditsTextBorderColor() const { return mCreditsTextBorderColor; }
  inline const float& GetCredits_x308() const { return x410_; }
  inline const float& GetCredits_x30c() const { return x414_; }
  inline const float& GetCredits_x310() const { return x418_; }
  inline const rstl::string& GetCompletionScreenTable() const { return x420_; }
  inline const rstl::string& GetCompletionScreenTitleFont() const { return x438_; }
  inline const rstl::string& GetCompletionScreenBodyFont() const { return x450_; }
  inline const CColor4f& GetCompletionTitleOutlineColor() const { return mCompletionTitleOutlineColor; }
  inline int GetCompletionTitleOutlineSize() const { return x488_; }
  inline int GetScanLineHeight() const { return mScanLineHeight; }
  inline int GetScanLineGap() const { return mScanLineGap; }
  inline int GetHandheldScanLineHeight() const { return mHandheldScanLineHeight; }
  inline int GetHandheldScanLineGap() const { return mHandheldScanLineGap; }
  inline const float& GetCompletionScreenPulseTime() const { return x4cc_; }
  inline float GetX4e8() const { return x4e8_; }
  // Of the text on a billboard; the names are guesses.
  inline const rstl::string& GetBillboardFont() const { return x510_; }
  inline float GetBillboardTextScale() const { return x528_; }
  inline const CColor4f& GetBillboardFontColor() const { return x52c_; }
  inline const CColor4f& GetBillboardOutlineColor() const { return x53c_; }
  inline int GetBillboardOutlineSize() const { return x54c_; }
  inline const float& GetCompletionScreenTextDelay() const { return x4d4_; }

  bool x8_;
  float mMapAlphaInterp;
  float mPauseBlurFactor;
  float mRadarXYRadius;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
  float mRadarZRadius;
  float mRadarZCloseRadius;
  uint x30_;
  float x34_;
  float mEnergyBarFilledSpeed;
  float mEnergyBarShadowSpeed;
  float mEnergyBarDrainDelay;
  bool mEnergyBarAlwaysResetDelay;
  float mHudDamagePracticalsGainConstant;
  float mHudDamagePracticalsGainLinear;
  float mHudDamagePracticalsInitConstant;
  float mHudDamagePracticalsInitLinear;
  float mHudDamageLightSpotAngle;
  float mDamageLightAngleC;
  float mDamageLightAngleL;
  float mDamageLightAngleQ;
  CVector3f mDamageLightPreTranslate;
  CVector3f mDamageLightCenterTranslate;
  float mDamageLightXfXAngle;
  float mDamageLightXfZAngle;
  float mHudDecoShakeTranslateVelConstant;
  float mHudDecoShakeTranslateVelLinear;
  float mMaxDecoDamageShakeTranslate;
  float mDecoDamageShakeDeceleration;
  float mDecoShakeGainConstant;
  float mDecoShakeGainLinear;
  float mDecoShakeInitConstant;
  float mDecoShakeInitLinear;
  float mMaxDecoDamageShakeRotate;
  int mHudCamFovTweak;
  int mHudCamYTweak;
  int mHudCamZTweak;
  float xb8_;
  float xbc_;
  float mVisorBeamMenuDecorFadeTime; // the name comes from its use
  float mBeamVisorMenuAnimTime;
  float mVisorBeamMenuItemActiveScale;
  float mVisorBeamMenuItemInactiveScale;
  float mVisorBeamMenuItemTranslate;
  float xd4_;
  float xd8_;
  float xdc_;
  float xe0_;
  float xe4_;
  float mThreatRange;
  float mRadarScopeCoordRadius;
  float mRadarPlayerPaintRadius;
  float mRadarEnemyPaintRadius;
  float mMissileArrowVisTime;
  int mHudVisMode;
  int mHelmetVisMode;
  int mEnableAutoMapper;
  int x108_;
  int mEnableTargetingManager;
  int mEnablePlayerVisor;
  float mThreatWarningFraction;
  float mMissileWarningFraction;
  float mFreeLookFadeTime;
  float x120_;
  float x124_;
  float x128_;
  float x12c_;
  float mFreeLookSfxPitchScale;
  bool mNoAbsoluteFreeLookSfxPitch;
  float x138_;
  float x13c_;
  float mFaceReflectionOrthoWidth;
  float mFaceReflectionOrthoHeight;
  float mFaceReflectionDistance;
  float mFaceReflectionHeight;
  float mFaceReflectionAspect;
  float x154_;
  rstl::string x158_;
  rstl::string x170_;
  rstl::string x188_;
  rstl::string x1a0_;
  rstl::string x1b8_;
  float mMissileWarningPulseTime;
  float mExplosionLightFalloffMultConstant;
  float mExplosionLightFalloffMultLinear;
  float mExplosionLightFalloffMultQuadratic;
  float x1e0_;
  float mHudDamagePeakFactor;
  float mHudDamageFilterGainConstant;
  float mHudDamageFilterGainLinear;
  float mHudDamageFilterInitConstant;
  float mHudDamageFilterInitLinear;
  float x1f8_;
  float x1fc_;
  float x200_;
  float x204_;
  float x208_;
  float mEnergyDrainModPeriod;
  bool mEnergyDrainSinusoidalPulse;
  bool mEnergyDrainFilterAdditive;
  float mHudDamagePulseDuration;
  float mHudDamageColorGain;
  float mHudDecoShakeTranslateGain;
  float mHudLagOffsetScale;
  float x224_;
  float x228_;
  float x22c_;
  float x230_;
  float x234_;
  float x238_;
  float x23c_;
  float x240_;
  CColor4f x244_;
  float mXrayBlurScaleLinear;
  float mXrayBlurScaleQuadratic;
  float x25c_;
  float mScanSidesAngle;
  float mScanSidesXScale;
  float mScanSidesPositionEnd;
  float x26c_;
  float mScanSidesDuration;
  float mScanSidesStartTime;
  float mScanSidesEndTime;
  float mScanDataDotRadius;
  float x280_;
  float x284_;
  float mScanDataDotPosRandMag;
  float mScanDataDotSeekDurationMin;
  float mScanDataDotSeekDurationMax;
  float mScanDataDotHoldDurationMin;
  float mScanDataDotHoldDurationMax;
  float mScanAppearanceDuration;
  float mScanPaneFlashFactor;
  float mScanPaneFadeInTime;
  float mScanPaneFadeOutTime;
  float mBallViewportYReduction;
  float mScanWindowIdleW;
  float mScanWindowIdleH;
  float mScanWindowActiveW;
  float mScanWindowActiveH;
  float mScanWindowMagnification;
  float mScanWindowScanningAspect;
  float mScanSidesPositionStart;
  bool mShowAutomapperInMorphball;
  bool mLatchArticleText;
  float mWtMgrCharsPerSfx;
  float mXrayFogNearZ;
  float mXrayFogFarZ;
  CColor4f mXrayFogColor;
  float mThermalVisorLevel;
  CColor4f mThermalVisorColor;
  CColor4f mCombatVisorHudLightAdd;
  CColor4f mXRayVisorHudLightAdd;
  CColor4f mScanVisorHudLightAdd;
  CColor4f mThermalVisorHudLightAdd;
  CColor4f mCombatVisorHudLightMultiply;
  CColor4f mXRayVisorHudLightMultiply;
  CColor4f mScanVisorHudLightMultiply;
  CColor4f mThermalVisorHudLightMultiply;
  CColor4f mHudReflectivityLightColor;
  float mHudLightAttMulConstant;
  float mHudLightAttMulLinear;
  float mHudLightAttMulQuadratic;
  rstl::reserved_vector< float, 2 > mScanSpeeds;
  rstl::string mCreditsTable;
  rstl::string mCreditsFont;
  rstl::string mJapaneseCreditsFont;
  CColor4f mCreditsTextFontColor;
  CColor4f mCreditsTextBorderColor;
  float x410_;
  float x414_;
  float x418_;
  rstl::string x420_;
  rstl::string x438_;
  rstl::string x450_;
  CColor4f mCompletionTitleColor;
  CColor4f mCompletionTitleOutlineColor;
  uint x488_;
  CColor4f mCompletionBodyColor;
  CColor4f mCompletionBodyOutlineColor;
  CColor4f mCompletionUnlockColor;
  CColor4f mCompletionUnlockOutlineColor;
  float x4cc_;
  float x4d0_;
  float x4d4_;
  int mScanLineHeight; // these four names are guesses, in pixels
  int mScanLineGap;
  int mHandheldScanLineHeight;
  int mHandheldScanLineGap;
  float x4e8_;
  CObjectId mScanDataDotTexture;
  CObjectId x4fc_;
  rstl::string x510_;
  float x528_;
  CColor4f x52c_;
  CColor4f x53c_;
  uint x54c_;
};

CHECK_OFFSETOF(CTweakGuiMP1, mDecoShakeGainLinear, 0x9c);
CHECK_OFFSETOF(CTweakGuiMP1, x120_, 0x120);
CHECK_OFFSETOF(CTweakGuiMP1, x208_, 0x208);
CHECK_OFFSETOF(CTweakGuiMP1, mScanDataDotHoldDurationMin, 0x294);
CHECK_OFFSETOF(CTweakGuiMP1, mHudLightAttMulQuadratic, 0x398);
CHECK_OFFSETOF(CTweakGuiMP1, x53c_, 0x53c);
CHECK_OFFSETOF(CTweakGuiMP1, x54c_, 0x54c);
CHECK_SIZEOF(CTweakGuiMP1, 0x550);

extern CTweakGuiMP1* gpTweakGui;

#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "MetroidPrime/Tweaks/ITweakObjectMP1.hpp"
#include "rstl/reserved_vector.hpp"

struct SLdrTwk_GuiColors_MP1Typedef;

class CTweakGuiColorsMP1 : public ITweakObjectMP1, public TOneStatic< CTweakGuiColorsMP1 > {
public:
  struct SPerVisorColors {
    CColor4f mEnergyBarFilled;
    CColor4f mEnergyBarEmpty;
    CColor4f mEnergyBarShadow;
    CColor4f mEnergyTankFilled;
    CColor4f mEnergyTankEmpty;
    CColor4f mEnergyDigitsFont;
    CColor4f mEnergyDigitsOutline;
  };

  struct SColorPair {
    CColor4f x0_;
    CColor4f x10_;
  };

  CTweakGuiColorsMP1(const SLdrTwk_GuiColors_MP1Typedef& from);

  inline const SPerVisorColors& GetVisorColors(int visor) const { return mPerVisorColors[visor]; }
  inline const CColor4f& GetPauseBlurFilterColor() const { return mPauseBlurFilterColor; }
  inline const CColor4f& GetRadarStuffColor() const { return mRadarStuffColor; }
  inline const CColor4f& GetRadarPlayerPaintColor() const { return mRadarPlayerPaintColor; }
  inline const CColor4f& GetRadarEnemyPaintColor() const { return mRadarEnemyPaintColor; }
  inline const CColor4f& GetHudMessageFill() const { return mHudMessageFill; }
  inline const CColor4f& GetHudMessageOutline() const { return mHudMessageOutline; }
  inline const CColor4f& GetHudFrameColor() const { return mHudFrameColor; }
  inline const CColor4f& GetEnergyTanksColor() const { return mEnergyTanksColor; }
  inline const CColor4f& GetMissileIconColorActive() const { return mMissileIconColorActive; }
  inline const CColor4f& GetVisorBeamMenuItemActive() const { return mVisorBeamMenuItemActive; }
  inline const CColor4f& GetVisorBeamMenuItemInactive() const {
    return mVisorBeamMenuColorInactive;
  }
  inline const CColor4f& GetPowerBeamColor() const { return mPowerBeamColor; }
  inline const CColor4f& GetPowerBeamColorAssist1() const { return mPowerBeamColorAssist1; }
  inline const CColor4f& GetPowerBeamColorAssist3() const { return mPowerBeamColorAssist3; }
  inline const CColor4f& GetIceBeamColor() const { return mIceBeamColor; }
  inline const CColor4f& GetWaveBeamColor() const { return mWaveBeamColor; }
  inline const CColor4f& GetWaveBeamColorAssist1() const { return mWaveBeamColorAssist1; }
  inline const CColor4f& GetWaveBeamColorAssist3() const { return mWaveBeamColorAssist3; }
  inline const CColor4f& GetPlasmaBeamColor() const { return mPlasmaBeamColor; }
  inline const CColor4f& GetPlasmaBeamColorAssist1() const { return mPlasmaBeamColorAssist1; }
  inline const CColor4f& GetEnergyBarFilledLowEnergy() const { return mEnergyBarFilledLowEnergy; }
  inline const CColor4f& GetEnergyBarShadowLowEnergy() const { return mEnergyBarShadowLowEnergy; }
  inline const CColor4f& GetEnergyBarEmptyLowEnergy() const { return mEnergyBarEmptyLowEnergy; }
  inline const CColor4f& GetHudDamageLightColor() const { return mHudDamageLightColor; }
  inline const CColor4f& GetVisorMenuTextFont() const { return mVisorMenuTextFont; }
  inline const CColor4f& GetVisorMenuTextOutline() const { return mVisorMenuTextOutline; }
  inline const CColor4f& GetBeamMenuTextFont() const { return mBeamMenuTextFont; }
  inline const CColor4f& GetBeamMenuTextOutline() const { return mBeamMenuTextOutline; }
  inline const CColor4f& GetEnergyWarningFont() const { return mEnergyWarningFont; }
  inline const CColor4f& GetThreatWarningFont() const { return mThreatWarningFont; }
  inline const CColor4f& GetMissileWarningFont() const { return mMissileWarningFont; }
  inline const CColor4f& GetThreatBarFilled() const { return mThreatBarFilled; }
  inline const CColor4f& GetThreatBarShadow() const { return mThreatBarShadow; }
  inline const CColor4f& GetThreatBarEmpty() const { return mThreatBarEmpty; }
  inline const CColor4f& GetMissileBarFilled() const { return mMissileBarFilled; }
  inline const CColor4f& GetMissileBarShadow() const { return mMissileBarShadow; }
  inline const CColor4f& GetMissileBarEmpty() const { return mMissileBarEmpty; }
  inline const CColor4f& GetThreatIconColor() const { return mThreatIconColor; }
  inline const CColor4f& GetTickDecoColor() const { return mTickDecoColor; }
  inline const CColor4f& GetHelmetLightColor() const { return mHelmetLightColor; }
  inline const CColor4f& GetThreatIconSafeColor() const { return mThreatIconSafeColor; }
  inline const CColor4f& GetMissileIconColorInactive() const { return mMissileIconColorInactive; }
  inline const CColor4f& GetMissileIconColorChargedCanAlt() const {
    return mMissileIconColorChargedCanAlt;
  }
  inline const CColor4f& GetMissileIconColorChargedNoAlt() const {
    return mMissileIconColorChargedNoAlt;
  }
  inline const CColor4f& GetMissileIconColorDepleteAlt() const {
    return mMissileIconColorDepleteAlt;
  }
  inline const CColor4f& GetVisorBeamMenuLozColor() const { return mVisorBeamMenuLozColor; }
  inline const CColor4f& GetEnergyWarningOutline() const { return mEnergyWarningOutline; }
  inline const CColor4f& GetThreatWarningOutline() const { return mThreatWarningOutline; }
  inline const CColor4f& GetMissileWarningOutline() const { return mMissileWarningOutline; }
  inline const CColor4f& GetDamageAmbientColor() const { return mDamageAmbientColor; }
  inline const CColor4f& GetScanFrameInactiveColor() const { return mScanFrameInactiveColor; }
  inline const CColor4f& GetScanFrameActiveColor() const { return mScanFrameActiveColor; }
  inline const CColor4f& GetScanFrameImpulseColor() const { return mScanFrameImpulseColor; }
  inline const CColor4f& GetScanVisorHudLightMultiply() const { return mScanVisorHudLightMultiply; }
  inline const CColor4f& GetScanVisorScreenDimColor() const { return mScanVisorScreenDimColor; }
  inline const CColor4f& GetThermalVisorHudLightMultiply() const {
    return mThermalVisorHudLightMultiply;
  }
  inline const CColor4f& GetEnergyDrainFilterColor() const { return mEnergyDrainFilterColor; }
  inline const CColor4f& GetDamageAmbientPulseColor() const { return mDamageAmbientPulseColor; }
  inline const CColor4f& GetEnergyBarFlashColor() const { return mEnergyBarFlashColor; }
  inline const CColor4f& GetXRayEnergyDecoColor() const { return mXrayEnergyDecoColor; }
  inline const CColor4f& GetScanDataDotColor() const { return mScanDataDotColor; }
  inline const CColor4f& GetPowerBombDigitAvailableFont() const {
    return mPowerBombDigitAvailableFont;
  }
  inline const CColor4f& GetPowerBombDigitAvailableOutline() const {
    return mPowerBombDigitAvailableOutline;
  }
  inline const CColor4f& GetBallBombFilledColor() const { return mBallBombFilled; }
  inline const CColor4f& GetBallBombEmptyColor() const { return mBallBombEmpty; }
  inline const CColor4f& GetPowerBombIconAvailableColor() const { return mPowerBombIconAvailable; }
  inline const CColor4f& GetBallBombEnergyColor() const { return mBallEnergyDeco; }
  inline const CColor4f& GetBallBombDecoColor() const { return mBallBombDeco; }
  inline const CColor4f& GetPowerBombDigitDelpetedFont() const {
    return mPowerBombDigitDepletedFont;
  }
  inline const CColor4f& GetPowerBombDigitDelpetedOutline() const {
    return mPowerBombDigitDepletedOutline;
  }
  inline const CColor4f& GetPowerBombIconDepletedColor() const { return mPowerBombIconUnavailable; }
  inline const CColor4f& GetScanDisplayImagePaneColor() const { return mScanDisplayImagePaneColor; }
  inline const CColor4f& GetThreatIconWarningColor() const { return mThreatIconWarningColor; }
  inline const CColor4f& GetX3a8() const { return x3a8_; } // for the ball
  // The counter's in the last minute.
  inline const CColor4f& GetX6b8() const { return x6b8_; }
  inline const CColor4f& GetX6c8() const { return x6c8_; }
  inline const CColor4f& GetHudCounterFill() const { return mHudCounterFill; }
  inline const CColor4f& GetHudCounterOutline() const { return mHudCounterOutline; }
  inline const CColor4f& GetScanIconCriticalColor() const { return mScanIconCriticalColor; }
  inline const CColor4f& GetScanIconCriticalDimColor() const { return mScanIconCriticalDimColor; }
  inline const CColor4f& GetScanIconNoncriticalColor() const { return mScanIconNoncriticalColor; }
  inline const CColor4f& GetScanIconNoncriticalDimColor() const {
    return mScanIconNoncriticalDimColor;
  }
  inline const CColor4f& GetScanReticuleColor() const { return mScanReticuleColor; }
  inline const CColor4f& GetThreatDigitsFont() const { return mThreatDigitsFont; }
  inline const CColor4f& GetThreatDigitsOutline() const { return mThreatDigitsOutline; }
  inline const CColor4f& GetMissileDigitsFont() const { return mMissileDigitsFont; }
  inline const CColor4f& GetMissileDigitsOutline() const { return mMissileDigitsOutline; }
  inline const CColor4f& GetThermalDecoColor() const { return mThermalDecoColor; }
  inline const CColor4f& GetThermalOutlinesColor() const { return mThermalOutlinesColor; }
  inline const CColor4f& GetThermalLockColor() const { return mThermalLockColor; }
  inline const CColor4f& GetPauseItemAmberColor() const { return mPauseItemAmber; }
  inline const CColor4f& GetSamusDollPulseColor() const { return x818_; } // the name is a guess
  inline const CColor4f& GetPauseItemBlueColor() const { return mPauseItemBlue; }
  // What can be chosen in the tables on the pause screens. The names come from their use.
  inline const CColor4f& GetPauseOptionActiveColor() const { return x7c8_; }
  inline const CColor4f& GetPauseOptionInactiveColor() const { return x7d8_; }
  inline const CColor4f& GetTableSelectedColor() const { return x7e8_; } // of the menu about saving
  inline const CColor4f& GetTableUnselectedColor() const { return x7f8_; }
  inline const CColor4f& GetPauseItemEquippedColor() const { return x808_; }
  inline const CColor4f& GetArtifactFoundColor() const { return x878_; }
  inline const CColor4f& GetArtifactMissingColor() const { return x888_; }

  CColor4f mPauseBlurFilterColor;
  CColor4f mRadarStuffColor;
  CColor4f mRadarPlayerPaintColor;
  CColor4f mRadarEnemyPaintColor;
  CColor4f mHudMessageFill;
  CColor4f mHudMessageOutline;
  CColor4f mHudFrameColor;
  CColor4f x78_;
  CColor4f mEnergyTanksColor; // the name comes from its use
  CColor4f mMissileIconColorActive;
  CColor4f mVisorBeamMenuItemActive;
  CColor4f mVisorBeamMenuColorInactive;
  // The beams' names come from their use in the menu.
  CColor4f mPowerBeamColor;
  CColor4f mPowerBeamColorAssist1;
  CColor4f mPowerBeamColorAssist3;
  CColor4f mIceBeamColor;
  CColor4f mWaveBeamColor;
  CColor4f mWaveBeamColorAssist1;
  CColor4f mWaveBeamColorAssist3;
  CColor4f mPlasmaBeamColor;
  CColor4f mPlasmaBeamColorAssist1;
  CColor4f mEnergyBarFilledLowEnergy;
  CColor4f mEnergyBarShadowLowEnergy;
  CColor4f mEnergyBarEmptyLowEnergy;
  CColor4f mHudDamageLightColor;
  CColor4f x198_;
  CColor4f x1a8_;
  CColor4f mVisorMenuTextFont;
  CColor4f mVisorMenuTextOutline;
  CColor4f mBeamMenuTextFont;
  CColor4f mBeamMenuTextOutline;
  CColor4f mEnergyWarningFont;
  CColor4f mThreatWarningFont;
  CColor4f mMissileWarningFont;
  CColor4f mThreatBarFilled;
  CColor4f mThreatBarShadow;
  CColor4f mThreatBarEmpty;
  CColor4f mMissileBarFilled;
  CColor4f mMissileBarShadow;
  CColor4f mMissileBarEmpty;
  CColor4f mThreatIconColor;
  CColor4f x298_;
  CColor4f mTickDecoColor;
  CColor4f mHelmetLightColor;
  CColor4f mThreatIconSafeColor;
  CColor4f mMissileIconColorInactive;
  CColor4f mMissileIconColorChargedCanAlt;
  CColor4f mMissileIconColorChargedNoAlt;
  CColor4f mMissileIconColorDepleteAlt;
  CColor4f x318_;
  CColor4f x328_;
  CColor4f x338_;
  CColor4f mVisorBeamMenuLozColor;
  CColor4f mEnergyWarningOutline;
  CColor4f mThreatWarningOutline;
  CColor4f mMissileWarningOutline;
  CColor4f x388_;
  CColor4f mDamageAmbientColor;
  CColor4f x3a8_;
  CColor4f mScanFrameInactiveColor;
  CColor4f mScanFrameActiveColor;
  CColor4f mScanFrameImpulseColor;
  CColor4f mScanVisorHudLightMultiply;
  CColor4f mScanVisorScreenDimColor;
  CColor4f mThermalVisorHudLightMultiply;
  CColor4f mEnergyDrainFilterColor;
  CColor4f mDamageAmbientPulseColor;
  CColor4f mEnergyBarFlashColor;
  CColor4f x448_;
  CColor4f x458_;
  CColor4f x468_;
  CColor4f x478_;
  CColor4f x488_;
  CColor4f mXrayEnergyDecoColor;
  CColor4f x4a8_;
  CColor4f x4b8_;
  CColor4f x4c8_;
  CColor4f x4d8_;
  CColor4f x4e8_;
  CColor4f x4f8_;
  CColor4f x508_;
  CColor4f x518_;
  CColor4f x528_;
  CColor4f x538_;
  CColor4f x548_;
  CColor4f x558_;
  CColor4f x568_;
  CColor4f mScanDataDotColor;
  CColor4f mPowerBombDigitAvailableFont;
  CColor4f mPowerBombDigitAvailableOutline;
  CColor4f x5a8_;
  CColor4f mBallBombFilled;
  CColor4f mBallBombEmpty;
  CColor4f mPowerBombIconAvailable;
  CColor4f x5e8_;
  CColor4f mBallEnergyDeco;
  CColor4f mBallBombDeco;
  CColor4f mPowerBombDigitDepletedFont;
  CColor4f mPowerBombDigitDepletedOutline;
  CColor4f mPowerBombIconUnavailable;
  CColor4f x648_;
  CColor4f x658_;
  CColor4f mScanDisplayImagePaneColor;
  CColor4f x678_;
  CColor4f mThreatIconWarningColor;
  CColor4f mHudCounterFill;
  CColor4f mHudCounterOutline;
  CColor4f x6b8_;
  CColor4f x6c8_;
  CColor4f mScanIconCriticalColor;
  CColor4f mScanIconCriticalDimColor;
  CColor4f mScanIconNoncriticalColor;
  CColor4f mScanIconNoncriticalDimColor;
  CColor4f mScanReticuleColor;
  CColor4f mThreatDigitsFont;
  CColor4f mThreatDigitsOutline;
  CColor4f mMissileDigitsFont;
  CColor4f mMissileDigitsOutline;
  CColor4f mThermalDecoColor;
  CColor4f mThermalOutlinesColor;
  CColor4f x788_;
  CColor4f mThermalLockColor;
  CColor4f mPauseItemAmber;
  CColor4f mPauseItemBlue;
  CColor4f x7c8_;
  CColor4f x7d8_;
  CColor4f x7e8_;
  CColor4f x7f8_;
  CColor4f x808_;
  CColor4f x818_;
  CColor4f x828_;
  CColor4f x838_;
  CColor4f x848_;
  CColor4f x858_;
  CColor4f x868_;
  CColor4f x878_;
  CColor4f x888_;
  CColor4f x898_;
  CColor4f x8a8_;
  rstl::reserved_vector< SPerVisorColors, 5 > mPerVisorColors;
  rstl::reserved_vector< SColorPair, 5 > xaec_;
};

CHECK_OFFSETOF(CTweakGuiColorsMP1, mEnergyBarEmptyLowEnergy, 0x178);
CHECK_OFFSETOF(CTweakGuiColorsMP1, mMissileIconColorChargedCanAlt, 0x2e8);
CHECK_OFFSETOF(CTweakGuiColorsMP1, x458_, 0x458);
CHECK_OFFSETOF(CTweakGuiColorsMP1, mBallBombEmpty, 0x5c8);
CHECK_OFFSETOF(CTweakGuiColorsMP1, mThreatDigitsOutline, 0x738);
CHECK_OFFSETOF(CTweakGuiColorsMP1, x8a8_, 0x8a8);
CHECK_OFFSETOF(CTweakGuiColorsMP1, xaec_, 0xaec);
CHECK_SIZEOF(CTweakGuiColorsMP1, 0xb90);

extern CTweakGuiColorsMP1* gpTweakGuiColors;

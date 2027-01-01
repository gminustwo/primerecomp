#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"

#include "MetroidPrime/NTypedefToMP1Type.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTwk_GuiColors_MP1Typedef.hpp"

CTweakGuiColorsMP1::CTweakGuiColorsMP1(const SLdrTwk_GuiColors_MP1Typedef& from)
: mPauseBlurFilterColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mPauseBlurFilterColor))
, mRadarStuffColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mRadarStuffColor))
, mRadarPlayerPaintColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mRadarPlayerPaintColor))
, mRadarEnemyPaintColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mRadarEnemyPaintColor))
, mHudMessageFill(NTypedefToMP1Type::SLdrColorToColor4f(from.mHudMessageFill))
, mHudMessageOutline(NTypedefToMP1Type::SLdrColorToColor4f(from.mHudMessageOutline))
, mHudFrameColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mTickDecoColor))
, x78_(NTypedefToMP1Type::SLdrColorToColor4f(from.x70_))
, mEnergyTanksColor(NTypedefToMP1Type::SLdrColorToColor4f(from.x80_))
, mMissileIconColorActive(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileIconColorActive))
, mVisorBeamMenuItemActive(NTypedefToMP1Type::SLdrColorToColor4f(from.mVisorBeamMenuItemActive))
, mVisorBeamMenuColorInactive(NTypedefToMP1Type::SLdrColorToColor4f(from.mVisorBeamMenuColorInactive))
, mPowerBeamColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mPowerBeamColor))
, mPowerBeamColorAssist1(NTypedefToMP1Type::SLdrColorToColor4f(from.mPowerBeamColorAssist1))
, mPowerBeamColorAssist3(NTypedefToMP1Type::SLdrColorToColor4f(from.mPowerBeamColorAssist3))
, mIceBeamColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mIceBeamColor))
, mWaveBeamColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mWaveBeamColor))
, mWaveBeamColorAssist1(NTypedefToMP1Type::SLdrColorToColor4f(from.mWaveBeamColorAssist1))
, mWaveBeamColorAssist3(NTypedefToMP1Type::SLdrColorToColor4f(from.mWaveBeamColorAssist3))
, mPlasmaBeamColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mPlasmaBeamColor))
, mPlasmaBeamColorAssist1(NTypedefToMP1Type::SLdrColorToColor4f(from.mPlasmaBeamColorAssist1))
, mEnergyBarFilledLowEnergy(NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarFilledLowEnergy))
, mEnergyBarShadowLowEnergy(NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarShadowLowEnergy))
, mEnergyBarEmptyLowEnergy(NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarEmptyLowEnergy))
, mHudDamageLightColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mHudDamageLightColor))
, x198_(NTypedefToMP1Type::SLdrColorToColor4f(from.x190_))
, x1a8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x1a0_))
, mVisorMenuTextFont(NTypedefToMP1Type::SLdrColorToColor4f(from.mVisorMenuTextFont))
, mVisorMenuTextOutline(NTypedefToMP1Type::SLdrColorToColor4f(from.mVisorMenuTextOutline))
, mBeamMenuTextFont(NTypedefToMP1Type::SLdrColorToColor4f(from.mBeamMenuTextFont))
, mBeamMenuTextOutline(NTypedefToMP1Type::SLdrColorToColor4f(from.mBeamMenuTextOutline))
, mEnergyWarningFont(NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyWarningFont))
, mThreatWarningFont(NTypedefToMP1Type::SLdrColorToColor4f(from.mThreatWarningFont))
, mMissileWarningFont(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileWarningFont))
, mThreatBarFilled(NTypedefToMP1Type::SLdrColorToColor4f(from.mThreatBarFilled))
, mThreatBarShadow(NTypedefToMP1Type::SLdrColorToColor4f(from.mThreatBarShadow))
, mThreatBarEmpty(NTypedefToMP1Type::SLdrColorToColor4f(from.mThreatBarEmpty))
, mMissileBarFilled(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileBarFilled))
, mMissileBarShadow(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileBarShadow))
, mMissileBarEmpty(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileBarEmpty))
, mThreatIconColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mThreatIconColor))
, x298_(NTypedefToMP1Type::SLdrColorToColor4f(from.x290_))
, mTickDecoColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mTickDecoColor))
, mHelmetLightColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mHelmetLightColor))
, mThreatIconSafeColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mThreatIconSafeColor))
, mMissileIconColorInactive(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileIconColorInactive))
, mMissileIconColorChargedCanAlt(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileIconColorChargedCanAlt))
, mMissileIconColorChargedNoAlt(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileIconColorChargedNoAlt))
, mMissileIconColorDepleteAlt(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileIconColorDepleteAlt))
, x318_(NTypedefToMP1Type::SLdrColorToColor4f(from.x310_))
, x328_(NTypedefToMP1Type::SLdrColorToColor4f(from.x320_))
, x338_(NTypedefToMP1Type::SLdrColorToColor4f(from.x330_))
, mVisorBeamMenuLozColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mVisorBeamMenuLozColor))
, mEnergyWarningOutline(NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyWarningOutline))
, mThreatWarningOutline(NTypedefToMP1Type::SLdrColorToColor4f(from.mThreatWarningOutline))
, mMissileWarningOutline(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileWarningOutline))
, x388_(NTypedefToMP1Type::SLdrColorToColor4f(from.x380_))
, mDamageAmbientColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mDamageAmbientColor))
, x3a8_(NTypedefToMP1Type::SLdrColorToColor4f(from.xad0_))
, mScanFrameInactiveColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mScanFrameInactiveColor))
, mScanFrameActiveColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mScanFrameActiveColor))
, mScanFrameImpulseColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mScanFrameImpulseColor))
, mScanVisorHudLightMultiply(NTypedefToMP1Type::SLdrColorToColor4f(from.mScanVisorHudLightMultiply))
, mScanVisorScreenDimColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mScanVisorScreenDimColor))
, mThermalVisorHudLightMultiply(NTypedefToMP1Type::SLdrColorToColor4f(from.mThermalVisorHudLightMultiply))
, mEnergyDrainFilterColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyDrainFilterColor))
, mDamageAmbientPulseColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mDamageAmbientPulseColor))
, mEnergyBarFlashColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarFlashColor))
, x448_(NTypedefToMP1Type::SLdrColorToColor4f(from.x430_))
, x458_(NTypedefToMP1Type::SLdrColorToColor4f(from.x440_))
, x468_(NTypedefToMP1Type::SLdrColorToColor4f(from.x450_))
, x478_(NTypedefToMP1Type::SLdrColorToColor4f(from.x460_))
, x488_(NTypedefToMP1Type::SLdrColorToColor4f(from.x470_))
, mXrayEnergyDecoColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mXrayEnergyDecoColor))
, x4a8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x490_))
, x4b8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x4a0_))
, x4c8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x4b0_))
, x4d8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x4c0_))
, x4e8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x4d0_))
, x4f8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x4e0_))
, x508_(NTypedefToMP1Type::SLdrColorToColor4f(from.x4f0_))
, x518_(NTypedefToMP1Type::SLdrColorToColor4f(from.x500_))
, x528_(NTypedefToMP1Type::SLdrColorToColor4f(from.x510_))
, x538_(NTypedefToMP1Type::SLdrColorToColor4f(from.x520_))
, x548_(NTypedefToMP1Type::SLdrColorToColor4f(from.x530_))
, x558_(NTypedefToMP1Type::SLdrColorToColor4f(from.x540_))
, x568_(NTypedefToMP1Type::SLdrColorToColor4f(from.x550_))
, mScanDataDotColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mScanDataDotColor))
, mPowerBombDigitAvailableFont(NTypedefToMP1Type::SLdrColorToColor4f(from.mPowerBombDigitAvailableFont))
, mPowerBombDigitAvailableOutline(NTypedefToMP1Type::SLdrColorToColor4f(from.mPowerBombDigitAvailableOutline))
, x5a8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x590_))
, mBallBombFilled(NTypedefToMP1Type::SLdrColorToColor4f(from.mBallBombFilled))
, mBallBombEmpty(NTypedefToMP1Type::SLdrColorToColor4f(from.mBallBombEmpty))
, mPowerBombIconAvailable(NTypedefToMP1Type::SLdrColorToColor4f(from.mPowerBombIconAvailable))
, x5e8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x5d0_))
, mBallEnergyDeco(NTypedefToMP1Type::SLdrColorToColor4f(from.mBallEnergyDeco))
, mBallBombDeco(NTypedefToMP1Type::SLdrColorToColor4f(from.mBallBombDeco))
, mPowerBombDigitDepletedFont(NTypedefToMP1Type::SLdrColorToColor4f(from.mPowerBombDigitDepletedFont))
, mPowerBombDigitDepletedOutline(NTypedefToMP1Type::SLdrColorToColor4f(from.mPowerBombDigitDepletedOutline))
, mPowerBombIconUnavailable(NTypedefToMP1Type::SLdrColorToColor4f(from.mPowerBombIconUnavailable))
, x648_(NTypedefToMP1Type::SLdrColorToColor4f(from.x630_))
, x658_(NTypedefToMP1Type::SLdrColorToColor4f(from.x640_))
, mScanDisplayImagePaneColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mScanDisplayImagePaneColor))
, x678_(NTypedefToMP1Type::SLdrColorToColor4f(from.x660_))
, mThreatIconWarningColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mThreatIconWarningColor))
, mHudCounterFill(NTypedefToMP1Type::SLdrColorToColor4f(from.mHudCounterFill))
, mHudCounterOutline(NTypedefToMP1Type::SLdrColorToColor4f(from.mHudCounterOutline))
, x6b8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x6a0_))
, x6c8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x6b0_))
, mScanIconCriticalColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mScanIconCriticalColor))
, mScanIconCriticalDimColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mScanIconCriticalDimColor))
, mScanIconNoncriticalColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mScanIconNoncriticalColor))
, mScanIconNoncriticalDimColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mScanIconNoncriticalDimColor))
, mScanReticuleColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mScanReticuleColor))
, mThreatDigitsFont(NTypedefToMP1Type::SLdrColorToColor4f(from.mThreatDigitsFont))
, mThreatDigitsOutline(NTypedefToMP1Type::SLdrColorToColor4f(from.mThreatDigitsOutline))
, mMissileDigitsFont(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileDigitsFont))
, mMissileDigitsOutline(NTypedefToMP1Type::SLdrColorToColor4f(from.mMissileDigitsOutline))
, mThermalDecoColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mThermalDecoColor))
, mThermalOutlinesColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mThermalOutlinesColor))
, x788_(NTypedefToMP1Type::SLdrColorToColor4f(from.x770_))
, mThermalLockColor(NTypedefToMP1Type::SLdrColorToColor4f(from.mThermalLockColor))
, mPauseItemAmber(NTypedefToMP1Type::SLdrColorToColor4f(from.mPauseItemAmber))
, mPauseItemBlue(NTypedefToMP1Type::SLdrColorToColor4f(from.mPauseItemBlue))
, x7c8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x7b0_))
, x7d8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x7c0_))
, x7e8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x7d0_))
, x7f8_(NTypedefToMP1Type::SLdrColorToColor4f(from.x7e0_))
, x808_(NTypedefToMP1Type::SLdrColorToColor4f(from.x7f0_))
, x818_(NTypedefToMP1Type::SLdrColorToColor4f(from.x800_))
, x828_(NTypedefToMP1Type::SLdrColorToColor4f(from.xa40_))
, x838_(NTypedefToMP1Type::SLdrColorToColor4f(from.xa50_))
, x848_(NTypedefToMP1Type::SLdrColorToColor4f(from.xa60_))
, x858_(NTypedefToMP1Type::SLdrColorToColor4f(from.xa70_))
, x868_(NTypedefToMP1Type::SLdrColorToColor4f(from.xa80_))
, x878_(NTypedefToMP1Type::SLdrColorToColor4f(from.xa90_))
, x888_(NTypedefToMP1Type::SLdrColorToColor4f(from.xaa0_))
, x898_(NTypedefToMP1Type::SLdrColorToColor4f(from.xab0_))
, x8a8_(NTypedefToMP1Type::SLdrColorToColor4f(from.xac0_))
, xaec_() {
  mPerVisorColors.push_back(SPerVisorColors{
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarFilled0),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarEmpty0),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarShadow0),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyTankFilled0),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyTankEmpty0),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyDigitsFont0),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyDigitsOutline0)});
  mPerVisorColors.push_back(SPerVisorColors{
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarFilled1),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarEmpty1),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarShadow1),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyTankFilled1),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyTankEmpty1),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyDigitsFont1),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyDigitsOutline1)});
  mPerVisorColors.push_back(SPerVisorColors{
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarFilled2),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarEmpty2),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarShadow2),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyTankFilled2),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyTankEmpty2),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyDigitsFont2),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyDigitsOutline2)});
  mPerVisorColors.push_back(SPerVisorColors{
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarFilled3),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarEmpty3),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarShadow3),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyTankFilled3),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyTankEmpty3),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyDigitsFont3),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyDigitsOutline3)});
  mPerVisorColors.push_back(SPerVisorColors{
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarFilled4),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarEmpty4),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyBarShadow4),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyTankFilled4),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyTankEmpty4),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyDigitsFont4),
      NTypedefToMP1Type::SLdrColorToColor4f(from.mEnergyDigitsOutline4)});
  for (int i = 0; i < 5; ++i) {
    xaec_.push_back(SColorPair{CColor4f(137.0f, 214.0f, 255.0f), CColor4f(61.0f, 154.0f, 189.0f)});
  }
}

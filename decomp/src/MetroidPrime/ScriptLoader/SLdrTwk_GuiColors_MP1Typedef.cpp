// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_GuiColors_MP1Typedef.hpp"

SLdrTwk_GuiColors_MP1Typedef::SLdrTwk_GuiColors_MP1Typedef()
: xae0_(5) {}

SLdrTwk_GuiColors_MP1Typedef::~SLdrTwk_GuiColors_MP1Typedef() {}

void SLdrTwk_GuiColors_MP1Typedef::Load(SLdrTwk_GuiColors_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x95b43266:
      SLdrColor_MP1Typedef::Load(to.mPauseBlurFilterColor, in, context);
      break;
    case 0xfed2dd81:
      SLdrColor_MP1Typedef::Load(to.mRadarStuffColor, in, context);
      break;
    case 0x2a521138:
      SLdrColor_MP1Typedef::Load(to.mRadarPlayerPaintColor, in, context);
      break;
    case 0xeae71623:
      SLdrColor_MP1Typedef::Load(to.mRadarEnemyPaintColor, in, context);
      break;
    case 0x76c5afc3:
      SLdrColor_MP1Typedef::Load(to.mHudMessageFill, in, context);
      break;
    case 0x06492dd7:
      SLdrColor_MP1Typedef::Load(to.mHudMessageOutline, in, context);
      break;
    case 0x3c36cf3b:
      SLdrColor_MP1Typedef::Load(to.mHudFrameColor, in, context);
      break;
    case 0xf7be9ef2:
      SLdrColor_MP1Typedef::Load(to.x70_, in, context);
      break;
    case 0x1f82d540:
      SLdrColor_MP1Typedef::Load(to.x80_, in, context);
      break;
    case 0x944b4587:
      SLdrColor_MP1Typedef::Load(to.mMissileIconColorActive, in, context);
      break;
    case 0x32cead73:
      SLdrColor_MP1Typedef::Load(to.mVisorBeamMenuItemActive, in, context);
      break;
    case 0x3b96c471:
      SLdrColor_MP1Typedef::Load(to.mVisorBeamMenuColorInactive, in, context);
      break;
    case 0x2584a7df:
      SLdrColor_MP1Typedef::Load(to.mPowerBeamColor, in, context);
      break;
    case 0x5f5f168b:
      SLdrColor_MP1Typedef::Load(to.mPowerBeamColorAssist1, in, context);
      break;
    case 0x1e111358:
      SLdrColor_MP1Typedef::Load(to.mPowerBeamColorAssist3, in, context);
      break;
    case 0xe8df071a:
      SLdrColor_MP1Typedef::Load(to.mIceBeamColor, in, context);
      break;
    case 0x735a17b9:
      SLdrColor_MP1Typedef::Load(to.mWaveBeamColor, in, context);
      break;
    case 0xa671d348:
      SLdrColor_MP1Typedef::Load(to.mWaveBeamColorAssist1, in, context);
      break;
    case 0x44e2ba8c:
      SLdrColor_MP1Typedef::Load(to.mWaveBeamColorAssist3, in, context);
      break;
    case 0xb7b9cfbc:
      SLdrColor_MP1Typedef::Load(to.mPlasmaBeamColor, in, context);
      break;
    case 0x6461f44b:
      SLdrColor_MP1Typedef::Load(to.mPlasmaBeamColorAssist1, in, context);
      break;
    case 0x4d4da578:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarFilledLowEnergy, in, context);
      break;
    case 0x63aebefc:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarShadowLowEnergy, in, context);
      break;
    case 0xf07b274e:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarEmptyLowEnergy, in, context);
      break;
    case 0xcf800ca4:
      SLdrColor_MP1Typedef::Load(to.mHudDamageLightColor, in, context);
      break;
    case 0xe336712c:
      SLdrColor_MP1Typedef::Load(to.x190_, in, context);
      break;
    case 0x41c55ffe:
      SLdrColor_MP1Typedef::Load(to.x1a0_, in, context);
      break;
    case 0xa7c5a236:
      SLdrColor_MP1Typedef::Load(to.mVisorMenuTextFont, in, context);
      break;
    case 0xa5662aac:
      SLdrColor_MP1Typedef::Load(to.mVisorMenuTextOutline, in, context);
      break;
    case 0x3ed686de:
      SLdrColor_MP1Typedef::Load(to.mBeamMenuTextFont, in, context);
      break;
    case 0x4b4d311a:
      SLdrColor_MP1Typedef::Load(to.mBeamMenuTextOutline, in, context);
      break;
    case 0x41cc1e05:
      SLdrColor_MP1Typedef::Load(to.mEnergyWarningFont, in, context);
      break;
    case 0x75fd16c9:
      SLdrColor_MP1Typedef::Load(to.mThreatWarningFont, in, context);
      break;
    case 0x1d87ade4:
      SLdrColor_MP1Typedef::Load(to.mMissileWarningFont, in, context);
      break;
    case 0xef408784:
      SLdrColor_MP1Typedef::Load(to.mThreatBarFilled, in, context);
      break;
    case 0xd43e2314:
      SLdrColor_MP1Typedef::Load(to.mThreatBarShadow, in, context);
      break;
    case 0x14bb5c8f:
      SLdrColor_MP1Typedef::Load(to.mThreatBarEmpty, in, context);
      break;
    case 0xdfdd063b:
      SLdrColor_MP1Typedef::Load(to.mMissileBarFilled, in, context);
      break;
    case 0x57a9225a:
      SLdrColor_MP1Typedef::Load(to.mMissileBarShadow, in, context);
      break;
    case 0x0ce77e74:
      SLdrColor_MP1Typedef::Load(to.mMissileBarEmpty, in, context);
      break;
    case 0x348cb7e9:
      SLdrColor_MP1Typedef::Load(to.mThreatIconColor, in, context);
      break;
    case 0xc968b128:
      SLdrColor_MP1Typedef::Load(to.x290_, in, context);
      break;
    case 0xf8225b58:
      SLdrColor_MP1Typedef::Load(to.mTickDecoColor, in, context);
      break;
    case 0x9de1c09b:
      SLdrColor_MP1Typedef::Load(to.mHelmetLightColor, in, context);
      break;
    case 0x31d8f2eb:
      SLdrColor_MP1Typedef::Load(to.mThreatIconSafeColor, in, context);
      break;
    case 0x1f46ae98:
      SLdrColor_MP1Typedef::Load(to.mMissileIconColorInactive, in, context);
      break;
    case 0x9f3e3e2c:
      SLdrColor_MP1Typedef::Load(to.mMissileIconColorChargedCanAlt, in, context);
      break;
    case 0x41bfb1a3:
      SLdrColor_MP1Typedef::Load(to.mMissileIconColorChargedNoAlt, in, context);
      break;
    case 0xc8d9d405:
      SLdrColor_MP1Typedef::Load(to.mMissileIconColorDepleteAlt, in, context);
      break;
    case 0x6d24f217:
      SLdrColor_MP1Typedef::Load(to.x310_, in, context);
      break;
    case 0x39af4ef8:
      SLdrColor_MP1Typedef::Load(to.x320_, in, context);
      break;
    case 0x2a576769:
      SLdrColor_MP1Typedef::Load(to.x330_, in, context);
      break;
    case 0x69848b6b:
      SLdrColor_MP1Typedef::Load(to.mVisorBeamMenuLozColor, in, context);
      break;
    case 0xde1db95b:
      SLdrColor_MP1Typedef::Load(to.mEnergyWarningOutline, in, context);
      break;
    case 0x74031b98:
      SLdrColor_MP1Typedef::Load(to.mThreatWarningOutline, in, context);
      break;
    case 0xd160694b:
      SLdrColor_MP1Typedef::Load(to.mMissileWarningOutline, in, context);
      break;
    case 0xbfb2d432:
      SLdrColor_MP1Typedef::Load(to.x380_, in, context);
      break;
    case 0x10d072de:
      SLdrColor_MP1Typedef::Load(to.mDamageAmbientColor, in, context);
      break;
    case 0xea2f8cee:
      SLdrColor_MP1Typedef::Load(to.mScanFrameInactiveColor, in, context);
      break;
    case 0x4543c4ac:
      SLdrColor_MP1Typedef::Load(to.mScanFrameActiveColor, in, context);
      break;
    case 0x47b1326c:
      SLdrColor_MP1Typedef::Load(to.mScanFrameImpulseColor, in, context);
      break;
    case 0xfca027ac:
      SLdrColor_MP1Typedef::Load(to.mScanVisorHudLightMultiply, in, context);
      break;
    case 0x884b7057:
      SLdrColor_MP1Typedef::Load(to.mScanVisorScreenDimColor, in, context);
      break;
    case 0xfa51b766:
      SLdrColor_MP1Typedef::Load(to.mThermalVisorHudLightMultiply, in, context);
      break;
    case 0x923ec325:
      SLdrColor_MP1Typedef::Load(to.mEnergyDrainFilterColor, in, context);
      break;
    case 0xc62ab323:
      SLdrColor_MP1Typedef::Load(to.mDamageAmbientPulseColor, in, context);
      break;
    case 0x848980b2:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarFlashColor, in, context);
      break;
    case 0x54165ab8:
      SLdrColor_MP1Typedef::Load(to.x430_, in, context);
      break;
    case 0xb0e0816e:
      SLdrColor_MP1Typedef::Load(to.x440_, in, context);
      break;
    case 0x653b5c62:
      SLdrColor_MP1Typedef::Load(to.x450_, in, context);
      break;
    case 0x021a6eef:
      SLdrColor_MP1Typedef::Load(to.x460_, in, context);
      break;
    case 0xb85189c3:
      SLdrColor_MP1Typedef::Load(to.x470_, in, context);
      break;
    case 0x6c95bd17:
      SLdrColor_MP1Typedef::Load(to.mXrayEnergyDecoColor, in, context);
      break;
    case 0x7031fee3:
      SLdrColor_MP1Typedef::Load(to.x490_, in, context);
      break;
    case 0x32e8dedf:
      SLdrColor_MP1Typedef::Load(to.x4a0_, in, context);
      break;
    case 0x14606b61:
      SLdrColor_MP1Typedef::Load(to.x4b0_, in, context);
      break;
    case 0x67812d83:
      SLdrColor_MP1Typedef::Load(to.x4c0_, in, context);
      break;
    case 0x1a7a4bae:
      SLdrColor_MP1Typedef::Load(to.x4d0_, in, context);
      break;
    case 0xd901221e:
      SLdrColor_MP1Typedef::Load(to.x4e0_, in, context);
      break;
    case 0x6ef23417:
      SLdrColor_MP1Typedef::Load(to.x4f0_, in, context);
      break;
    case 0xf459a18a:
      SLdrColor_MP1Typedef::Load(to.x500_, in, context);
      break;
    case 0xa9f73fca:
      SLdrColor_MP1Typedef::Load(to.x510_, in, context);
      break;
    case 0xc3549d51:
      SLdrColor_MP1Typedef::Load(to.x520_, in, context);
      break;
    case 0x4ffc2b58:
      SLdrColor_MP1Typedef::Load(to.x530_, in, context);
      break;
    case 0xa2a6468d:
      SLdrColor_MP1Typedef::Load(to.x540_, in, context);
      break;
    case 0xac29d084:
      SLdrColor_MP1Typedef::Load(to.x550_, in, context);
      break;
    case 0xc613690a:
      SLdrColor_MP1Typedef::Load(to.mScanDataDotColor, in, context);
      break;
    case 0xf0c398e4:
      SLdrColor_MP1Typedef::Load(to.mPowerBombDigitAvailableFont, in, context);
      break;
    case 0x4b4b160a:
      SLdrColor_MP1Typedef::Load(to.mPowerBombDigitAvailableOutline, in, context);
      break;
    case 0xfd76fbb9:
      SLdrColor_MP1Typedef::Load(to.x590_, in, context);
      break;
    case 0xd91f49f5:
      SLdrColor_MP1Typedef::Load(to.mBallBombFilled, in, context);
      break;
    case 0x59cb2aec:
      SLdrColor_MP1Typedef::Load(to.mBallBombEmpty, in, context);
      break;
    case 0xc13687a1:
      SLdrColor_MP1Typedef::Load(to.mPowerBombIconAvailable, in, context);
      break;
    case 0xfe607d40:
      SLdrColor_MP1Typedef::Load(to.x5d0_, in, context);
      break;
    case 0x0edc5e36:
      SLdrColor_MP1Typedef::Load(to.mBallEnergyDeco, in, context);
      break;
    case 0xff36be3d:
      SLdrColor_MP1Typedef::Load(to.mBallBombDeco, in, context);
      break;
    case 0x72b17aaf:
      SLdrColor_MP1Typedef::Load(to.mPowerBombDigitDepletedFont, in, context);
      break;
    case 0x6c932f24:
      SLdrColor_MP1Typedef::Load(to.mPowerBombDigitDepletedOutline, in, context);
      break;
    case 0x64149a4f:
      SLdrColor_MP1Typedef::Load(to.mPowerBombIconUnavailable, in, context);
      break;
    case 0xbfc4ced3:
      SLdrColor_MP1Typedef::Load(to.x630_, in, context);
      break;
    case 0x6ce29755:
      SLdrColor_MP1Typedef::Load(to.x640_, in, context);
      break;
    case 0xdbdfb923:
      SLdrColor_MP1Typedef::Load(to.mScanDisplayImagePaneColor, in, context);
      break;
    case 0x0cdb6356:
      SLdrColor_MP1Typedef::Load(to.x660_, in, context);
      break;
    case 0xa8ec51ce:
      SLdrColor_MP1Typedef::Load(to.mThreatIconWarningColor, in, context);
      break;
    case 0xc6d7c391:
      SLdrColor_MP1Typedef::Load(to.mHudCounterFill, in, context);
      break;
    case 0x35176f82:
      SLdrColor_MP1Typedef::Load(to.mHudCounterOutline, in, context);
      break;
    case 0x9b3b2ab1:
      SLdrColor_MP1Typedef::Load(to.x6a0_, in, context);
      break;
    case 0x94980601:
      SLdrColor_MP1Typedef::Load(to.x6b0_, in, context);
      break;
    case 0x6c92f2f2:
      SLdrColor_MP1Typedef::Load(to.mScanIconCriticalColor, in, context);
      break;
    case 0x1d7d336e:
      SLdrColor_MP1Typedef::Load(to.mScanIconCriticalDimColor, in, context);
      break;
    case 0xb1d74727:
      SLdrColor_MP1Typedef::Load(to.mScanIconNoncriticalColor, in, context);
      break;
    case 0x568ba34a:
      SLdrColor_MP1Typedef::Load(to.mScanIconNoncriticalDimColor, in, context);
      break;
    case 0x9b4b5c3c:
      SLdrColor_MP1Typedef::Load(to.mScanReticuleColor, in, context);
      break;
    case 0x678b3604:
      SLdrColor_MP1Typedef::Load(to.mThreatDigitsFont, in, context);
      break;
    case 0x9ef0a2a9:
      SLdrColor_MP1Typedef::Load(to.mThreatDigitsOutline, in, context);
      break;
    case 0xf695cb92:
      SLdrColor_MP1Typedef::Load(to.mMissileDigitsFont, in, context);
      break;
    case 0xfa90996a:
      SLdrColor_MP1Typedef::Load(to.mMissileDigitsOutline, in, context);
      break;
    case 0xef766241:
      SLdrColor_MP1Typedef::Load(to.mThermalDecoColor, in, context);
      break;
    case 0xaf53ff60:
      SLdrColor_MP1Typedef::Load(to.mThermalOutlinesColor, in, context);
      break;
    case 0x4d93520d:
      SLdrColor_MP1Typedef::Load(to.x770_, in, context);
      break;
    case 0x6d2cdc62:
      SLdrColor_MP1Typedef::Load(to.mThermalLockColor, in, context);
      break;
    case 0xcfc979b7:
      SLdrColor_MP1Typedef::Load(to.mPauseItemAmber, in, context);
      break;
    case 0x73cf0f55:
      SLdrColor_MP1Typedef::Load(to.mPauseItemBlue, in, context);
      break;
    case 0x241ff5c6:
      SLdrColor_MP1Typedef::Load(to.x7b0_, in, context);
      break;
    case 0x4e2f829c:
      SLdrColor_MP1Typedef::Load(to.x7c0_, in, context);
      break;
    case 0xf4fe4ff9:
      SLdrColor_MP1Typedef::Load(to.x7d0_, in, context);
      break;
    case 0xae8652e2:
      SLdrColor_MP1Typedef::Load(to.x7e0_, in, context);
      break;
    case 0xd84204fd:
      SLdrColor_MP1Typedef::Load(to.x7f0_, in, context);
      break;
    case 0xf050f246:
      SLdrColor_MP1Typedef::Load(to.x800_, in, context);
      break;
    case 0x5c24ac6d:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarFilled0, in, context);
      break;
    case 0xb0422e41:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarEmpty0, in, context);
      break;
    case 0x6497fb2b:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarShadow0, in, context);
      break;
    case 0x85e57d71:
      SLdrColor_MP1Typedef::Load(to.mEnergyTankFilled0, in, context);
      break;
    case 0x4ba12422:
      SLdrColor_MP1Typedef::Load(to.mEnergyTankEmpty0, in, context);
      break;
    case 0x13bd5b9a:
      SLdrColor_MP1Typedef::Load(to.mEnergyDigitsFont0, in, context);
      break;
    case 0xbd272034:
      SLdrColor_MP1Typedef::Load(to.mEnergyDigitsOutline0, in, context);
      break;
    case 0x09cb98ba:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarFilled1, in, context);
      break;
    case 0x1e1515d8:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarEmpty1, in, context);
      break;
    case 0x04ecd73a:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarShadow1, in, context);
      break;
    case 0xeeac6b55:
      SLdrColor_MP1Typedef::Load(to.mEnergyTankFilled1, in, context);
      break;
    case 0x521eae8b:
      SLdrColor_MP1Typedef::Load(to.mEnergyTankEmpty1, in, context);
      break;
    case 0xf549941a:
      SLdrColor_MP1Typedef::Load(to.mEnergyDigitsFont1, in, context);
      break;
    case 0x864aff4c:
      SLdrColor_MP1Typedef::Load(to.mEnergyDigitsOutline1, in, context);
      break;
    case 0xa70fcfca:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarFilled2, in, context);
      break;
    case 0xd1794969:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarEmpty2, in, context);
      break;
    case 0x47110484:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarShadow2, in, context);
      break;
    case 0x8b4fde55:
      SLdrColor_MP1Typedef::Load(to.mEnergyTankFilled2, in, context);
      break;
    case 0xde55bdf0:
      SLdrColor_MP1Typedef::Load(to.mEnergyTankEmpty2, in, context);
      break;
    case 0xee6bb814:
      SLdrColor_MP1Typedef::Load(to.mEnergyDigitsFont2, in, context);
      break;
    case 0x02453428:
      SLdrColor_MP1Typedef::Load(to.mEnergyDigitsOutline2, in, context);
      break;
    case 0x8492ce09:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarFilled3, in, context);
      break;
    case 0x3a9c076b:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarEmpty3, in, context);
      break;
    case 0xd2da638b:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarShadow3, in, context);
      break;
    case 0x52edcb97:
      SLdrColor_MP1Typedef::Load(to.mEnergyTankFilled3, in, context);
      break;
    case 0x05dcdc86:
      SLdrColor_MP1Typedef::Load(to.mEnergyTankEmpty3, in, context);
      break;
    case 0x6aac4639:
      SLdrColor_MP1Typedef::Load(to.mEnergyDigitsFont3, in, context);
      break;
    case 0x4debeab7:
      SLdrColor_MP1Typedef::Load(to.mEnergyDigitsOutline3, in, context);
      break;
    case 0xe4f71f52:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarFilled4, in, context);
      break;
    case 0x4ae4b581:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarEmpty4, in, context);
      break;
    case 0xf692059e:
      SLdrColor_MP1Typedef::Load(to.mEnergyBarShadow4, in, context);
      break;
    case 0x006a57f8:
      SLdrColor_MP1Typedef::Load(to.mEnergyTankFilled4, in, context);
      break;
    case 0x0bef4ba7:
      SLdrColor_MP1Typedef::Load(to.mEnergyTankEmpty4, in, context);
      break;
    case 0x52d7332d:
      SLdrColor_MP1Typedef::Load(to.mEnergyDigitsFont4, in, context);
      break;
    case 0x914db12f:
      SLdrColor_MP1Typedef::Load(to.mEnergyDigitsOutline4, in, context);
      break;
    case 0xd1ef871e:
      SLdrColor_MP1Typedef::Load(to.xa40_, in, context);
      break;
    case 0x5bbb8021:
      SLdrColor_MP1Typedef::Load(to.xa50_, in, context);
      break;
    case 0xa10d55c0:
      SLdrColor_MP1Typedef::Load(to.xa60_, in, context);
      break;
    case 0xbdb20278:
      SLdrColor_MP1Typedef::Load(to.xa70_, in, context);
      break;
    case 0x1a077fd8:
      SLdrColor_MP1Typedef::Load(to.xa80_, in, context);
      break;
    case 0xf93de693:
      SLdrColor_MP1Typedef::Load(to.xa90_, in, context);
      break;
    case 0x9d83af01:
      SLdrColor_MP1Typedef::Load(to.xaa0_, in, context);
      break;
    case 0xd8dd1aa6:
      SLdrColor_MP1Typedef::Load(to.xab0_, in, context);
      break;
    case 0x4747e63d:
      SLdrColor_MP1Typedef::Load(to.xac0_, in, context);
      break;
    case 0xcd2633a6:
      SLdrColor_MP1Typedef::Load(to.xad0_, in, context);
      break;
    case 0xd1199ed5:
      to.xae0_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_GuiColors_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x95b43266:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfed2dd81:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2a521138:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xeae71623:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x76c5afc3:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x06492dd7:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3c36cf3b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf7be9ef2:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1f82d540:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x944b4587:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x32cead73:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3b96c471:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2584a7df:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5f5f168b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1e111358:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe8df071a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x735a17b9:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa671d348:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x44e2ba8c:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb7b9cfbc:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6461f44b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4d4da578:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x63aebefc:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf07b274e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xcf800ca4:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe336712c:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x41c55ffe:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa7c5a236:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa5662aac:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3ed686de:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4b4d311a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x41cc1e05:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x75fd16c9:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1d87ade4:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xef408784:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd43e2314:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x14bb5c8f:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xdfdd063b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x57a9225a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0ce77e74:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x348cb7e9:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc968b128:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf8225b58:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9de1c09b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x31d8f2eb:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1f46ae98:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9f3e3e2c:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x41bfb1a3:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc8d9d405:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6d24f217:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x39af4ef8:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2a576769:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x69848b6b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xde1db95b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x74031b98:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd160694b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xbfb2d432:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x10d072de:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xea2f8cee:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4543c4ac:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x47b1326c:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfca027ac:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x884b7057:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfa51b766:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x923ec325:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc62ab323:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x848980b2:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x54165ab8:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb0e0816e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x653b5c62:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x021a6eef:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb85189c3:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6c95bd17:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7031fee3:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x32e8dedf:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x14606b61:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x67812d83:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1a7a4bae:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd901221e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6ef23417:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf459a18a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa9f73fca:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc3549d51:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4ffc2b58:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa2a6468d:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xac29d084:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc613690a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf0c398e4:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4b4b160a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfd76fbb9:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd91f49f5:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x59cb2aec:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc13687a1:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfe607d40:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0edc5e36:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xff36be3d:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x72b17aaf:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6c932f24:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x64149a4f:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xbfc4ced3:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6ce29755:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xdbdfb923:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0cdb6356:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa8ec51ce:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc6d7c391:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x35176f82:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9b3b2ab1:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x94980601:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6c92f2f2:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1d7d336e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb1d74727:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x568ba34a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9b4b5c3c:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x678b3604:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9ef0a2a9:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf695cb92:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfa90996a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xef766241:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xaf53ff60:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4d93520d:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6d2cdc62:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xcfc979b7:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x73cf0f55:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x241ff5c6:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4e2f829c:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf4fe4ff9:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xae8652e2:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd84204fd:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf050f246:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5c24ac6d:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb0422e41:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6497fb2b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x85e57d71:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4ba12422:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x13bd5b9a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xbd272034:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x09cb98ba:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1e1515d8:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x04ecd73a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xeeac6b55:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x521eae8b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf549941a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x864aff4c:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa70fcfca:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd1794969:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x47110484:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8b4fde55:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xde55bdf0:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xee6bb814:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x02453428:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8492ce09:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3a9c076b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd2da638b:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x52edcb97:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x05dcdc86:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6aac4639:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4debeab7:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe4f71f52:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4ae4b581:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf692059e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x006a57f8:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0bef4ba7:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x52d7332d:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x914db12f:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd1ef871e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5bbb8021:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa10d55c0:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xbdb20278:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1a077fd8:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf93de693:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9d83af01:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd8dd1aa6:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x4747e63d:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xcd2633a6:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_GuiColors_MP1Typedef::DeepCopyTo(const SLdrTwk_GuiColors_MP1Typedef& from, SLdrTwk_GuiColors_MP1Typedef& to) {
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPauseBlurFilterColor, to.mPauseBlurFilterColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mRadarStuffColor, to.mRadarStuffColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mRadarPlayerPaintColor, to.mRadarPlayerPaintColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mRadarEnemyPaintColor, to.mRadarEnemyPaintColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mHudMessageFill, to.mHudMessageFill);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mHudMessageOutline, to.mHudMessageOutline);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mHudFrameColor, to.mHudFrameColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x70_, to.x70_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x80_, to.x80_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileIconColorActive, to.mMissileIconColorActive);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mVisorBeamMenuItemActive, to.mVisorBeamMenuItemActive);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mVisorBeamMenuColorInactive, to.mVisorBeamMenuColorInactive);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPowerBeamColor, to.mPowerBeamColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPowerBeamColorAssist1, to.mPowerBeamColorAssist1);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPowerBeamColorAssist3, to.mPowerBeamColorAssist3);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mIceBeamColor, to.mIceBeamColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mWaveBeamColor, to.mWaveBeamColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mWaveBeamColorAssist1, to.mWaveBeamColorAssist1);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mWaveBeamColorAssist3, to.mWaveBeamColorAssist3);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPlasmaBeamColor, to.mPlasmaBeamColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPlasmaBeamColorAssist1, to.mPlasmaBeamColorAssist1);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarFilledLowEnergy, to.mEnergyBarFilledLowEnergy);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarShadowLowEnergy, to.mEnergyBarShadowLowEnergy);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarEmptyLowEnergy, to.mEnergyBarEmptyLowEnergy);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mHudDamageLightColor, to.mHudDamageLightColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x190_, to.x190_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x1a0_, to.x1a0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mVisorMenuTextFont, to.mVisorMenuTextFont);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mVisorMenuTextOutline, to.mVisorMenuTextOutline);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mBeamMenuTextFont, to.mBeamMenuTextFont);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mBeamMenuTextOutline, to.mBeamMenuTextOutline);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyWarningFont, to.mEnergyWarningFont);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThreatWarningFont, to.mThreatWarningFont);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileWarningFont, to.mMissileWarningFont);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThreatBarFilled, to.mThreatBarFilled);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThreatBarShadow, to.mThreatBarShadow);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThreatBarEmpty, to.mThreatBarEmpty);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileBarFilled, to.mMissileBarFilled);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileBarShadow, to.mMissileBarShadow);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileBarEmpty, to.mMissileBarEmpty);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThreatIconColor, to.mThreatIconColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x290_, to.x290_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mTickDecoColor, to.mTickDecoColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mHelmetLightColor, to.mHelmetLightColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThreatIconSafeColor, to.mThreatIconSafeColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileIconColorInactive, to.mMissileIconColorInactive);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileIconColorChargedCanAlt, to.mMissileIconColorChargedCanAlt);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileIconColorChargedNoAlt, to.mMissileIconColorChargedNoAlt);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileIconColorDepleteAlt, to.mMissileIconColorDepleteAlt);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x310_, to.x310_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x320_, to.x320_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x330_, to.x330_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mVisorBeamMenuLozColor, to.mVisorBeamMenuLozColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyWarningOutline, to.mEnergyWarningOutline);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThreatWarningOutline, to.mThreatWarningOutline);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileWarningOutline, to.mMissileWarningOutline);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x380_, to.x380_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mDamageAmbientColor, to.mDamageAmbientColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanFrameInactiveColor, to.mScanFrameInactiveColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanFrameActiveColor, to.mScanFrameActiveColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanFrameImpulseColor, to.mScanFrameImpulseColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanVisorHudLightMultiply, to.mScanVisorHudLightMultiply);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanVisorScreenDimColor, to.mScanVisorScreenDimColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThermalVisorHudLightMultiply, to.mThermalVisorHudLightMultiply);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyDrainFilterColor, to.mEnergyDrainFilterColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mDamageAmbientPulseColor, to.mDamageAmbientPulseColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarFlashColor, to.mEnergyBarFlashColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x430_, to.x430_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x440_, to.x440_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x450_, to.x450_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x460_, to.x460_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x470_, to.x470_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mXrayEnergyDecoColor, to.mXrayEnergyDecoColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x490_, to.x490_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x4a0_, to.x4a0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x4b0_, to.x4b0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x4c0_, to.x4c0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x4d0_, to.x4d0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x4e0_, to.x4e0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x4f0_, to.x4f0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x500_, to.x500_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x510_, to.x510_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x520_, to.x520_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x530_, to.x530_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x540_, to.x540_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x550_, to.x550_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanDataDotColor, to.mScanDataDotColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPowerBombDigitAvailableFont, to.mPowerBombDigitAvailableFont);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPowerBombDigitAvailableOutline, to.mPowerBombDigitAvailableOutline);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x590_, to.x590_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mBallBombFilled, to.mBallBombFilled);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mBallBombEmpty, to.mBallBombEmpty);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPowerBombIconAvailable, to.mPowerBombIconAvailable);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x5d0_, to.x5d0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mBallEnergyDeco, to.mBallEnergyDeco);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mBallBombDeco, to.mBallBombDeco);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPowerBombDigitDepletedFont, to.mPowerBombDigitDepletedFont);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPowerBombDigitDepletedOutline, to.mPowerBombDigitDepletedOutline);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPowerBombIconUnavailable, to.mPowerBombIconUnavailable);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x630_, to.x630_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x640_, to.x640_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanDisplayImagePaneColor, to.mScanDisplayImagePaneColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x660_, to.x660_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThreatIconWarningColor, to.mThreatIconWarningColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mHudCounterFill, to.mHudCounterFill);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mHudCounterOutline, to.mHudCounterOutline);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x6a0_, to.x6a0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x6b0_, to.x6b0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanIconCriticalColor, to.mScanIconCriticalColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanIconCriticalDimColor, to.mScanIconCriticalDimColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanIconNoncriticalColor, to.mScanIconNoncriticalColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanIconNoncriticalDimColor, to.mScanIconNoncriticalDimColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mScanReticuleColor, to.mScanReticuleColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThreatDigitsFont, to.mThreatDigitsFont);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThreatDigitsOutline, to.mThreatDigitsOutline);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileDigitsFont, to.mMissileDigitsFont);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mMissileDigitsOutline, to.mMissileDigitsOutline);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThermalDecoColor, to.mThermalDecoColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThermalOutlinesColor, to.mThermalOutlinesColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x770_, to.x770_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mThermalLockColor, to.mThermalLockColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPauseItemAmber, to.mPauseItemAmber);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mPauseItemBlue, to.mPauseItemBlue);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x7b0_, to.x7b0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x7c0_, to.x7c0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x7d0_, to.x7d0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x7e0_, to.x7e0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x7f0_, to.x7f0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.x800_, to.x800_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarFilled0, to.mEnergyBarFilled0);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarEmpty0, to.mEnergyBarEmpty0);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarShadow0, to.mEnergyBarShadow0);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyTankFilled0, to.mEnergyTankFilled0);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyTankEmpty0, to.mEnergyTankEmpty0);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyDigitsFont0, to.mEnergyDigitsFont0);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyDigitsOutline0, to.mEnergyDigitsOutline0);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarFilled1, to.mEnergyBarFilled1);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarEmpty1, to.mEnergyBarEmpty1);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarShadow1, to.mEnergyBarShadow1);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyTankFilled1, to.mEnergyTankFilled1);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyTankEmpty1, to.mEnergyTankEmpty1);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyDigitsFont1, to.mEnergyDigitsFont1);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyDigitsOutline1, to.mEnergyDigitsOutline1);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarFilled2, to.mEnergyBarFilled2);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarEmpty2, to.mEnergyBarEmpty2);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarShadow2, to.mEnergyBarShadow2);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyTankFilled2, to.mEnergyTankFilled2);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyTankEmpty2, to.mEnergyTankEmpty2);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyDigitsFont2, to.mEnergyDigitsFont2);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyDigitsOutline2, to.mEnergyDigitsOutline2);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarFilled3, to.mEnergyBarFilled3);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarEmpty3, to.mEnergyBarEmpty3);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarShadow3, to.mEnergyBarShadow3);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyTankFilled3, to.mEnergyTankFilled3);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyTankEmpty3, to.mEnergyTankEmpty3);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyDigitsFont3, to.mEnergyDigitsFont3);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyDigitsOutline3, to.mEnergyDigitsOutline3);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarFilled4, to.mEnergyBarFilled4);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarEmpty4, to.mEnergyBarEmpty4);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyBarShadow4, to.mEnergyBarShadow4);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyTankFilled4, to.mEnergyTankFilled4);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyTankEmpty4, to.mEnergyTankEmpty4);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyDigitsFont4, to.mEnergyDigitsFont4);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEnergyDigitsOutline4, to.mEnergyDigitsOutline4);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xa40_, to.xa40_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xa50_, to.xa50_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xa60_, to.xa60_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xa70_, to.xa70_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xa80_, to.xa80_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xa90_, to.xa90_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xaa0_, to.xaa0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xab0_, to.xab0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xac0_, to.xac0_);
  SLdrColor_MP1Typedef::DeepCopyTo(from.xad0_, to.xad0_);
  to.xae0_ = from.xae0_;
}

SLdrTwk_GuiColors_MP1Typedef SLdrTwk_GuiColors_MP1Typedef::MakeCopy(const SLdrTwk_GuiColors_MP1Typedef& from) {
  SLdrTwk_GuiColors_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}

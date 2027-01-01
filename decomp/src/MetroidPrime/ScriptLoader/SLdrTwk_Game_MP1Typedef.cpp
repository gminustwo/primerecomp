// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_Game_MP1Typedef.hpp"

SLdrTwk_Game_MP1Typedef::SLdrTwk_Game_MP1Typedef()
: mWorldPrefix(rstl::string_l("Metroid"))
, mDefaultRoom(rstl::string_l("ruin_area22"))
, mFov(55.0f)
, mUnknown5(25.0f)
, mPressStartDelay(1.0f)
, mWavecapIntensityNormal(4.5e+02f)
, mWavecapIntensityPoison(4e+02f)
, mWavecapIntensityLava(1.75e+03f)
, mRippleIntensityNormal(1.0f)
, mRippleIntensityPoison(1.2f)
, mRippleIntensityLava(0.5f)
, mFluidEnvBumpScale(0.25f)
, mWaterFogDistanceBase(3e+01f)
, mWaterFogDistanceRange(125.0f)
, mGravityWaterFogDistanceBase(1.5e+02f)
, mGravityWaterFogDistanceRange(3e+02f)
, mHardmodeDamageMult(1.53f)
, mHardmodeWeaponMult(0.5f)
, mUnknown1(true)
, mUnknown2(false)
, mUnknown3(true)
, mSplashScreensDisabled(true)
, x74_(true) {}

SLdrTwk_Game_MP1Typedef::~SLdrTwk_Game_MP1Typedef() {}

void SLdrTwk_Game_MP1Typedef::Load(SLdrTwk_Game_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5078e05b:
      to.mWorldPrefix = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x356c62d5:
      to.mDefaultRoom = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x015c75f9:
      to.mFov = in.ReadReal32();
      break;
    case 0x2f879e75:
      to.mUnknown5 = in.ReadReal32();
      break;
    case 0xeeb2297b:
      to.mPressStartDelay = in.ReadReal32();
      break;
    case 0xd47bb6f8:
      to.mWavecapIntensityNormal = in.ReadReal32();
      break;
    case 0x4d05c302:
      to.mWavecapIntensityPoison = in.ReadReal32();
      break;
    case 0x8b4d0944:
      to.mWavecapIntensityLava = in.ReadReal32();
      break;
    case 0xa459a371:
      to.mRippleIntensityNormal = in.ReadReal32();
      break;
    case 0x8d3ec645:
      to.mRippleIntensityPoison = in.ReadReal32();
      break;
    case 0x03b38cf0:
      to.mRippleIntensityLava = in.ReadReal32();
      break;
    case 0xc1214f24:
      to.mFluidEnvBumpScale = in.ReadReal32();
      break;
    case 0x72047efb:
      to.mWaterFogDistanceBase = in.ReadReal32();
      break;
    case 0x23efb0f8:
      to.mWaterFogDistanceRange = in.ReadReal32();
      break;
    case 0xe1e04916:
      to.mGravityWaterFogDistanceBase = in.ReadReal32();
      break;
    case 0xa4db0e2f:
      to.mGravityWaterFogDistanceRange = in.ReadReal32();
      break;
    case 0x74b5508a:
      to.mHardmodeDamageMult = in.ReadReal32();
      break;
    case 0x8f504f16:
      to.mHardmodeWeaponMult = in.ReadReal32();
      break;
    case 0x3ff20b9a:
      to.mUnknown1 = in.ReadBool();
      break;
    case 0x1a98af45:
      to.mUnknown2 = in.ReadBool();
      break;
    case 0x15fd3d24:
      to.mUnknown3 = in.ReadBool();
      break;
    case 0xc03623bc:
      to.mSplashScreensDisabled = in.ReadBool();
      break;
    case 0x1b04655b:
      to.x74_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_Game_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_Game_MP1Typedef::DeepCopyTo(const SLdrTwk_Game_MP1Typedef& from, SLdrTwk_Game_MP1Typedef& to) {
  NScriptLoader::DeepCopy(from.mWorldPrefix, to.mWorldPrefix);
  NScriptLoader::DeepCopy(from.mDefaultRoom, to.mDefaultRoom);
  to.mFov = from.mFov;
  to.mUnknown5 = from.mUnknown5;
  to.mPressStartDelay = from.mPressStartDelay;
  to.mWavecapIntensityNormal = from.mWavecapIntensityNormal;
  to.mWavecapIntensityPoison = from.mWavecapIntensityPoison;
  to.mWavecapIntensityLava = from.mWavecapIntensityLava;
  to.mRippleIntensityNormal = from.mRippleIntensityNormal;
  to.mRippleIntensityPoison = from.mRippleIntensityPoison;
  to.mRippleIntensityLava = from.mRippleIntensityLava;
  to.mFluidEnvBumpScale = from.mFluidEnvBumpScale;
  to.mWaterFogDistanceBase = from.mWaterFogDistanceBase;
  to.mWaterFogDistanceRange = from.mWaterFogDistanceRange;
  to.mGravityWaterFogDistanceBase = from.mGravityWaterFogDistanceBase;
  to.mGravityWaterFogDistanceRange = from.mGravityWaterFogDistanceRange;
  to.mHardmodeDamageMult = from.mHardmodeDamageMult;
  to.mHardmodeWeaponMult = from.mHardmodeWeaponMult;
  to.mUnknown1 = from.mUnknown1;
  to.mUnknown2 = from.mUnknown2;
  to.mUnknown3 = from.mUnknown3;
  to.mSplashScreensDisabled = from.mSplashScreensDisabled;
  to.x74_ = from.x74_;
}

SLdrTwk_Game_MP1Typedef SLdrTwk_Game_MP1Typedef::MakeCopy(const SLdrTwk_Game_MP1Typedef& from) {
  SLdrTwk_Game_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}

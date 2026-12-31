#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTwk_Game_MP1Typedef final {
  rstl::string mWorldPrefix;
  rstl::string mDefaultRoom;
  float mFov;
  float mUnknown5;
  float mPressStartDelay;
  float mWavecapIntensityNormal;
  float mWavecapIntensityPoison;
  float mWavecapIntensityLava;
  float mRippleIntensityNormal;
  float mRippleIntensityPoison;
  float mRippleIntensityLava;
  float mFluidEnvBumpScale;
  float mWaterFogDistanceBase;
  float mWaterFogDistanceRange;
  float mGravityWaterFogDistanceBase;
  float mGravityWaterFogDistanceRange;
  float mHardmodeDamageMult;
  float mHardmodeWeaponMult;
  bool mUnknown1;
  bool mUnknown2;
  bool mUnknown3;
  bool mSplashScreensDisabled;
  bool x74_;

  SLdrTwk_Game_MP1Typedef();
  SLdrTwk_Game_MP1Typedef(SLdrTwk_Game_MP1Typedef&& other) = default;
  ~SLdrTwk_Game_MP1Typedef();
  SLdrTwk_Game_MP1Typedef& operator=(SLdrTwk_Game_MP1Typedef&& other) = default;

  static void Load(SLdrTwk_Game_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTwk_Game_MP1Typedef& from, SLdrTwk_Game_MP1Typedef& to);
  static SLdrTwk_Game_MP1Typedef MakeCopy(const SLdrTwk_Game_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTwk_Game_MP1Typedef, 0x78);

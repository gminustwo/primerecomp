#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTrigger_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterFlowOverrideParams.hpp"

struct SLdrWaterMP1 final : SGOComponentProperties {
  SLdrTrigger_MP1Typedef mTrigger;
  SLdrColor_MP1Typedef mSplashColor;
  SLdrColor_MP1Typedef mInsideFogColor;
  CObjectId mSplashParticle1;
  CObjectId mSplashParticle2;
  CObjectId mSplashParticle3;
  CObjectId mVisorRunoffParticle;
  CObjectId mUnmorphVisorRunoffParticle;
  CObjectId mVisorRunoffSfx;
  CObjectId mUnmorphVisorRunoffSfx;
  CObjectId mSplashSfx1;
  CObjectId mSplashSfx2;
  CObjectId mSplashSfx3;
  SLdrVector_MP1Typedef mVector;
  SLdrColor_MP1Typedef mFogColor;
  SLdrWaterFlowOverrideParams x11c_;
  SLdrWaterFlowOverrideParams x13c_;
  float mBumpScale;
  float mMorphInTime;
  float mMorphOutTime;
  int mFluidType;
  float mAlpha;
  float x170_;
  float x174_;
  float mFogBias;
  float mFogMagnitude;
  float mFogSpeed;
  float mAlphaInTime;
  float mAlphaOutTime;
  float x18c_;
  bool mThermalCold;
  bool mDisplaySurface;
  bool x192_;
  bool x193_;
  bool x194_;

  SLdrWaterMP1();
  SLdrWaterMP1(SLdrWaterMP1&& other) = default;
  ~SLdrWaterMP1() override;
  SLdrWaterMP1& operator=(SLdrWaterMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWaterMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterMP1& from, SLdrWaterMP1& to);
  static SLdrWaterMP1 MakeCopy(const SLdrWaterMP1& from);
};
CHECK_SIZEOF(SLdrWaterMP1, 0x198);

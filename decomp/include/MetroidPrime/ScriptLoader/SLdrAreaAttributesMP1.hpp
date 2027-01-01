#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAreaAttributesMP1 final : SGOComponentProperties {
  CObjectId mSkybox;
  int mFxType;
  float mEnvFxDensity;
  float mEnvFxOpacity;
  int x24_;
  float mThermalHeat;
  float mXrayFogDistance;
  float mWorldLightingLevel;
  int mPhazonType;
  bool mShowSkybox;

  SLdrAreaAttributesMP1();
  SLdrAreaAttributesMP1(SLdrAreaAttributesMP1&& other) = default;
  ~SLdrAreaAttributesMP1() override;
  SLdrAreaAttributesMP1& operator=(SLdrAreaAttributesMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAreaAttributesMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAreaAttributesMP1& from, SLdrAreaAttributesMP1& to);
  static SLdrAreaAttributesMP1 MakeCopy(const SLdrAreaAttributesMP1& from);
};
CHECK_SIZEOF(SLdrAreaAttributesMP1, 0x40);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrShadowProjectorMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mOffset;
  float mScale;
  float mZOffsetAdjust;
  float mOpacity;
  float mOpacityRecip;
  int mTextureSize;
  bool mPersistent;

  SLdrShadowProjectorMP1();
  SLdrShadowProjectorMP1(SLdrShadowProjectorMP1&& other) = default;
  ~SLdrShadowProjectorMP1() override;
  SLdrShadowProjectorMP1& operator=(SLdrShadowProjectorMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrShadowProjectorMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrShadowProjectorMP1& from, SLdrShadowProjectorMP1& to);
  static SLdrShadowProjectorMP1 MakeCopy(const SLdrShadowProjectorMP1& from);
};
CHECK_SIZEOF(SLdrShadowProjectorMP1, 0x30);

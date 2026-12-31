#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraBlurKeyframeMP1 final : SGOComponentProperties {
  int mType;
  float mAmount;
  uint x10_;
  float mTimeIn;
  float mTimeOut;

  SLdrCameraBlurKeyframeMP1();
  SLdrCameraBlurKeyframeMP1(SLdrCameraBlurKeyframeMP1&& other) = default;
  ~SLdrCameraBlurKeyframeMP1() override;
  SLdrCameraBlurKeyframeMP1& operator=(SLdrCameraBlurKeyframeMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraBlurKeyframeMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraBlurKeyframeMP1& from, SLdrCameraBlurKeyframeMP1& to);
  static SLdrCameraBlurKeyframeMP1 MakeCopy(const SLdrCameraBlurKeyframeMP1& from);
};
CHECK_SIZEOF(SLdrCameraBlurKeyframeMP1, 0x20);

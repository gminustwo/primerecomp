#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayerKeyframeAnimationInfo final {
  CObjectId x0_;
  rstl::string x10_;
  uint x28_;
  float x2c_;
  bool x30_;
  bool x31_;
  bool x32_;

  SLdrPlayerKeyframeAnimationInfo();
  SLdrPlayerKeyframeAnimationInfo(SLdrPlayerKeyframeAnimationInfo&& other) = default;
  ~SLdrPlayerKeyframeAnimationInfo();
  SLdrPlayerKeyframeAnimationInfo& operator=(SLdrPlayerKeyframeAnimationInfo&& other) = default;

  static void Load(SLdrPlayerKeyframeAnimationInfo& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerKeyframeAnimationInfo& from, SLdrPlayerKeyframeAnimationInfo& to);
  static SLdrPlayerKeyframeAnimationInfo MakeCopy(const SLdrPlayerKeyframeAnimationInfo& from);
};
CHECK_SIZEOF(SLdrPlayerKeyframeAnimationInfo, 0x38);

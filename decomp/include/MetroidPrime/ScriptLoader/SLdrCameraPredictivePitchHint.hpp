#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraPredictivePitchHint final : SGOComponentProperties {
  float mPitch;
  float mPriority;
  float mMinRate;
  float mMaxRate;

  SLdrCameraPredictivePitchHint();
  SLdrCameraPredictivePitchHint(SLdrCameraPredictivePitchHint&& other) = default;
  ~SLdrCameraPredictivePitchHint() override;
  SLdrCameraPredictivePitchHint& operator=(SLdrCameraPredictivePitchHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraPredictivePitchHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraPredictivePitchHint& from, SLdrCameraPredictivePitchHint& to);
  static SLdrCameraPredictivePitchHint MakeCopy(const SLdrCameraPredictivePitchHint& from);
};
CHECK_SIZEOF(SLdrCameraPredictivePitchHint, 0x18);

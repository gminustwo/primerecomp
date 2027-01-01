#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraPredictiveYawHint final : SGOComponentProperties {
  float mPriority;
  float mMinRate;
  float mMaxRate;

  SLdrCameraPredictiveYawHint();
  SLdrCameraPredictiveYawHint(SLdrCameraPredictiveYawHint&& other) = default;
  ~SLdrCameraPredictiveYawHint() override;
  SLdrCameraPredictiveYawHint& operator=(SLdrCameraPredictiveYawHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraPredictiveYawHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraPredictiveYawHint& from, SLdrCameraPredictiveYawHint& to);
  static SLdrCameraPredictiveYawHint MakeCopy(const SLdrCameraPredictiveYawHint& from);
};
CHECK_SIZEOF(SLdrCameraPredictiveYawHint, 0x18);

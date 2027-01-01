#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimGridAxisTrackingData final {
  float mMaxDelta;
  float mNegativeExtent;
  float mPositiveExtent;
  float mSpeed;
  float mOffset;

  SLdrAnimGridAxisTrackingData();
  SLdrAnimGridAxisTrackingData(SLdrAnimGridAxisTrackingData&& other) = default;
  ~SLdrAnimGridAxisTrackingData();
  SLdrAnimGridAxisTrackingData& operator=(SLdrAnimGridAxisTrackingData&& other) = default;

  static void Load(SLdrAnimGridAxisTrackingData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimGridAxisTrackingData& from, SLdrAnimGridAxisTrackingData& to);
  static SLdrAnimGridAxisTrackingData MakeCopy(const SLdrAnimGridAxisTrackingData& from);
};
CHECK_SIZEOF(SLdrAnimGridAxisTrackingData, 0x14);

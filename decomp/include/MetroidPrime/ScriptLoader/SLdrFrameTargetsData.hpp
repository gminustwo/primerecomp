#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFrameTargetsData final {
  float mBias;
  float mMaxOffset;
  bool mLimitOffset;

  SLdrFrameTargetsData();
  SLdrFrameTargetsData(SLdrFrameTargetsData&& other) = default;
  ~SLdrFrameTargetsData();
  SLdrFrameTargetsData& operator=(SLdrFrameTargetsData&& other) = default;

  static void Load(SLdrFrameTargetsData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFrameTargetsData& from, SLdrFrameTargetsData& to);
  static SLdrFrameTargetsData MakeCopy(const SLdrFrameTargetsData& from);
};
CHECK_SIZEOF(SLdrFrameTargetsData, 0xc);

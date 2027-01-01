#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColorBlindLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHeatDistortionLooseData.hpp"

struct SLdrRenderLooseData final {
  SLdrHeatDistortionLooseData mHeatDistortionLooseData;
  SLdrColorBlindLooseData mColorBlindLooseData;
  CObjectId xc0_;

  SLdrRenderLooseData();
  SLdrRenderLooseData(SLdrRenderLooseData&& other) = default;
  ~SLdrRenderLooseData();
  SLdrRenderLooseData& operator=(SLdrRenderLooseData&& other) = default;

  static void Load(SLdrRenderLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderLooseData& from, SLdrRenderLooseData& to);
  static SLdrRenderLooseData MakeCopy(const SLdrRenderLooseData& from);
};
CHECK_SIZEOF(SLdrRenderLooseData, 0xd0);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvFxCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvFxRainLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvFxSnowLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnvFxUnderwaterLooseData.hpp"

struct SLdrEnvFxLooseData final {
  SLdrEnvFxRainLooseData mEnvFxRainLooseData;
  SLdrEnvFxSnowLooseData mEnvFxSnowLooseData;
  SLdrEnvFxUnderwaterLooseData mEnvFxUnderwaterLooseData;
  SLdrEnvFxCommonData mEnvFxCommonData;

  SLdrEnvFxLooseData();
  SLdrEnvFxLooseData(SLdrEnvFxLooseData&& other) = default;
  ~SLdrEnvFxLooseData();
  SLdrEnvFxLooseData& operator=(SLdrEnvFxLooseData&& other) = default;

  static void Load(SLdrEnvFxLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnvFxLooseData& from, SLdrEnvFxLooseData& to);
  static SLdrEnvFxLooseData MakeCopy(const SLdrEnvFxLooseData& from);
};
CHECK_SIZEOF(SLdrEnvFxLooseData, 0x84);

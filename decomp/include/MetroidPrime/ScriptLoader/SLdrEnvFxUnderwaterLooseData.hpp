#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEnvFxUnderwaterLooseData final {
  CObjectId x0_;
  float x10_;
  uint x14_;
  float x18_;

  SLdrEnvFxUnderwaterLooseData();
  SLdrEnvFxUnderwaterLooseData(SLdrEnvFxUnderwaterLooseData&& other) = default;
  ~SLdrEnvFxUnderwaterLooseData();
  SLdrEnvFxUnderwaterLooseData& operator=(SLdrEnvFxUnderwaterLooseData&& other) = default;

  static void Load(SLdrEnvFxUnderwaterLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnvFxUnderwaterLooseData& from, SLdrEnvFxUnderwaterLooseData& to);
  static SLdrEnvFxUnderwaterLooseData MakeCopy(const SLdrEnvFxUnderwaterLooseData& from);
};
CHECK_SIZEOF(SLdrEnvFxUnderwaterLooseData, 0x1c);

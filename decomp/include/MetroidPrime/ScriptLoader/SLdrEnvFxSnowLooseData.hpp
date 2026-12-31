#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEnvFxSnowLooseData final {
  CObjectId x0_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  float x20_;

  SLdrEnvFxSnowLooseData();
  SLdrEnvFxSnowLooseData(SLdrEnvFxSnowLooseData&& other) = default;
  ~SLdrEnvFxSnowLooseData();
  SLdrEnvFxSnowLooseData& operator=(SLdrEnvFxSnowLooseData&& other) = default;

  static void Load(SLdrEnvFxSnowLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnvFxSnowLooseData& from, SLdrEnvFxSnowLooseData& to);
  static SLdrEnvFxSnowLooseData MakeCopy(const SLdrEnvFxSnowLooseData& from);
};
CHECK_SIZEOF(SLdrEnvFxSnowLooseData, 0x24);

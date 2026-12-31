#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEnvFxRainLooseData final {
  CObjectId x0_;
  CObjectId x10_;
  float x20_;
  float x24_;
  float x28_;
  float x2c_;
  float x30_;

  SLdrEnvFxRainLooseData();
  SLdrEnvFxRainLooseData(SLdrEnvFxRainLooseData&& other) = default;
  ~SLdrEnvFxRainLooseData();
  SLdrEnvFxRainLooseData& operator=(SLdrEnvFxRainLooseData&& other) = default;

  static void Load(SLdrEnvFxRainLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnvFxRainLooseData& from, SLdrEnvFxRainLooseData& to);
  static SLdrEnvFxRainLooseData MakeCopy(const SLdrEnvFxRainLooseData& from);
};
CHECK_SIZEOF(SLdrEnvFxRainLooseData, 0x34);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEnvFxCommonData final {
  CObjectId x0_;

  SLdrEnvFxCommonData();
  SLdrEnvFxCommonData(SLdrEnvFxCommonData&& other) = default;
  ~SLdrEnvFxCommonData();
  SLdrEnvFxCommonData& operator=(SLdrEnvFxCommonData&& other) = default;

  static void Load(SLdrEnvFxCommonData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnvFxCommonData& from, SLdrEnvFxCommonData& to);
  static SLdrEnvFxCommonData MakeCopy(const SLdrEnvFxCommonData& from);
};
CHECK_SIZEOF(SLdrEnvFxCommonData, 0x10);

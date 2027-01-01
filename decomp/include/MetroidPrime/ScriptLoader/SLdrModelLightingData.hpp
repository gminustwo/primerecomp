#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrModelLightingData final {
  CColor4f x0_;
  float x10_;
  bool x14_;
  bool x15_;
  bool x16_;
  bool x17_;

  SLdrModelLightingData();
  SLdrModelLightingData(SLdrModelLightingData&& other) = default;
  ~SLdrModelLightingData();
  SLdrModelLightingData& operator=(SLdrModelLightingData&& other) = default;

  static void Load(SLdrModelLightingData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrModelLightingData& from, SLdrModelLightingData& to);
  static SLdrModelLightingData MakeCopy(const SLdrModelLightingData& from);
};
CHECK_SIZEOF(SLdrModelLightingData, 0x18);

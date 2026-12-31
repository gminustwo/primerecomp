#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEnumToRealMapping final {
  CDataEnumValue x0_;
  float x4_;

  SLdrEnumToRealMapping();
  SLdrEnumToRealMapping(SLdrEnumToRealMapping&& other) = default;
  ~SLdrEnumToRealMapping();
  SLdrEnumToRealMapping& operator=(SLdrEnumToRealMapping&& other) = default;

  static void Load(SLdrEnumToRealMapping& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnumToRealMapping& from, SLdrEnumToRealMapping& to);
  static SLdrEnumToRealMapping MakeCopy(const SLdrEnumToRealMapping& from);
};
CHECK_SIZEOF(SLdrEnumToRealMapping, 0x8);

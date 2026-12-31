#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEnumToRealMapping.hpp"

struct SLdrEnumToRealMap final : SGOComponentProperties {
  TSLdrVector< SLdrEnumToRealMapping > x8_;
  float x30_;

  SLdrEnumToRealMap();
  SLdrEnumToRealMap(SLdrEnumToRealMap&& other) = default;
  ~SLdrEnumToRealMap() override;
  SLdrEnumToRealMap& operator=(SLdrEnumToRealMap&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEnumToRealMap& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnumToRealMap& from, SLdrEnumToRealMap& to);
  static SLdrEnumToRealMap MakeCopy(const SLdrEnumToRealMap& from);
};
CHECK_SIZEOF(SLdrEnumToRealMap, 0x38);

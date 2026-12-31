#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBoolToRealMap final : SGOComponentProperties {
  float x8_;
  float xc_;

  SLdrBoolToRealMap();
  SLdrBoolToRealMap(SLdrBoolToRealMap&& other) = default;
  ~SLdrBoolToRealMap() override;
  SLdrBoolToRealMap& operator=(SLdrBoolToRealMap&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBoolToRealMap& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBoolToRealMap& from, SLdrBoolToRealMap& to);
  static SLdrBoolToRealMap MakeCopy(const SLdrBoolToRealMap& from);
};
CHECK_SIZEOF(SLdrBoolToRealMap, 0x10);

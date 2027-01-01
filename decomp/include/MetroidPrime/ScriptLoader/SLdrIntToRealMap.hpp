#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrIntToRealMap final : SGOComponentProperties {
  CMayaSpline mSpline;

  SLdrIntToRealMap();
  SLdrIntToRealMap(SLdrIntToRealMap&& other) = default;
  ~SLdrIntToRealMap() override;
  SLdrIntToRealMap& operator=(SLdrIntToRealMap&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrIntToRealMap& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIntToRealMap& from, SLdrIntToRealMap& to);
  static SLdrIntToRealMap MakeCopy(const SLdrIntToRealMap& from);
};
CHECK_SIZEOF(SLdrIntToRealMap, 0x40);

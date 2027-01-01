#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRealToRealMap final : SGOComponentProperties {
  CMayaSpline mSpline;

  SLdrRealToRealMap();
  SLdrRealToRealMap(SLdrRealToRealMap&& other) = default;
  ~SLdrRealToRealMap() override;
  SLdrRealToRealMap& operator=(SLdrRealToRealMap&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRealToRealMap& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRealToRealMap& from, SLdrRealToRealMap& to);
  static SLdrRealToRealMap MakeCopy(const SLdrRealToRealMap& from);
};
CHECK_SIZEOF(SLdrRealToRealMap, 0x40);

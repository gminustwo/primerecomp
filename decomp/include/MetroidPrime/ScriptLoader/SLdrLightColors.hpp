#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightColors final {
  CColor4f x0_;

  SLdrLightColors();
  SLdrLightColors(SLdrLightColors&& other) = default;
  ~SLdrLightColors();
  SLdrLightColors& operator=(SLdrLightColors&& other) = default;

  static void Load(SLdrLightColors& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightColors& from, SLdrLightColors& to);
  static SLdrLightColors MakeCopy(const SLdrLightColors& from);
};
CHECK_SIZEOF(SLdrLightColors, 0x10);

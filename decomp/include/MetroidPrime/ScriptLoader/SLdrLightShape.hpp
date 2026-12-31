#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightShape final {
  CObjectId x0_;

  SLdrLightShape();
  SLdrLightShape(SLdrLightShape&& other) = default;
  ~SLdrLightShape();
  SLdrLightShape& operator=(SLdrLightShape&& other) = default;

  static void Load(SLdrLightShape& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightShape& from, SLdrLightShape& to);
  static SLdrLightShape MakeCopy(const SLdrLightShape& from);
};
CHECK_SIZEOF(SLdrLightShape, 0x10);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMinMaxDouble final {
  float mMin;
  float mMax;

  SLdrMinMaxDouble();
  SLdrMinMaxDouble(SLdrMinMaxDouble&& other) = default;
  ~SLdrMinMaxDouble();
  SLdrMinMaxDouble& operator=(SLdrMinMaxDouble&& other) = default;

  static void Load(SLdrMinMaxDouble& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMinMaxDouble& from, SLdrMinMaxDouble& to);
  static SLdrMinMaxDouble MakeCopy(const SLdrMinMaxDouble& from);
};
CHECK_SIZEOF(SLdrMinMaxDouble, 0x8);

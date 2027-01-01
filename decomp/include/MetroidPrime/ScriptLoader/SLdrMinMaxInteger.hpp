#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMinMaxInteger final {
  int mMin;
  int mMax;

  SLdrMinMaxInteger();
  SLdrMinMaxInteger(SLdrMinMaxInteger&& other) = default;
  ~SLdrMinMaxInteger();
  SLdrMinMaxInteger& operator=(SLdrMinMaxInteger&& other) = default;

  static void Load(SLdrMinMaxInteger& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMinMaxInteger& from, SLdrMinMaxInteger& to);
  static SLdrMinMaxInteger MakeCopy(const SLdrMinMaxInteger& from);
};
CHECK_SIZEOF(SLdrMinMaxInteger, 0x8);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPathOffset final {
  CMayaSpline mSpline;
  ELdrPathOffsetMethod mPathOffsetMethod;
  bool mUpdateInAir;

  SLdrPathOffset();
  SLdrPathOffset(SLdrPathOffset&& other) = default;
  ~SLdrPathOffset();
  SLdrPathOffset& operator=(SLdrPathOffset&& other) = default;

  static void Load(SLdrPathOffset& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathOffset& from, SLdrPathOffset& to);
  static SLdrPathOffset MakeCopy(const SLdrPathOffset& from);
};
CHECK_SIZEOF(SLdrPathOffset, 0x40);

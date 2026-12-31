#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrLookAtOffset_MP1Typedef final {
  SLdrVector_MP1Typedef mOffset;
  bool mOverride;

  SLdrLookAtOffset_MP1Typedef();
  SLdrLookAtOffset_MP1Typedef(SLdrLookAtOffset_MP1Typedef&& other) = default;
  ~SLdrLookAtOffset_MP1Typedef();
  SLdrLookAtOffset_MP1Typedef& operator=(SLdrLookAtOffset_MP1Typedef&& other) = default;

  static void Load(SLdrLookAtOffset_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLookAtOffset_MP1Typedef& from, SLdrLookAtOffset_MP1Typedef& to);
  static SLdrLookAtOffset_MP1Typedef MakeCopy(const SLdrLookAtOffset_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrLookAtOffset_MP1Typedef, 0x10);

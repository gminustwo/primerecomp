#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLookAtOrientation final {
  ELdrLookAtType mLookAtType;

  SLdrLookAtOrientation();
  SLdrLookAtOrientation(SLdrLookAtOrientation&& other) = default;
  ~SLdrLookAtOrientation();
  SLdrLookAtOrientation& operator=(SLdrLookAtOrientation&& other) = default;

  static void Load(SLdrLookAtOrientation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLookAtOrientation& from, SLdrLookAtOrientation& to);
  static SLdrLookAtOrientation MakeCopy(const SLdrLookAtOrientation& from);
};
CHECK_SIZEOF(SLdrLookAtOrientation, 0x4);

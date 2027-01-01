#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSecondaryTargetFraming final {
  float mMaxTargetDistance;
  float mMaxExtraDistance;
  float mPadding;

  SLdrSecondaryTargetFraming();
  SLdrSecondaryTargetFraming(SLdrSecondaryTargetFraming&& other) = default;
  ~SLdrSecondaryTargetFraming();
  SLdrSecondaryTargetFraming& operator=(SLdrSecondaryTargetFraming&& other) = default;

  static void Load(SLdrSecondaryTargetFraming& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSecondaryTargetFraming& from, SLdrSecondaryTargetFraming& to);
  static SLdrSecondaryTargetFraming MakeCopy(const SLdrSecondaryTargetFraming& from);
};
CHECK_SIZEOF(SLdrSecondaryTargetFraming, 0xc);

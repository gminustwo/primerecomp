#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrTrigger_MP1Typedef final {
  SLdrContactDamage_MP1Typedef mContactDamage;
  SLdrVector_MP1Typedef mVector;
  int mFlags;

  SLdrTrigger_MP1Typedef();
  SLdrTrigger_MP1Typedef(SLdrTrigger_MP1Typedef&& other) = default;
  ~SLdrTrigger_MP1Typedef();
  SLdrTrigger_MP1Typedef& operator=(SLdrTrigger_MP1Typedef&& other) = default;

  static void Load(SLdrTrigger_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTrigger_MP1Typedef& from, SLdrTrigger_MP1Typedef& to);
  static SLdrTrigger_MP1Typedef MakeCopy(const SLdrTrigger_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrTrigger_MP1Typedef, 0x38);

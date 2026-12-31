#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureActionToken.hpp"

struct SLdrCreatureActionTokenSet final {
  SLdrCreatureActionToken mCreatureActionToken;
  int x10_;

  SLdrCreatureActionTokenSet();
  SLdrCreatureActionTokenSet(SLdrCreatureActionTokenSet&& other) = default;
  ~SLdrCreatureActionTokenSet();
  SLdrCreatureActionTokenSet& operator=(SLdrCreatureActionTokenSet&& other) = default;

  static void Load(SLdrCreatureActionTokenSet& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionTokenSet& from, SLdrCreatureActionTokenSet& to);
  static SLdrCreatureActionTokenSet MakeCopy(const SLdrCreatureActionTokenSet& from);
};
CHECK_SIZEOF(SLdrCreatureActionTokenSet, 0x14);

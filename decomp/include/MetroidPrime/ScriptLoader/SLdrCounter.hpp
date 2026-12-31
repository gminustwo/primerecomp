#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCounter final : SGOComponentProperties {
  int x8_;
  int xc_;
  ELdrCounterBoundsBehavior mCounterBoundsBehavior;

  SLdrCounter();
  SLdrCounter(SLdrCounter&& other) = default;
  ~SLdrCounter() override;
  SLdrCounter& operator=(SLdrCounter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCounter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCounter& from, SLdrCounter& to);
  static SLdrCounter MakeCopy(const SLdrCounter& from);
};
CHECK_SIZEOF(SLdrCounter, 0x18);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

struct SLdrCreatureHecklerBehavior final : SGOComponentProperties {
  SLdrMinMaxDouble mMinMaxDouble;

  SLdrCreatureHecklerBehavior();
  SLdrCreatureHecklerBehavior(SLdrCreatureHecklerBehavior&& other) = default;
  ~SLdrCreatureHecklerBehavior() override;
  SLdrCreatureHecklerBehavior& operator=(SLdrCreatureHecklerBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureHecklerBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureHecklerBehavior& from, SLdrCreatureHecklerBehavior& to);
  static SLdrCreatureHecklerBehavior MakeCopy(const SLdrCreatureHecklerBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureHecklerBehavior, 0x10);

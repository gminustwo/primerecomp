#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureScriptedActionBehavior final : SGOComponentProperties {
  SLdrCreatureScriptedActionBehavior();
  SLdrCreatureScriptedActionBehavior(SLdrCreatureScriptedActionBehavior&& other) = default;
  ~SLdrCreatureScriptedActionBehavior() override;
  SLdrCreatureScriptedActionBehavior& operator=(SLdrCreatureScriptedActionBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureScriptedActionBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureScriptedActionBehavior& from, SLdrCreatureScriptedActionBehavior& to);
  static SLdrCreatureScriptedActionBehavior MakeCopy(const SLdrCreatureScriptedActionBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureScriptedActionBehavior, 0x8);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureTurnBehavior final : SGOComponentProperties {
  float x8_;

  SLdrCreatureTurnBehavior();
  SLdrCreatureTurnBehavior(SLdrCreatureTurnBehavior&& other) = default;
  ~SLdrCreatureTurnBehavior() override;
  SLdrCreatureTurnBehavior& operator=(SLdrCreatureTurnBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureTurnBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureTurnBehavior& from, SLdrCreatureTurnBehavior& to);
  static SLdrCreatureTurnBehavior MakeCopy(const SLdrCreatureTurnBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureTurnBehavior, 0x10);

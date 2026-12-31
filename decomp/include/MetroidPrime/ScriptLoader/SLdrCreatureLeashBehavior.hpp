#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureLeashBehavior final : SGOComponentProperties {
  float mFixedDelay;
  float mTurnThreshold;
  bool x10_;

  SLdrCreatureLeashBehavior();
  SLdrCreatureLeashBehavior(SLdrCreatureLeashBehavior&& other) = default;
  ~SLdrCreatureLeashBehavior() override;
  SLdrCreatureLeashBehavior& operator=(SLdrCreatureLeashBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureLeashBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureLeashBehavior& from, SLdrCreatureLeashBehavior& to);
  static SLdrCreatureLeashBehavior MakeCopy(const SLdrCreatureLeashBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureLeashBehavior, 0x18);

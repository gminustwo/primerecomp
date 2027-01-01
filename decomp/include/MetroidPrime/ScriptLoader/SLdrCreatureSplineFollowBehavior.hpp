#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureSplineFollowBehavior final : SGOComponentProperties {
  SLdrCreatureSplineFollowBehavior();
  SLdrCreatureSplineFollowBehavior(SLdrCreatureSplineFollowBehavior&& other) = default;
  ~SLdrCreatureSplineFollowBehavior() override;
  SLdrCreatureSplineFollowBehavior& operator=(SLdrCreatureSplineFollowBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureSplineFollowBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureSplineFollowBehavior& from, SLdrCreatureSplineFollowBehavior& to);
  static SLdrCreatureSplineFollowBehavior MakeCopy(const SLdrCreatureSplineFollowBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureSplineFollowBehavior, 0x8);

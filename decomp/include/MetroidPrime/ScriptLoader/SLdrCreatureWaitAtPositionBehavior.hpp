#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureWaitAtPositionBehavior final : SGOComponentProperties {
  float x8_;
  float xc_;
  float x10_;

  SLdrCreatureWaitAtPositionBehavior();
  SLdrCreatureWaitAtPositionBehavior(SLdrCreatureWaitAtPositionBehavior&& other) = default;
  ~SLdrCreatureWaitAtPositionBehavior() override;
  SLdrCreatureWaitAtPositionBehavior& operator=(SLdrCreatureWaitAtPositionBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureWaitAtPositionBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureWaitAtPositionBehavior& from, SLdrCreatureWaitAtPositionBehavior& to);
  static SLdrCreatureWaitAtPositionBehavior MakeCopy(const SLdrCreatureWaitAtPositionBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureWaitAtPositionBehavior, 0x18);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureScriptedJumpBehavior final : SGOComponentProperties {
  float x8_;
  uint xc_;

  SLdrCreatureScriptedJumpBehavior();
  SLdrCreatureScriptedJumpBehavior(SLdrCreatureScriptedJumpBehavior&& other) = default;
  ~SLdrCreatureScriptedJumpBehavior() override;
  SLdrCreatureScriptedJumpBehavior& operator=(SLdrCreatureScriptedJumpBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureScriptedJumpBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureScriptedJumpBehavior& from, SLdrCreatureScriptedJumpBehavior& to);
  static SLdrCreatureScriptedJumpBehavior MakeCopy(const SLdrCreatureScriptedJumpBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureScriptedJumpBehavior, 0x10);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureScriptedAnimationBehavior final : SGOComponentProperties {
  SLdrCreatureScriptedAnimationBehavior();
  SLdrCreatureScriptedAnimationBehavior(SLdrCreatureScriptedAnimationBehavior&& other) = default;
  ~SLdrCreatureScriptedAnimationBehavior() override;
  SLdrCreatureScriptedAnimationBehavior& operator=(SLdrCreatureScriptedAnimationBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureScriptedAnimationBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureScriptedAnimationBehavior& from, SLdrCreatureScriptedAnimationBehavior& to);
  static SLdrCreatureScriptedAnimationBehavior MakeCopy(const SLdrCreatureScriptedAnimationBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureScriptedAnimationBehavior, 0x8);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureContextInteractionBehavior final : SGOComponentProperties {
  rstl::string x8_;
  rstl::string x20_;
  float x38_;
  float x3c_;

  SLdrCreatureContextInteractionBehavior();
  SLdrCreatureContextInteractionBehavior(SLdrCreatureContextInteractionBehavior&& other) = default;
  ~SLdrCreatureContextInteractionBehavior() override;
  SLdrCreatureContextInteractionBehavior& operator=(SLdrCreatureContextInteractionBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureContextInteractionBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureContextInteractionBehavior& from, SLdrCreatureContextInteractionBehavior& to);
  static SLdrCreatureContextInteractionBehavior MakeCopy(const SLdrCreatureContextInteractionBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureContextInteractionBehavior, 0x40);

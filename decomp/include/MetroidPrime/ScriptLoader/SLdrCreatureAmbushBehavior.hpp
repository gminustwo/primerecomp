#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureAmbushBehavior final : SGOComponentProperties {
  float x8_;
  float xc_;
  float x10_;

  SLdrCreatureAmbushBehavior();
  SLdrCreatureAmbushBehavior(SLdrCreatureAmbushBehavior&& other) = default;
  ~SLdrCreatureAmbushBehavior() override;
  SLdrCreatureAmbushBehavior& operator=(SLdrCreatureAmbushBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureAmbushBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureAmbushBehavior& from, SLdrCreatureAmbushBehavior& to);
  static SLdrCreatureAmbushBehavior MakeCopy(const SLdrCreatureAmbushBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureAmbushBehavior, 0x18);

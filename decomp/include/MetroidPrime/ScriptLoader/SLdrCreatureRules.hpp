#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureRules final : SGOComponentProperties {
  float x8_;
  int xc_;

  SLdrCreatureRules();
  SLdrCreatureRules(SLdrCreatureRules&& other) = default;
  ~SLdrCreatureRules() override;
  SLdrCreatureRules& operator=(SLdrCreatureRules&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureRules& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureRules& from, SLdrCreatureRules& to);
  static SLdrCreatureRules MakeCopy(const SLdrCreatureRules& from);
};
CHECK_SIZEOF(SLdrCreatureRules, 0x10);

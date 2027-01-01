#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureContextInteractionDefinition.hpp"

struct SLdrCreatureContextInteraction final : SGOComponentProperties {
  TSLdrVector< SLdrCreatureContextInteractionDefinition > x8_;

  SLdrCreatureContextInteraction();
  SLdrCreatureContextInteraction(SLdrCreatureContextInteraction&& other) = default;
  ~SLdrCreatureContextInteraction() override;
  SLdrCreatureContextInteraction& operator=(SLdrCreatureContextInteraction&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureContextInteraction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureContextInteraction& from, SLdrCreatureContextInteraction& to);
  static SLdrCreatureContextInteraction MakeCopy(const SLdrCreatureContextInteraction& from);
};
CHECK_SIZEOF(SLdrCreatureContextInteraction, 0x30);

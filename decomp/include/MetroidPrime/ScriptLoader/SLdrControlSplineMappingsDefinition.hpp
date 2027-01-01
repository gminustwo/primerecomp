#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlSplineMappings.hpp"

struct SLdrControlSplineMappingsDefinition final : SGOComponentProperties {
  TSLdrVector< SLdrControlSplineMappings > x8_;

  SLdrControlSplineMappingsDefinition();
  SLdrControlSplineMappingsDefinition(SLdrControlSplineMappingsDefinition&& other) = default;
  ~SLdrControlSplineMappingsDefinition() override;
  SLdrControlSplineMappingsDefinition& operator=(SLdrControlSplineMappingsDefinition&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlSplineMappingsDefinition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlSplineMappingsDefinition& from, SLdrControlSplineMappingsDefinition& to);
  static SLdrControlSplineMappingsDefinition MakeCopy(const SLdrControlSplineMappingsDefinition& from);
};
CHECK_SIZEOF(SLdrControlSplineMappingsDefinition, 0x30);

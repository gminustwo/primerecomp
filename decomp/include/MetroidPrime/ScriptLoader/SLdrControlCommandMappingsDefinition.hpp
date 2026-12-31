#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingsDefinition final : SGOComponentProperties {
  TSLdrVector< CDataEnumValue > x8_;
  float mPriority;
  bool x34_;

  SLdrControlCommandMappingsDefinition();
  SLdrControlCommandMappingsDefinition(SLdrControlCommandMappingsDefinition&& other) = default;
  ~SLdrControlCommandMappingsDefinition() override;
  SLdrControlCommandMappingsDefinition& operator=(SLdrControlCommandMappingsDefinition&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingsDefinition& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingsDefinition& from, SLdrControlCommandMappingsDefinition& to);
  static SLdrControlCommandMappingsDefinition MakeCopy(const SLdrControlCommandMappingsDefinition& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingsDefinition, 0x38);

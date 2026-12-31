#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingAdd final : SGOComponentProperties {
  SLdrControlCommandMappingAdd();
  SLdrControlCommandMappingAdd(SLdrControlCommandMappingAdd&& other) = default;
  ~SLdrControlCommandMappingAdd() override;
  SLdrControlCommandMappingAdd& operator=(SLdrControlCommandMappingAdd&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingAdd& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingAdd& from, SLdrControlCommandMappingAdd& to);
  static SLdrControlCommandMappingAdd MakeCopy(const SLdrControlCommandMappingAdd& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingAdd, 0x8);

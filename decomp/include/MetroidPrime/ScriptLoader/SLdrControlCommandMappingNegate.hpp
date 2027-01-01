#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingNegate final : SGOComponentProperties {
  SLdrControlCommandMappingNegate();
  SLdrControlCommandMappingNegate(SLdrControlCommandMappingNegate&& other) = default;
  ~SLdrControlCommandMappingNegate() override;
  SLdrControlCommandMappingNegate& operator=(SLdrControlCommandMappingNegate&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingNegate& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingNegate& from, SLdrControlCommandMappingNegate& to);
  static SLdrControlCommandMappingNegate MakeCopy(const SLdrControlCommandMappingNegate& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingNegate, 0x8);

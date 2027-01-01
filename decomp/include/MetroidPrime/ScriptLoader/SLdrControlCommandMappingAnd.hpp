#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingAnd final : SGOComponentProperties {
  SLdrControlCommandMappingAnd();
  SLdrControlCommandMappingAnd(SLdrControlCommandMappingAnd&& other) = default;
  ~SLdrControlCommandMappingAnd() override;
  SLdrControlCommandMappingAnd& operator=(SLdrControlCommandMappingAnd&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingAnd& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingAnd& from, SLdrControlCommandMappingAnd& to);
  static SLdrControlCommandMappingAnd MakeCopy(const SLdrControlCommandMappingAnd& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingAnd, 0x8);

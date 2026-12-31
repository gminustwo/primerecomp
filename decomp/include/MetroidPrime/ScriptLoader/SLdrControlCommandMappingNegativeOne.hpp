#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingNegativeOne final : SGOComponentProperties {
  SLdrControlCommandMappingNegativeOne();
  SLdrControlCommandMappingNegativeOne(SLdrControlCommandMappingNegativeOne&& other) = default;
  ~SLdrControlCommandMappingNegativeOne() override;
  SLdrControlCommandMappingNegativeOne& operator=(SLdrControlCommandMappingNegativeOne&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingNegativeOne& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingNegativeOne& from, SLdrControlCommandMappingNegativeOne& to);
  static SLdrControlCommandMappingNegativeOne MakeCopy(const SLdrControlCommandMappingNegativeOne& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingNegativeOne, 0x8);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingOne final : SGOComponentProperties {
  SLdrControlCommandMappingOne();
  SLdrControlCommandMappingOne(SLdrControlCommandMappingOne&& other) = default;
  ~SLdrControlCommandMappingOne() override;
  SLdrControlCommandMappingOne& operator=(SLdrControlCommandMappingOne&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingOne& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingOne& from, SLdrControlCommandMappingOne& to);
  static SLdrControlCommandMappingOne MakeCopy(const SLdrControlCommandMappingOne& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingOne, 0x8);

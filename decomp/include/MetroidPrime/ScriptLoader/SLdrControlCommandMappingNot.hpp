#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingNot final : SGOComponentProperties {
  SLdrControlCommandMappingNot();
  SLdrControlCommandMappingNot(SLdrControlCommandMappingNot&& other) = default;
  ~SLdrControlCommandMappingNot() override;
  SLdrControlCommandMappingNot& operator=(SLdrControlCommandMappingNot&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingNot& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingNot& from, SLdrControlCommandMappingNot& to);
  static SLdrControlCommandMappingNot MakeCopy(const SLdrControlCommandMappingNot& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingNot, 0x8);

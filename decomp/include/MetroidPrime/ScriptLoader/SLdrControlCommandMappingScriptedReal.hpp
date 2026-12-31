#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingScriptedReal final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrControlCommandMappingScriptedReal();
  SLdrControlCommandMappingScriptedReal(SLdrControlCommandMappingScriptedReal&& other) = default;
  ~SLdrControlCommandMappingScriptedReal() override;
  SLdrControlCommandMappingScriptedReal& operator=(SLdrControlCommandMappingScriptedReal&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingScriptedReal& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingScriptedReal& from, SLdrControlCommandMappingScriptedReal& to);
  static SLdrControlCommandMappingScriptedReal MakeCopy(const SLdrControlCommandMappingScriptedReal& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingScriptedReal, 0x10);

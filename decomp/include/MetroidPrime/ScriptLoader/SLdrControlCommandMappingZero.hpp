#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingZero final : SGOComponentProperties {
  SLdrControlCommandMappingZero();
  SLdrControlCommandMappingZero(SLdrControlCommandMappingZero&& other) = default;
  ~SLdrControlCommandMappingZero() override;
  SLdrControlCommandMappingZero& operator=(SLdrControlCommandMappingZero&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingZero& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingZero& from, SLdrControlCommandMappingZero& to);
  static SLdrControlCommandMappingZero MakeCopy(const SLdrControlCommandMappingZero& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingZero, 0x8);

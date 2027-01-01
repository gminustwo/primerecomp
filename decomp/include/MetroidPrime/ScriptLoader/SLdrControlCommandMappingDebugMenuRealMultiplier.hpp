#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingDebugMenuRealMultiplier final : SGOComponentProperties {
  rstl::string x8_;

  SLdrControlCommandMappingDebugMenuRealMultiplier();
  SLdrControlCommandMappingDebugMenuRealMultiplier(SLdrControlCommandMappingDebugMenuRealMultiplier&& other) = default;
  ~SLdrControlCommandMappingDebugMenuRealMultiplier() override;
  SLdrControlCommandMappingDebugMenuRealMultiplier& operator=(SLdrControlCommandMappingDebugMenuRealMultiplier&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingDebugMenuRealMultiplier& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingDebugMenuRealMultiplier& from, SLdrControlCommandMappingDebugMenuRealMultiplier& to);
  static SLdrControlCommandMappingDebugMenuRealMultiplier MakeCopy(const SLdrControlCommandMappingDebugMenuRealMultiplier& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingDebugMenuRealMultiplier, 0x20);

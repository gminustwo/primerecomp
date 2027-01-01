#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingOr final : SGOComponentProperties {
  SLdrControlCommandMappingOr();
  SLdrControlCommandMappingOr(SLdrControlCommandMappingOr&& other) = default;
  ~SLdrControlCommandMappingOr() override;
  SLdrControlCommandMappingOr& operator=(SLdrControlCommandMappingOr&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingOr& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingOr& from, SLdrControlCommandMappingOr& to);
  static SLdrControlCommandMappingOr MakeCopy(const SLdrControlCommandMappingOr& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingOr, 0x8);

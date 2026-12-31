#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingPhysical final : SGOComponentProperties {
  ELdrPhysicalControlEnum mPhysicalControlEnum;

  SLdrControlCommandMappingPhysical();
  SLdrControlCommandMappingPhysical(SLdrControlCommandMappingPhysical&& other) = default;
  ~SLdrControlCommandMappingPhysical() override;
  SLdrControlCommandMappingPhysical& operator=(SLdrControlCommandMappingPhysical&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingPhysical& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingPhysical& from, SLdrControlCommandMappingPhysical& to);
  static SLdrControlCommandMappingPhysical MakeCopy(const SLdrControlCommandMappingPhysical& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingPhysical, 0x10);

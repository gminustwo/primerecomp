#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingDebugMenuBoolean final : SGOComponentProperties {
  rstl::string x8_;
  bool x20_;

  SLdrControlCommandMappingDebugMenuBoolean();
  SLdrControlCommandMappingDebugMenuBoolean(SLdrControlCommandMappingDebugMenuBoolean&& other) = default;
  ~SLdrControlCommandMappingDebugMenuBoolean() override;
  SLdrControlCommandMappingDebugMenuBoolean& operator=(SLdrControlCommandMappingDebugMenuBoolean&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingDebugMenuBoolean& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingDebugMenuBoolean& from, SLdrControlCommandMappingDebugMenuBoolean& to);
  static SLdrControlCommandMappingDebugMenuBoolean MakeCopy(const SLdrControlCommandMappingDebugMenuBoolean& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingDebugMenuBoolean, 0x28);

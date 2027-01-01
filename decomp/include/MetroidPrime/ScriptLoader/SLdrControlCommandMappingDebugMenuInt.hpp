#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingDebugMenuInt final : SGOComponentProperties {
  rstl::string x8_;
  uint x20_;

  SLdrControlCommandMappingDebugMenuInt();
  SLdrControlCommandMappingDebugMenuInt(SLdrControlCommandMappingDebugMenuInt&& other) = default;
  ~SLdrControlCommandMappingDebugMenuInt() override;
  SLdrControlCommandMappingDebugMenuInt& operator=(SLdrControlCommandMappingDebugMenuInt&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingDebugMenuInt& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingDebugMenuInt& from, SLdrControlCommandMappingDebugMenuInt& to);
  static SLdrControlCommandMappingDebugMenuInt MakeCopy(const SLdrControlCommandMappingDebugMenuInt& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingDebugMenuInt, 0x28);

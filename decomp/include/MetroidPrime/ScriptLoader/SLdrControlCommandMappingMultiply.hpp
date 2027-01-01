#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingMultiply final : SGOComponentProperties {
  SLdrControlCommandMappingMultiply();
  SLdrControlCommandMappingMultiply(SLdrControlCommandMappingMultiply&& other) = default;
  ~SLdrControlCommandMappingMultiply() override;
  SLdrControlCommandMappingMultiply& operator=(SLdrControlCommandMappingMultiply&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingMultiply& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingMultiply& from, SLdrControlCommandMappingMultiply& to);
  static SLdrControlCommandMappingMultiply MakeCopy(const SLdrControlCommandMappingMultiply& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingMultiply, 0x8);

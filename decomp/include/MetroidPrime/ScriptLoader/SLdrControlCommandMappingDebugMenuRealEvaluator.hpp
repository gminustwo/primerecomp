#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingDebugMenuRealEvaluator final : SGOComponentProperties {
  rstl::string x8_;

  SLdrControlCommandMappingDebugMenuRealEvaluator();
  SLdrControlCommandMappingDebugMenuRealEvaluator(SLdrControlCommandMappingDebugMenuRealEvaluator&& other) = default;
  ~SLdrControlCommandMappingDebugMenuRealEvaluator() override;
  SLdrControlCommandMappingDebugMenuRealEvaluator& operator=(SLdrControlCommandMappingDebugMenuRealEvaluator&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingDebugMenuRealEvaluator& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingDebugMenuRealEvaluator& from, SLdrControlCommandMappingDebugMenuRealEvaluator& to);
  static SLdrControlCommandMappingDebugMenuRealEvaluator MakeCopy(const SLdrControlCommandMappingDebugMenuRealEvaluator& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingDebugMenuRealEvaluator, 0x20);

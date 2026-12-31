#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingNode final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrControlCommandMappingNode();
  SLdrControlCommandMappingNode(SLdrControlCommandMappingNode&& other) = default;
  ~SLdrControlCommandMappingNode() override;
  SLdrControlCommandMappingNode& operator=(SLdrControlCommandMappingNode&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingNode& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingNode& from, SLdrControlCommandMappingNode& to);
  static SLdrControlCommandMappingNode MakeCopy(const SLdrControlCommandMappingNode& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingNode, 0x10);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMappingSpline final : SGOComponentProperties {
  CMayaSpline mSpline;
  rstl::string x40_;

  SLdrControlCommandMappingSpline();
  SLdrControlCommandMappingSpline(SLdrControlCommandMappingSpline&& other) = default;
  ~SLdrControlCommandMappingSpline() override;
  SLdrControlCommandMappingSpline& operator=(SLdrControlCommandMappingSpline&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControlCommandMappingSpline& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMappingSpline& from, SLdrControlCommandMappingSpline& to);
  static SLdrControlCommandMappingSpline MakeCopy(const SLdrControlCommandMappingSpline& from);
};
CHECK_SIZEOF(SLdrControlCommandMappingSpline, 0x58);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControlSplineMapping.hpp"

struct SLdrControlSplineMappings final {
  CStringCRC32 x0_;
  TSLdrVector< CStringCRC32 > x8_;
  TSLdrVector< SLdrControlSplineMapping > x30_;
  TSLdrVector< CDataEnumValue > x58_;

  SLdrControlSplineMappings();
  SLdrControlSplineMappings(SLdrControlSplineMappings&& other) = default;
  ~SLdrControlSplineMappings();
  SLdrControlSplineMappings& operator=(SLdrControlSplineMappings&& other) = default;

  static void Load(SLdrControlSplineMappings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlSplineMappings& from, SLdrControlSplineMappings& to);
  static SLdrControlSplineMappings MakeCopy(const SLdrControlSplineMappings& from);
};
CHECK_SIZEOF(SLdrControlSplineMappings, 0x80);

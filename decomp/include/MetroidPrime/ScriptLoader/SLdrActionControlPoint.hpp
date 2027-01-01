#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrActionControlPoint final : SGOComponentProperties {
  CStringCRC32 x8_;

  SLdrActionControlPoint();
  SLdrActionControlPoint(SLdrActionControlPoint&& other) = default;
  ~SLdrActionControlPoint() override;
  SLdrActionControlPoint& operator=(SLdrActionControlPoint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrActionControlPoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActionControlPoint& from, SLdrActionControlPoint& to);
  static SLdrActionControlPoint MakeCopy(const SLdrActionControlPoint& from);
};
CHECK_SIZEOF(SLdrActionControlPoint, 0x10);

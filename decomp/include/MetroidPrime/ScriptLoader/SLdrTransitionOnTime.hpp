#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTransitionOnTime final {
  CDataEnumValue x0_;
  uint x4_;

  SLdrTransitionOnTime();
  SLdrTransitionOnTime(SLdrTransitionOnTime&& other) = default;
  ~SLdrTransitionOnTime();
  SLdrTransitionOnTime& operator=(SLdrTransitionOnTime&& other) = default;

  static void Load(SLdrTransitionOnTime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTransitionOnTime& from, SLdrTransitionOnTime& to);
  static SLdrTransitionOnTime MakeCopy(const SLdrTransitionOnTime& from);
};
CHECK_SIZEOF(SLdrTransitionOnTime, 0x8);

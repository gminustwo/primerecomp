#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGameHintData final {
  int mPriority;

  SLdrGameHintData();
  SLdrGameHintData(SLdrGameHintData&& other) = default;
  ~SLdrGameHintData();
  SLdrGameHintData& operator=(SLdrGameHintData&& other) = default;

  static void Load(SLdrGameHintData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameHintData& from, SLdrGameHintData& to);
  static SLdrGameHintData MakeCopy(const SLdrGameHintData& from);
};
CHECK_SIZEOF(SLdrGameHintData, 0x4);

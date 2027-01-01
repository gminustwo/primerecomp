#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrChordIntervalEntry final {
  uint x0_;
  float x4_;

  SLdrChordIntervalEntry();
  SLdrChordIntervalEntry(SLdrChordIntervalEntry&& other) = default;
  ~SLdrChordIntervalEntry();
  SLdrChordIntervalEntry& operator=(SLdrChordIntervalEntry&& other) = default;

  static void Load(SLdrChordIntervalEntry& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrChordIntervalEntry& from, SLdrChordIntervalEntry& to);
  static SLdrChordIntervalEntry MakeCopy(const SLdrChordIntervalEntry& from);
};
CHECK_SIZEOF(SLdrChordIntervalEntry, 0x8);

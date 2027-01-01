#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreditsEntry final {
  rstl::string x0_;
  ELdrCreditsStyle mCreditsStyle;
  float x1c_;

  SLdrCreditsEntry();
  SLdrCreditsEntry(SLdrCreditsEntry&& other) = default;
  ~SLdrCreditsEntry();
  SLdrCreditsEntry& operator=(SLdrCreditsEntry&& other) = default;

  static void Load(SLdrCreditsEntry& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreditsEntry& from, SLdrCreditsEntry& to);
  static SLdrCreditsEntry MakeCopy(const SLdrCreditsEntry& from);
};
CHECK_SIZEOF(SLdrCreditsEntry, 0x20);

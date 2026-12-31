#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreditsEntry.hpp"

struct SLdrCredits final : SGOComponentProperties {
  TSLdrVector< SLdrCreditsEntry > x8_;
  float x30_;
  float x34_;
  float x38_;
  float x3c_;
  float x40_;

  SLdrCredits();
  SLdrCredits(SLdrCredits&& other) = default;
  ~SLdrCredits() override;
  SLdrCredits& operator=(SLdrCredits&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCredits& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCredits& from, SLdrCredits& to);
  static SLdrCredits MakeCopy(const SLdrCredits& from);
};
CHECK_SIZEOF(SLdrCredits, 0x48);

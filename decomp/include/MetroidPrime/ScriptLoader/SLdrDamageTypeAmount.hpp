#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDamageTypeAmount final {
  uint x0_;
  uint x4_;
  uint x8_;
  uint xc_;
  uint x10_;

  SLdrDamageTypeAmount();
  SLdrDamageTypeAmount(SLdrDamageTypeAmount&& other) = default;
  ~SLdrDamageTypeAmount();
  SLdrDamageTypeAmount& operator=(SLdrDamageTypeAmount&& other) = default;

  static void Load(SLdrDamageTypeAmount& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDamageTypeAmount& from, SLdrDamageTypeAmount& to);
  static SLdrDamageTypeAmount MakeCopy(const SLdrDamageTypeAmount& from);
};
CHECK_SIZEOF(SLdrDamageTypeAmount, 0x14);

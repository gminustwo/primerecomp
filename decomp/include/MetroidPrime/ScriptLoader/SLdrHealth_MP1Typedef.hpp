#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHealth_MP1Typedef final {
  float mHealth;
  float mKnockbackResistance;
  bool x8_;

  SLdrHealth_MP1Typedef();
  SLdrHealth_MP1Typedef(SLdrHealth_MP1Typedef&& other) = default;
  ~SLdrHealth_MP1Typedef();
  SLdrHealth_MP1Typedef& operator=(SLdrHealth_MP1Typedef&& other) = default;

  static void Load(SLdrHealth_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHealth_MP1Typedef& from, SLdrHealth_MP1Typedef& to);
  static SLdrHealth_MP1Typedef MakeCopy(const SLdrHealth_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrHealth_MP1Typedef, 0xc);

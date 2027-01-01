#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrColor_MP1Typedef final {
  float mR;
  float mG;
  float mB;
  float mA;

  SLdrColor_MP1Typedef();
  SLdrColor_MP1Typedef(SLdrColor_MP1Typedef&& other) = default;
  ~SLdrColor_MP1Typedef();
  SLdrColor_MP1Typedef& operator=(SLdrColor_MP1Typedef&& other) = default;

  static void Load(SLdrColor_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrColor_MP1Typedef& from, SLdrColor_MP1Typedef& to);
  static SLdrColor_MP1Typedef MakeCopy(const SLdrColor_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrColor_MP1Typedef, 0x10);

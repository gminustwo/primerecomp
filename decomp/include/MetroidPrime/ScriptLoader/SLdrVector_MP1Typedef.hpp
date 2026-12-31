#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrVector_MP1Typedef final {
  float mX;
  float mY;
  float mZ;

  SLdrVector_MP1Typedef();
  SLdrVector_MP1Typedef(SLdrVector_MP1Typedef&& other) = default;
  ~SLdrVector_MP1Typedef();
  SLdrVector_MP1Typedef& operator=(SLdrVector_MP1Typedef&& other) = default;

  static void Load(SLdrVector_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVector_MP1Typedef& from, SLdrVector_MP1Typedef& to);
  static SLdrVector_MP1Typedef MakeCopy(const SLdrVector_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrVector_MP1Typedef, 0xc);

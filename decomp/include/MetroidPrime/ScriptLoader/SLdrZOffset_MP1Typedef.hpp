#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrZOffset_MP1Typedef final {
  float mElevation;
  bool mOverride;

  SLdrZOffset_MP1Typedef();
  SLdrZOffset_MP1Typedef(SLdrZOffset_MP1Typedef&& other) = default;
  ~SLdrZOffset_MP1Typedef();
  SLdrZOffset_MP1Typedef& operator=(SLdrZOffset_MP1Typedef&& other) = default;

  static void Load(SLdrZOffset_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrZOffset_MP1Typedef& from, SLdrZOffset_MP1Typedef& to);
  static SLdrZOffset_MP1Typedef MakeCopy(const SLdrZOffset_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrZOffset_MP1Typedef, 0x8);

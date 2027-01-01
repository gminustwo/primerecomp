#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlags4_MP1Typedef final {
  bool x0_;
  bool x1_;

  SLdrFlags4_MP1Typedef();
  SLdrFlags4_MP1Typedef(SLdrFlags4_MP1Typedef&& other) = default;
  ~SLdrFlags4_MP1Typedef();
  SLdrFlags4_MP1Typedef& operator=(SLdrFlags4_MP1Typedef&& other) = default;

  static void Load(SLdrFlags4_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlags4_MP1Typedef& from, SLdrFlags4_MP1Typedef& to);
  static SLdrFlags4_MP1Typedef MakeCopy(const SLdrFlags4_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrFlags4_MP1Typedef, 0x2);

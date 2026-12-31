#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlags3_MP1Typedef final {
  bool x0_;
  bool x1_;

  SLdrFlags3_MP1Typedef();
  SLdrFlags3_MP1Typedef(SLdrFlags3_MP1Typedef&& other) = default;
  ~SLdrFlags3_MP1Typedef();
  SLdrFlags3_MP1Typedef& operator=(SLdrFlags3_MP1Typedef&& other) = default;

  static void Load(SLdrFlags3_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlags3_MP1Typedef& from, SLdrFlags3_MP1Typedef& to);
  static SLdrFlags3_MP1Typedef MakeCopy(const SLdrFlags3_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrFlags3_MP1Typedef, 0x2);

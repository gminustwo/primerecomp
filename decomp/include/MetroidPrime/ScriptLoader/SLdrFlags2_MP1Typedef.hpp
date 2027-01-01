#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlags2_MP1Typedef final {
  bool x0_;
  bool x1_;

  SLdrFlags2_MP1Typedef();
  SLdrFlags2_MP1Typedef(SLdrFlags2_MP1Typedef&& other) = default;
  ~SLdrFlags2_MP1Typedef();
  SLdrFlags2_MP1Typedef& operator=(SLdrFlags2_MP1Typedef&& other) = default;

  static void Load(SLdrFlags2_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlags2_MP1Typedef& from, SLdrFlags2_MP1Typedef& to);
  static SLdrFlags2_MP1Typedef MakeCopy(const SLdrFlags2_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrFlags2_MP1Typedef, 0x2);

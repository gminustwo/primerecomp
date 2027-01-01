#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrInterpolateFlags_MP1Typedef final {
  bool x0_;
  bool x1_;
  bool x2_;

  SLdrInterpolateFlags_MP1Typedef();
  SLdrInterpolateFlags_MP1Typedef(SLdrInterpolateFlags_MP1Typedef&& other) = default;
  ~SLdrInterpolateFlags_MP1Typedef();
  SLdrInterpolateFlags_MP1Typedef& operator=(SLdrInterpolateFlags_MP1Typedef&& other) = default;

  static void Load(SLdrInterpolateFlags_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInterpolateFlags_MP1Typedef& from, SLdrInterpolateFlags_MP1Typedef& to);
  static SLdrInterpolateFlags_MP1Typedef MakeCopy(const SLdrInterpolateFlags_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrInterpolateFlags_MP1Typedef, 0x3);

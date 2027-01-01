#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlags5_MP1Typedef final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;
  bool x4_;
  bool x5_;
  bool x6_;

  SLdrFlags5_MP1Typedef();
  SLdrFlags5_MP1Typedef(SLdrFlags5_MP1Typedef&& other) = default;
  ~SLdrFlags5_MP1Typedef();
  SLdrFlags5_MP1Typedef& operator=(SLdrFlags5_MP1Typedef&& other) = default;

  static void Load(SLdrFlags5_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlags5_MP1Typedef& from, SLdrFlags5_MP1Typedef& to);
  static SLdrFlags5_MP1Typedef MakeCopy(const SLdrFlags5_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrFlags5_MP1Typedef, 0x7);

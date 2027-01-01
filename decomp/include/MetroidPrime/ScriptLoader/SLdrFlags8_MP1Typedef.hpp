#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlags8_MP1Typedef final {
  bool x0_;
  bool x1_;
  bool x2_;

  SLdrFlags8_MP1Typedef();
  SLdrFlags8_MP1Typedef(SLdrFlags8_MP1Typedef&& other) = default;
  ~SLdrFlags8_MP1Typedef();
  SLdrFlags8_MP1Typedef& operator=(SLdrFlags8_MP1Typedef&& other) = default;

  static void Load(SLdrFlags8_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlags8_MP1Typedef& from, SLdrFlags8_MP1Typedef& to);
  static SLdrFlags8_MP1Typedef MakeCopy(const SLdrFlags8_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrFlags8_MP1Typedef, 0x3);

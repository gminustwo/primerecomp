#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSubtitle final {
  rstl::string x0_;

  SLdrSubtitle();
  SLdrSubtitle(SLdrSubtitle&& other) = default;
  ~SLdrSubtitle();
  SLdrSubtitle& operator=(SLdrSubtitle&& other) = default;

  static void Load(SLdrSubtitle& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSubtitle& from, SLdrSubtitle& to);
  static SLdrSubtitle MakeCopy(const SLdrSubtitle& from);
};
CHECK_SIZEOF(SLdrSubtitle, 0x18);

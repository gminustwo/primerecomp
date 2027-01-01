#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFieldOfView_MP1Typedef final {
  float mFov;
  bool mOverride;

  SLdrFieldOfView_MP1Typedef();
  SLdrFieldOfView_MP1Typedef(SLdrFieldOfView_MP1Typedef&& other) = default;
  ~SLdrFieldOfView_MP1Typedef();
  SLdrFieldOfView_MP1Typedef& operator=(SLdrFieldOfView_MP1Typedef&& other) = default;

  static void Load(SLdrFieldOfView_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFieldOfView_MP1Typedef& from, SLdrFieldOfView_MP1Typedef& to);
  static SLdrFieldOfView_MP1Typedef MakeCopy(const SLdrFieldOfView_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrFieldOfView_MP1Typedef, 0x8);

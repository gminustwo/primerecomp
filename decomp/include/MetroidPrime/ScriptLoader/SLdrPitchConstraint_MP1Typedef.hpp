#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPitchConstraint_MP1Typedef final {
  float mRange;
  bool mOverride;

  SLdrPitchConstraint_MP1Typedef();
  SLdrPitchConstraint_MP1Typedef(SLdrPitchConstraint_MP1Typedef&& other) = default;
  ~SLdrPitchConstraint_MP1Typedef();
  SLdrPitchConstraint_MP1Typedef& operator=(SLdrPitchConstraint_MP1Typedef&& other) = default;

  static void Load(SLdrPitchConstraint_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPitchConstraint_MP1Typedef& from, SLdrPitchConstraint_MP1Typedef& to);
  static SLdrPitchConstraint_MP1Typedef MakeCopy(const SLdrPitchConstraint_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrPitchConstraint_MP1Typedef, 0x8);

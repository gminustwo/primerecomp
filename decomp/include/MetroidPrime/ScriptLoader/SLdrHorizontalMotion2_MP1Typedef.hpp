#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAmplitude_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlags3_MP1Typedef.hpp"

struct SLdrHorizontalMotion2_MP1Typedef final {
  SLdrFlags3_MP1Typedef mFlags3;
  SLdrAmplitude_MP1Typedef mAM;
  SLdrAmplitude_MP1Typedef mFM;

  SLdrHorizontalMotion2_MP1Typedef();
  SLdrHorizontalMotion2_MP1Typedef(SLdrHorizontalMotion2_MP1Typedef&& other) = default;
  ~SLdrHorizontalMotion2_MP1Typedef();
  SLdrHorizontalMotion2_MP1Typedef& operator=(SLdrHorizontalMotion2_MP1Typedef&& other) = default;

  static void Load(SLdrHorizontalMotion2_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHorizontalMotion2_MP1Typedef& from, SLdrHorizontalMotion2_MP1Typedef& to);
  static SLdrHorizontalMotion2_MP1Typedef MakeCopy(const SLdrHorizontalMotion2_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrHorizontalMotion2_MP1Typedef, 0x2c);

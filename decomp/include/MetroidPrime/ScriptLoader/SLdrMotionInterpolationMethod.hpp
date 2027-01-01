#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInterpolationMethod.hpp"

struct SLdrMotionInterpolationMethod final {
  SLdrInterpolationMethod mInterpolationMethod;
  SLdrConvergence mConvergence;
  ELdrInterpolationMotionType mInterpolationMotionType;
  ELdrSplineType mSplineType;

  SLdrMotionInterpolationMethod();
  SLdrMotionInterpolationMethod(SLdrMotionInterpolationMethod&& other) = default;
  ~SLdrMotionInterpolationMethod();
  SLdrMotionInterpolationMethod& operator=(SLdrMotionInterpolationMethod&& other) = default;

  static void Load(SLdrMotionInterpolationMethod& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMotionInterpolationMethod& from, SLdrMotionInterpolationMethod& to);
  static SLdrMotionInterpolationMethod MakeCopy(const SLdrMotionInterpolationMethod& from);
};
CHECK_SIZEOF(SLdrMotionInterpolationMethod, 0x80);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInterpolationMethod.hpp"

struct SLdrOrientationInterpolationMethod final {
  SLdrInterpolationMethod mInterpolationMethod;
  SLdrConvergence mConvergence;
  ELdrInterpolationOrientationType mInterpolationOrientationType;

  SLdrOrientationInterpolationMethod();
  SLdrOrientationInterpolationMethod(SLdrOrientationInterpolationMethod&& other) = default;
  ~SLdrOrientationInterpolationMethod();
  SLdrOrientationInterpolationMethod& operator=(SLdrOrientationInterpolationMethod&& other) = default;

  static void Load(SLdrOrientationInterpolationMethod& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOrientationInterpolationMethod& from, SLdrOrientationInterpolationMethod& to);
  static SLdrOrientationInterpolationMethod MakeCopy(const SLdrOrientationInterpolationMethod& from);
};
CHECK_SIZEOF(SLdrOrientationInterpolationMethod, 0x80);

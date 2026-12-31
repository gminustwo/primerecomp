#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInterpolationMethod.hpp"

struct SLdrFOVInterpolationMethod final {
  SLdrInterpolationMethod mInterpolationMethod;
  ELdrInterpolationFOVType mInterpolationFOVType;

  SLdrFOVInterpolationMethod();
  SLdrFOVInterpolationMethod(SLdrFOVInterpolationMethod&& other) = default;
  ~SLdrFOVInterpolationMethod();
  SLdrFOVInterpolationMethod& operator=(SLdrFOVInterpolationMethod&& other) = default;

  static void Load(SLdrFOVInterpolationMethod& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFOVInterpolationMethod& from, SLdrFOVInterpolationMethod& to);
  static SLdrFOVInterpolationMethod MakeCopy(const SLdrFOVInterpolationMethod& from);
};
CHECK_SIZEOF(SLdrFOVInterpolationMethod, 0x50);

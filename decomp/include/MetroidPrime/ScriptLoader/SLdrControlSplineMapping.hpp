#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlSplineMapping final {
  CMayaSpline mSpline;
  ELdrControlSpline mControlSpline;

  SLdrControlSplineMapping();
  SLdrControlSplineMapping(SLdrControlSplineMapping&& other) = default;
  ~SLdrControlSplineMapping();
  SLdrControlSplineMapping& operator=(SLdrControlSplineMapping&& other) = default;

  static void Load(SLdrControlSplineMapping& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlSplineMapping& from, SLdrControlSplineMapping& to);
  static SLdrControlSplineMapping MakeCopy(const SLdrControlSplineMapping& from);
};
CHECK_SIZEOF(SLdrControlSplineMapping, 0x40);

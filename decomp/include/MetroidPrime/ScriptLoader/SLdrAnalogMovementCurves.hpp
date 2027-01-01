#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnalogMovementCurves final {
  CMayaSpline x0_;
  CMayaSpline x38_;
  CMayaSpline x70_;
  CMayaSpline xa8_;

  SLdrAnalogMovementCurves();
  SLdrAnalogMovementCurves(SLdrAnalogMovementCurves&& other) = default;
  ~SLdrAnalogMovementCurves();
  SLdrAnalogMovementCurves& operator=(SLdrAnalogMovementCurves&& other) = default;

  static void Load(SLdrAnalogMovementCurves& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnalogMovementCurves& from, SLdrAnalogMovementCurves& to);
  static SLdrAnalogMovementCurves MakeCopy(const SLdrAnalogMovementCurves& from);
};
CHECK_SIZEOF(SLdrAnalogMovementCurves, 0xe0);

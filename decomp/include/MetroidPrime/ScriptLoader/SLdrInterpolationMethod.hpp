#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrInterpolationMethod final {
  CMayaSpline mSpline;
  ELdrInterpolationControlType mInterpolationControlType;
  float mEaseIn;
  float mEaseOut;
  float mDuration;

  SLdrInterpolationMethod();
  SLdrInterpolationMethod(SLdrInterpolationMethod&& other) = default;
  ~SLdrInterpolationMethod();
  SLdrInterpolationMethod& operator=(SLdrInterpolationMethod&& other) = default;

  static void Load(SLdrInterpolationMethod& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrInterpolationMethod& from, SLdrInterpolationMethod& to);
  static SLdrInterpolationMethod MakeCopy(const SLdrInterpolationMethod& from);
};
CHECK_SIZEOF(SLdrInterpolationMethod, 0x48);

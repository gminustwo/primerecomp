#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPitchshiftSettings final {
  CMayaSpline mSpline;
  uint x38_;

  SLdrPitchshiftSettings();
  SLdrPitchshiftSettings(SLdrPitchshiftSettings&& other) = default;
  ~SLdrPitchshiftSettings();
  SLdrPitchshiftSettings& operator=(SLdrPitchshiftSettings&& other) = default;

  static void Load(SLdrPitchshiftSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPitchshiftSettings& from, SLdrPitchshiftSettings& to);
  static SLdrPitchshiftSettings MakeCopy(const SLdrPitchshiftSettings& from);
};
CHECK_SIZEOF(SLdrPitchshiftSettings, 0x40);

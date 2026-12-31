#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraInterpolation.hpp"

struct SLdrCustomInterpolation final : SGOComponentProperties {
  SLdrCameraInterpolation mCameraInterpolation;

  SLdrCustomInterpolation();
  SLdrCustomInterpolation(SLdrCustomInterpolation&& other) = default;
  ~SLdrCustomInterpolation() override;
  SLdrCustomInterpolation& operator=(SLdrCustomInterpolation&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCustomInterpolation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCustomInterpolation& from, SLdrCustomInterpolation& to);
  static SLdrCustomInterpolation MakeCopy(const SLdrCustomInterpolation& from);
};
CHECK_SIZEOF(SLdrCustomInterpolation, 0x198);

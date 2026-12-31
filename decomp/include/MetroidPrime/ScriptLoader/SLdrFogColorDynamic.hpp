#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "Kyoto/Math/CColorGradient.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFogColorDynamic final {
  CMayaSpline mSpline;
  CColorGradient mColorGradient;

  SLdrFogColorDynamic();
  SLdrFogColorDynamic(SLdrFogColorDynamic&& other) = default;
  ~SLdrFogColorDynamic();
  SLdrFogColorDynamic& operator=(SLdrFogColorDynamic&& other) = default;

  static void Load(SLdrFogColorDynamic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFogColorDynamic& from, SLdrFogColorDynamic& to);
  static SLdrFogColorDynamic MakeCopy(const SLdrFogColorDynamic& from);
};
CHECK_SIZEOF(SLdrFogColorDynamic, 0x120);

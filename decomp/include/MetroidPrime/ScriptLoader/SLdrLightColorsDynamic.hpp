#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "Kyoto/Math/CColorGradient.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLightColorsDynamic final {
  CMayaSpline mSpline;
  CColorGradient mColorGradient;

  SLdrLightColorsDynamic();
  SLdrLightColorsDynamic(SLdrLightColorsDynamic&& other) = default;
  ~SLdrLightColorsDynamic();
  SLdrLightColorsDynamic& operator=(SLdrLightColorsDynamic&& other) = default;

  static void Load(SLdrLightColorsDynamic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightColorsDynamic& from, SLdrLightColorsDynamic& to);
  static SLdrLightColorsDynamic MakeCopy(const SLdrLightColorsDynamic& from);
};
CHECK_SIZEOF(SLdrLightColorsDynamic, 0x120);

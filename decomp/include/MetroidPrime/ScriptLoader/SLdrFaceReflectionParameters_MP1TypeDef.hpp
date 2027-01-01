#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFaceReflectionParameters_MP1TypeDef final {
  CMayaSpline mSpline;
  float mIntensity;
  float mMaxDistance;

  SLdrFaceReflectionParameters_MP1TypeDef();
  SLdrFaceReflectionParameters_MP1TypeDef(SLdrFaceReflectionParameters_MP1TypeDef&& other) = default;
  ~SLdrFaceReflectionParameters_MP1TypeDef();
  SLdrFaceReflectionParameters_MP1TypeDef& operator=(SLdrFaceReflectionParameters_MP1TypeDef&& other) = default;

  static void Load(SLdrFaceReflectionParameters_MP1TypeDef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFaceReflectionParameters_MP1TypeDef& from, SLdrFaceReflectionParameters_MP1TypeDef& to);
  static SLdrFaceReflectionParameters_MP1TypeDef MakeCopy(const SLdrFaceReflectionParameters_MP1TypeDef& from);
};
CHECK_SIZEOF(SLdrFaceReflectionParameters_MP1TypeDef, 0x40);

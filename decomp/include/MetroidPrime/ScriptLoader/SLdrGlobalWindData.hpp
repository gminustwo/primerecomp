#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGlobalWindData final {
  CVector3f x0_;
  CMayaSpline mSpline;
  float x48_;
  ELdrGlobalWindDirection mGlobalWindDirection;

  SLdrGlobalWindData();
  SLdrGlobalWindData(SLdrGlobalWindData&& other) = default;
  ~SLdrGlobalWindData();
  SLdrGlobalWindData& operator=(SLdrGlobalWindData&& other) = default;

  static void Load(SLdrGlobalWindData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGlobalWindData& from, SLdrGlobalWindData& to);
  static SLdrGlobalWindData MakeCopy(const SLdrGlobalWindData& from);
};
CHECK_SIZEOF(SLdrGlobalWindData, 0x50);

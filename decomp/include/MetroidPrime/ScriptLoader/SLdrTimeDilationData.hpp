#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTimeDilationData final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;

  SLdrTimeDilationData();
  SLdrTimeDilationData(SLdrTimeDilationData&& other) = default;
  ~SLdrTimeDilationData();
  SLdrTimeDilationData& operator=(SLdrTimeDilationData&& other) = default;

  static void Load(SLdrTimeDilationData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTimeDilationData& from, SLdrTimeDilationData& to);
  static SLdrTimeDilationData MakeCopy(const SLdrTimeDilationData& from);
};
CHECK_SIZEOF(SLdrTimeDilationData, 0x10);

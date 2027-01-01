#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrXRayVisorLooseData final {
  float mExposure;
  float x4_;
  float x8_;
  float xc_;
  float x10_;

  SLdrXRayVisorLooseData();
  SLdrXRayVisorLooseData(SLdrXRayVisorLooseData&& other) = default;
  ~SLdrXRayVisorLooseData();
  SLdrXRayVisorLooseData& operator=(SLdrXRayVisorLooseData&& other) = default;

  static void Load(SLdrXRayVisorLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrXRayVisorLooseData& from, SLdrXRayVisorLooseData& to);
  static SLdrXRayVisorLooseData MakeCopy(const SLdrXRayVisorLooseData& from);
};
CHECK_SIZEOF(SLdrXRayVisorLooseData, 0x14);

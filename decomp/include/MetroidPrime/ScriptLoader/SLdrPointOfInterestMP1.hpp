#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScannable_MP1Typedef.hpp"

struct SLdrPointOfInterestMP1 final : SGOComponentProperties {
  SLdrScannable_MP1Typedef mScannable;
  float mPointSize;

  SLdrPointOfInterestMP1();
  SLdrPointOfInterestMP1(SLdrPointOfInterestMP1&& other) = default;
  ~SLdrPointOfInterestMP1() override;
  SLdrPointOfInterestMP1& operator=(SLdrPointOfInterestMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPointOfInterestMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPointOfInterestMP1& from, SLdrPointOfInterestMP1& to);
  static SLdrPointOfInterestMP1 MakeCopy(const SLdrPointOfInterestMP1& from);
};
CHECK_SIZEOF(SLdrPointOfInterestMP1, 0x20);

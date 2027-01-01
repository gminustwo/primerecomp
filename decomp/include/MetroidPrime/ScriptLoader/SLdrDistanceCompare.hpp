#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDistanceCompare final : SGOComponentProperties {
  ELdrDistanceCompareAxis mDistanceCompareAxis;
  ELdrDistanceCompareObjectType xc_;
  ELdrDistanceCompareObjectType x10_;
  ELdrDistanceCompareDistanceType x14_;
  uint x18_;
  ELdrDistanceCompareDistanceType x1c_;
  float x20_;

  SLdrDistanceCompare();
  SLdrDistanceCompare(SLdrDistanceCompare&& other) = default;
  ~SLdrDistanceCompare() override;
  SLdrDistanceCompare& operator=(SLdrDistanceCompare&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDistanceCompare& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDistanceCompare& from, SLdrDistanceCompare& to);
  static SLdrDistanceCompare MakeCopy(const SLdrDistanceCompare& from);
};
CHECK_SIZEOF(SLdrDistanceCompare, 0x28);

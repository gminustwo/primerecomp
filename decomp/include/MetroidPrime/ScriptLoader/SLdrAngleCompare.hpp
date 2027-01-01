#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAngleCompareVector.hpp"

struct SLdrAngleCompare final : SGOComponentProperties {
  SLdrAngleCompareVector x8_;
  SLdrAngleCompareVector x14_;
  uint x20_;
  float x24_;
  bool x28_;
  bool x29_;

  SLdrAngleCompare();
  SLdrAngleCompare(SLdrAngleCompare&& other) = default;
  ~SLdrAngleCompare() override;
  SLdrAngleCompare& operator=(SLdrAngleCompare&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAngleCompare& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAngleCompare& from, SLdrAngleCompare& to);
  static SLdrAngleCompare MakeCopy(const SLdrAngleCompare& from);
};
CHECK_SIZEOF(SLdrAngleCompare, 0x30);

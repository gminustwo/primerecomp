#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimatedMeter final : SGOComponentProperties {
  CDataEnumValue x8_;
  CMayaSpline mSpline;
  uint x48_;
  uint x4c_;
  uint x50_;
  bool x54_;
  bool x55_;
  bool x56_;
  bool x57_;
  bool x58_;
  bool x59_;

  SLdrAnimatedMeter();
  SLdrAnimatedMeter(SLdrAnimatedMeter&& other) = default;
  ~SLdrAnimatedMeter() override;
  SLdrAnimatedMeter& operator=(SLdrAnimatedMeter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimatedMeter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimatedMeter& from, SLdrAnimatedMeter& to);
  static SLdrAnimatedMeter MakeCopy(const SLdrAnimatedMeter& from);
};
CHECK_SIZEOF(SLdrAnimatedMeter, 0x60);

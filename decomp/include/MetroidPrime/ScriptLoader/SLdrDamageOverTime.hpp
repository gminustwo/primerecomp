#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDamageTypeAmount.hpp"

struct SLdrDamageOverTime final {
  SLdrDamageTypeAmount mDamageTypeAmount;
  CMayaSpline mSpline;
  CDataEnumValue x50_;
  float x54_;
  int x58_;
  float x5c_;
  bool x60_;
  bool x61_;
  bool x62_;
  bool x63_;

  SLdrDamageOverTime();
  SLdrDamageOverTime(SLdrDamageOverTime&& other) = default;
  ~SLdrDamageOverTime();
  SLdrDamageOverTime& operator=(SLdrDamageOverTime&& other) = default;

  static void Load(SLdrDamageOverTime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDamageOverTime& from, SLdrDamageOverTime& to);
  static SLdrDamageOverTime MakeCopy(const SLdrDamageOverTime& from);
};
CHECK_SIZEOF(SLdrDamageOverTime, 0x68);

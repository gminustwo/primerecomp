#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRealNumber final : SGOComponentProperties {
  float x8_;
  bool xc_;

  SLdrRealNumber();
  SLdrRealNumber(SLdrRealNumber&& other) = default;
  ~SLdrRealNumber() override;
  SLdrRealNumber& operator=(SLdrRealNumber&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRealNumber& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRealNumber& from, SLdrRealNumber& to);
  static SLdrRealNumber MakeCopy(const SLdrRealNumber& from);
};
CHECK_SIZEOF(SLdrRealNumber, 0x10);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBlackboardRealNumber final : SGOComponentProperties {
  CDataEnumValue x8_;
  uint xc_;

  SLdrBlackboardRealNumber();
  SLdrBlackboardRealNumber(SLdrBlackboardRealNumber&& other) = default;
  ~SLdrBlackboardRealNumber() override;
  SLdrBlackboardRealNumber& operator=(SLdrBlackboardRealNumber&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBlackboardRealNumber& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBlackboardRealNumber& from, SLdrBlackboardRealNumber& to);
  static SLdrBlackboardRealNumber MakeCopy(const SLdrBlackboardRealNumber& from);
};
CHECK_SIZEOF(SLdrBlackboardRealNumber, 0x10);

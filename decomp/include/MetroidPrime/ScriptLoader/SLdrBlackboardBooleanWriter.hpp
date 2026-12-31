#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBlackboardBooleanWriter final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrBlackboardBooleanWriter();
  SLdrBlackboardBooleanWriter(SLdrBlackboardBooleanWriter&& other) = default;
  ~SLdrBlackboardBooleanWriter() override;
  SLdrBlackboardBooleanWriter& operator=(SLdrBlackboardBooleanWriter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBlackboardBooleanWriter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBlackboardBooleanWriter& from, SLdrBlackboardBooleanWriter& to);
  static SLdrBlackboardBooleanWriter MakeCopy(const SLdrBlackboardBooleanWriter& from);
};
CHECK_SIZEOF(SLdrBlackboardBooleanWriter, 0x10);

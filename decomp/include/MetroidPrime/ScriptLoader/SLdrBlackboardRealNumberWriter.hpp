#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBlackboardRealNumberWriter final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrBlackboardRealNumberWriter();
  SLdrBlackboardRealNumberWriter(SLdrBlackboardRealNumberWriter&& other) = default;
  ~SLdrBlackboardRealNumberWriter() override;
  SLdrBlackboardRealNumberWriter& operator=(SLdrBlackboardRealNumberWriter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBlackboardRealNumberWriter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBlackboardRealNumberWriter& from, SLdrBlackboardRealNumberWriter& to);
  static SLdrBlackboardRealNumberWriter MakeCopy(const SLdrBlackboardRealNumberWriter& from);
};
CHECK_SIZEOF(SLdrBlackboardRealNumberWriter, 0x10);

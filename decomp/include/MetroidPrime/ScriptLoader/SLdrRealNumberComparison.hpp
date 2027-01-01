#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRealNumberComparison final : SGOComponentProperties {
  ELdrRelationalOperator mRelationalOperator;

  SLdrRealNumberComparison();
  SLdrRealNumberComparison(SLdrRealNumberComparison&& other) = default;
  ~SLdrRealNumberComparison() override;
  SLdrRealNumberComparison& operator=(SLdrRealNumberComparison&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRealNumberComparison& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRealNumberComparison& from, SLdrRealNumberComparison& to);
  static SLdrRealNumberComparison MakeCopy(const SLdrRealNumberComparison& from);
};
CHECK_SIZEOF(SLdrRealNumberComparison, 0x10);

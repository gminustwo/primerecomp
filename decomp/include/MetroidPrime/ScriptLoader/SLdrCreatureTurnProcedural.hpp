#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

struct SLdrCreatureTurnProcedural final : SGOComponentProperties {
  SLdrMinMaxDouble mMinMaxDouble;
  float x10_;
  float x14_;

  SLdrCreatureTurnProcedural();
  SLdrCreatureTurnProcedural(SLdrCreatureTurnProcedural&& other) = default;
  ~SLdrCreatureTurnProcedural() override;
  SLdrCreatureTurnProcedural& operator=(SLdrCreatureTurnProcedural&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureTurnProcedural& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureTurnProcedural& from, SLdrCreatureTurnProcedural& to);
  static SLdrCreatureTurnProcedural MakeCopy(const SLdrCreatureTurnProcedural& from);
};
CHECK_SIZEOF(SLdrCreatureTurnProcedural, 0x18);

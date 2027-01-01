#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRealNumberFunction final : SGOComponentProperties {
  ELdrRealNumberFunctionType mRealNumberFunctionType;

  SLdrRealNumberFunction();
  SLdrRealNumberFunction(SLdrRealNumberFunction&& other) = default;
  ~SLdrRealNumberFunction() override;
  SLdrRealNumberFunction& operator=(SLdrRealNumberFunction&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRealNumberFunction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRealNumberFunction& from, SLdrRealNumberFunction& to);
  static SLdrRealNumberFunction MakeCopy(const SLdrRealNumberFunction& from);
};
CHECK_SIZEOF(SLdrRealNumberFunction, 0x10);

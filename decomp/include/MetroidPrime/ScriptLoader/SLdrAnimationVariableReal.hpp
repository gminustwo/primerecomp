#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimationVariableReal final : SGOComponentProperties {
  rstl::string x8_;
  uint x20_;

  SLdrAnimationVariableReal();
  SLdrAnimationVariableReal(SLdrAnimationVariableReal&& other) = default;
  ~SLdrAnimationVariableReal() override;
  SLdrAnimationVariableReal& operator=(SLdrAnimationVariableReal&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimationVariableReal& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimationVariableReal& from, SLdrAnimationVariableReal& to);
  static SLdrAnimationVariableReal MakeCopy(const SLdrAnimationVariableReal& from);
};
CHECK_SIZEOF(SLdrAnimationVariableReal, 0x28);

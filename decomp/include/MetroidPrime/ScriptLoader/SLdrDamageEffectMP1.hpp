#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDamageEffectMP1 final : SGOComponentProperties {
  SLdrDamageEffectMP1();
  SLdrDamageEffectMP1(SLdrDamageEffectMP1&& other) = default;
  ~SLdrDamageEffectMP1() override;
  SLdrDamageEffectMP1& operator=(SLdrDamageEffectMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDamageEffectMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDamageEffectMP1& from, SLdrDamageEffectMP1& to);
  static SLdrDamageEffectMP1 MakeCopy(const SLdrDamageEffectMP1& from);
};
CHECK_SIZEOF(SLdrDamageEffectMP1, 0x8);

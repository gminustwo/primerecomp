#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"

struct SLdrRadialDamageMP1 final : SGOComponentProperties {
  SLdrContactDamage_MP1Typedef mContactDamage;
  float mRadius;

  SLdrRadialDamageMP1();
  SLdrRadialDamageMP1(SLdrRadialDamageMP1&& other) = default;
  ~SLdrRadialDamageMP1() override;
  SLdrRadialDamageMP1& operator=(SLdrRadialDamageMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRadialDamageMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRadialDamageMP1& from, SLdrRadialDamageMP1& to);
  static SLdrRadialDamageMP1 MakeCopy(const SLdrRadialDamageMP1& from);
};
CHECK_SIZEOF(SLdrRadialDamageMP1, 0x38);

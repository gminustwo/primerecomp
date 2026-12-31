#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEffectProxyMP1 final : SGOComponentProperties {
  SLdrEffectProxyMP1();
  SLdrEffectProxyMP1(SLdrEffectProxyMP1&& other) = default;
  ~SLdrEffectProxyMP1() override;
  SLdrEffectProxyMP1& operator=(SLdrEffectProxyMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEffectProxyMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEffectProxyMP1& from, SLdrEffectProxyMP1& to);
  static SLdrEffectProxyMP1 MakeCopy(const SLdrEffectProxyMP1& from);
};
CHECK_SIZEOF(SLdrEffectProxyMP1, 0x8);

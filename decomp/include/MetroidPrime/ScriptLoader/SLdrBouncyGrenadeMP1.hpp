#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBouncyGrenadeMP1 final : SGOComponentProperties {
  SLdrBouncyGrenadeMP1();
  SLdrBouncyGrenadeMP1(SLdrBouncyGrenadeMP1&& other) = default;
  ~SLdrBouncyGrenadeMP1() override;
  SLdrBouncyGrenadeMP1& operator=(SLdrBouncyGrenadeMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBouncyGrenadeMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBouncyGrenadeMP1& from, SLdrBouncyGrenadeMP1& to);
  static SLdrBouncyGrenadeMP1 MakeCopy(const SLdrBouncyGrenadeMP1& from);
};
CHECK_SIZEOF(SLdrBouncyGrenadeMP1, 0x8);

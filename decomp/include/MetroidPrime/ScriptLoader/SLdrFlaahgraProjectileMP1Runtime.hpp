#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlaahgraProjectileMP1Runtime final : SGOComponentProperties {
  SLdrFlaahgraProjectileMP1Runtime();
  SLdrFlaahgraProjectileMP1Runtime(SLdrFlaahgraProjectileMP1Runtime&& other) = default;
  ~SLdrFlaahgraProjectileMP1Runtime() override;
  SLdrFlaahgraProjectileMP1Runtime& operator=(SLdrFlaahgraProjectileMP1Runtime&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFlaahgraProjectileMP1Runtime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlaahgraProjectileMP1Runtime& from, SLdrFlaahgraProjectileMP1Runtime& to);
  static SLdrFlaahgraProjectileMP1Runtime MakeCopy(const SLdrFlaahgraProjectileMP1Runtime& from);
};
CHECK_SIZEOF(SLdrFlaahgraProjectileMP1Runtime, 0x8);

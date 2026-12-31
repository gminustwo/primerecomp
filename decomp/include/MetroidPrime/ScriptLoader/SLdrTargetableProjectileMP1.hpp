#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTargetableProjectileMP1 final : SGOComponentProperties {
  SLdrTargetableProjectileMP1();
  SLdrTargetableProjectileMP1(SLdrTargetableProjectileMP1&& other) = default;
  ~SLdrTargetableProjectileMP1() override;
  SLdrTargetableProjectileMP1& operator=(SLdrTargetableProjectileMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTargetableProjectileMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetableProjectileMP1& from, SLdrTargetableProjectileMP1& to);
  static SLdrTargetableProjectileMP1 MakeCopy(const SLdrTargetableProjectileMP1& from);
};
CHECK_SIZEOF(SLdrTargetableProjectileMP1, 0x8);

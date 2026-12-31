#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrIceAttackProjectileMP1 final : SGOComponentProperties {
  SLdrIceAttackProjectileMP1();
  SLdrIceAttackProjectileMP1(SLdrIceAttackProjectileMP1&& other) = default;
  ~SLdrIceAttackProjectileMP1() override;
  SLdrIceAttackProjectileMP1& operator=(SLdrIceAttackProjectileMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrIceAttackProjectileMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIceAttackProjectileMP1& from, SLdrIceAttackProjectileMP1& to);
  static SLdrIceAttackProjectileMP1 MakeCopy(const SLdrIceAttackProjectileMP1& from);
};
CHECK_SIZEOF(SLdrIceAttackProjectileMP1, 0x8);

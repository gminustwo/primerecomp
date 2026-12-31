#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrEnergyProjectileMP1 final : SGOComponentProperties {
  SLdrEnergyProjectileMP1();
  SLdrEnergyProjectileMP1(SLdrEnergyProjectileMP1&& other) = default;
  ~SLdrEnergyProjectileMP1() override;
  SLdrEnergyProjectileMP1& operator=(SLdrEnergyProjectileMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEnergyProjectileMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEnergyProjectileMP1& from, SLdrEnergyProjectileMP1& to);
  static SLdrEnergyProjectileMP1 MakeCopy(const SLdrEnergyProjectileMP1& from);
};
CHECK_SIZEOF(SLdrEnergyProjectileMP1, 0x8);

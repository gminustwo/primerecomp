#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrElectricBeamProjectileMP1Runtime final : SGOComponentProperties {
  SLdrElectricBeamProjectileMP1Runtime();
  SLdrElectricBeamProjectileMP1Runtime(SLdrElectricBeamProjectileMP1Runtime&& other) = default;
  ~SLdrElectricBeamProjectileMP1Runtime() override;
  SLdrElectricBeamProjectileMP1Runtime& operator=(SLdrElectricBeamProjectileMP1Runtime&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrElectricBeamProjectileMP1Runtime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrElectricBeamProjectileMP1Runtime& from, SLdrElectricBeamProjectileMP1Runtime& to);
  static SLdrElectricBeamProjectileMP1Runtime MakeCopy(const SLdrElectricBeamProjectileMP1Runtime& from);
};
CHECK_SIZEOF(SLdrElectricBeamProjectileMP1Runtime, 0x8);

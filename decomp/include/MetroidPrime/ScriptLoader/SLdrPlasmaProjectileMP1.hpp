#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlasmaProjectileMP1 final : SGOComponentProperties {
  CObjectId x8_;

  SLdrPlasmaProjectileMP1();
  SLdrPlasmaProjectileMP1(SLdrPlasmaProjectileMP1&& other) = default;
  ~SLdrPlasmaProjectileMP1() override;
  SLdrPlasmaProjectileMP1& operator=(SLdrPlasmaProjectileMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlasmaProjectileMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlasmaProjectileMP1& from, SLdrPlasmaProjectileMP1& to);
  static SLdrPlasmaProjectileMP1 MakeCopy(const SLdrPlasmaProjectileMP1& from);
};
CHECK_SIZEOF(SLdrPlasmaProjectileMP1, 0x18);

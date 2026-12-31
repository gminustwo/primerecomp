#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPoisonProjectileMP1 final : SGOComponentProperties {
  SLdrPoisonProjectileMP1();
  SLdrPoisonProjectileMP1(SLdrPoisonProjectileMP1&& other) = default;
  ~SLdrPoisonProjectileMP1() override;
  SLdrPoisonProjectileMP1& operator=(SLdrPoisonProjectileMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPoisonProjectileMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPoisonProjectileMP1& from, SLdrPoisonProjectileMP1& to);
  static SLdrPoisonProjectileMP1 MakeCopy(const SLdrPoisonProjectileMP1& from);
};
CHECK_SIZEOF(SLdrPoisonProjectileMP1, 0x8);

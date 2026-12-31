#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMissileTargetMP1 final : SGOComponentProperties {
  SLdrMissileTargetMP1();
  SLdrMissileTargetMP1(SLdrMissileTargetMP1&& other) = default;
  ~SLdrMissileTargetMP1() override;
  SLdrMissileTargetMP1& operator=(SLdrMissileTargetMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMissileTargetMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMissileTargetMP1& from, SLdrMissileTargetMP1& to);
  static SLdrMissileTargetMP1 MakeCopy(const SLdrMissileTargetMP1& from);
};
CHECK_SIZEOF(SLdrMissileTargetMP1, 0x8);

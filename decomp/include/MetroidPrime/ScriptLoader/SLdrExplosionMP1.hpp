#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrExplosionMP1 final : SGOComponentProperties {
  SLdrExplosionMP1();
  SLdrExplosionMP1(SLdrExplosionMP1&& other) = default;
  ~SLdrExplosionMP1() override;
  SLdrExplosionMP1& operator=(SLdrExplosionMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrExplosionMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrExplosionMP1& from, SLdrExplosionMP1& to);
  static SLdrExplosionMP1 MakeCopy(const SLdrExplosionMP1& from);
};
CHECK_SIZEOF(SLdrExplosionMP1, 0x8);

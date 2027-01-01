#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrProjectileIntersectionHint final : SGOComponentProperties {
  CVector3f x8_;

  SLdrProjectileIntersectionHint();
  SLdrProjectileIntersectionHint(SLdrProjectileIntersectionHint&& other) = default;
  ~SLdrProjectileIntersectionHint() override;
  SLdrProjectileIntersectionHint& operator=(SLdrProjectileIntersectionHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrProjectileIntersectionHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileIntersectionHint& from, SLdrProjectileIntersectionHint& to);
  static SLdrProjectileIntersectionHint MakeCopy(const SLdrProjectileIntersectionHint& from);
};
CHECK_SIZEOF(SLdrProjectileIntersectionHint, 0x18);

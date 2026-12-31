#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrProjectileEffectData final {
  CObjectId x0_;
  bool x10_;

  SLdrProjectileEffectData();
  SLdrProjectileEffectData(SLdrProjectileEffectData&& other) = default;
  ~SLdrProjectileEffectData();
  SLdrProjectileEffectData& operator=(SLdrProjectileEffectData&& other) = default;

  static void Load(SLdrProjectileEffectData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileEffectData& from, SLdrProjectileEffectData& to);
  static SLdrProjectileEffectData MakeCopy(const SLdrProjectileEffectData& from);
};
CHECK_SIZEOF(SLdrProjectileEffectData, 0x14);

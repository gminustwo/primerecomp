#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrProjectileConstraints final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;
  float x14_;

  SLdrProjectileConstraints();
  SLdrProjectileConstraints(SLdrProjectileConstraints&& other) = default;
  ~SLdrProjectileConstraints();
  SLdrProjectileConstraints& operator=(SLdrProjectileConstraints&& other) = default;

  static void Load(SLdrProjectileConstraints& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileConstraints& from, SLdrProjectileConstraints& to);
  static SLdrProjectileConstraints MakeCopy(const SLdrProjectileConstraints& from);
};
CHECK_SIZEOF(SLdrProjectileConstraints, 0x18);

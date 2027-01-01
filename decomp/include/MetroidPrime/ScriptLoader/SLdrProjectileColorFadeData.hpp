#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrProjectileColorFadeData final {
  CColor4f x0_;
  CColor4f x10_;
  CColor4f x20_;
  float x30_;
  float x34_;
  bool x38_;
  bool x39_;
  bool x3a_;

  SLdrProjectileColorFadeData();
  SLdrProjectileColorFadeData(SLdrProjectileColorFadeData&& other) = default;
  ~SLdrProjectileColorFadeData();
  SLdrProjectileColorFadeData& operator=(SLdrProjectileColorFadeData&& other) = default;

  static void Load(SLdrProjectileColorFadeData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileColorFadeData& from, SLdrProjectileColorFadeData& to);
  static SLdrProjectileColorFadeData MakeCopy(const SLdrProjectileColorFadeData& from);
};
CHECK_SIZEOF(SLdrProjectileColorFadeData, 0x3c);

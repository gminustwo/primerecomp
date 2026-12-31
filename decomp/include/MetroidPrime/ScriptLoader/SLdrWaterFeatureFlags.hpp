#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWaterFeatureFlags final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;
  bool x4_;
  bool x5_;
  bool x6_;
  bool x7_;
  bool x8_;
  bool x9_;
  bool xa_;

  SLdrWaterFeatureFlags();
  SLdrWaterFeatureFlags(SLdrWaterFeatureFlags&& other) = default;
  ~SLdrWaterFeatureFlags();
  SLdrWaterFeatureFlags& operator=(SLdrWaterFeatureFlags&& other) = default;

  static void Load(SLdrWaterFeatureFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterFeatureFlags& from, SLdrWaterFeatureFlags& to);
  static SLdrWaterFeatureFlags MakeCopy(const SLdrWaterFeatureFlags& from);
};
CHECK_SIZEOF(SLdrWaterFeatureFlags, 0xb);

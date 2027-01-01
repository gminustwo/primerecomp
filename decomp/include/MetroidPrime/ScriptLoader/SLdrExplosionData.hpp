#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrExplosionData final {
  CObjectId x0_;
  CObjectId x10_;
  CColor4f x20_;
  bool x30_;
  bool x31_;
  bool x32_;
  bool x33_;
  bool x34_;
  bool x35_;

  SLdrExplosionData();
  SLdrExplosionData(SLdrExplosionData&& other) = default;
  ~SLdrExplosionData();
  SLdrExplosionData& operator=(SLdrExplosionData&& other) = default;

  static void Load(SLdrExplosionData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrExplosionData& from, SLdrExplosionData& to);
  static SLdrExplosionData MakeCopy(const SLdrExplosionData& from);
};
CHECK_SIZEOF(SLdrExplosionData, 0x38);

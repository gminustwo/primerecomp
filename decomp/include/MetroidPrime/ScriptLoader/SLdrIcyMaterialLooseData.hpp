#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrIcyMaterialLooseData final {
  CObjectId x0_;
  CObjectId x10_;

  SLdrIcyMaterialLooseData();
  SLdrIcyMaterialLooseData(SLdrIcyMaterialLooseData&& other) = default;
  ~SLdrIcyMaterialLooseData();
  SLdrIcyMaterialLooseData& operator=(SLdrIcyMaterialLooseData&& other) = default;

  static void Load(SLdrIcyMaterialLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIcyMaterialLooseData& from, SLdrIcyMaterialLooseData& to);
  static SLdrIcyMaterialLooseData MakeCopy(const SLdrIcyMaterialLooseData& from);
};
CHECK_SIZEOF(SLdrIcyMaterialLooseData, 0x20);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrXRayModelMaterialData final {
  CObjectId x0_;

  SLdrXRayModelMaterialData();
  SLdrXRayModelMaterialData(SLdrXRayModelMaterialData&& other) = default;
  ~SLdrXRayModelMaterialData();
  SLdrXRayModelMaterialData& operator=(SLdrXRayModelMaterialData&& other) = default;

  static void Load(SLdrXRayModelMaterialData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrXRayModelMaterialData& from, SLdrXRayModelMaterialData& to);
  static SLdrXRayModelMaterialData MakeCopy(const SLdrXRayModelMaterialData& from);
};
CHECK_SIZEOF(SLdrXRayModelMaterialData, 0x10);

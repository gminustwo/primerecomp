#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAshMaterialLooseData final {
  CObjectId x0_;

  SLdrAshMaterialLooseData();
  SLdrAshMaterialLooseData(SLdrAshMaterialLooseData&& other) = default;
  ~SLdrAshMaterialLooseData();
  SLdrAshMaterialLooseData& operator=(SLdrAshMaterialLooseData&& other) = default;

  static void Load(SLdrAshMaterialLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAshMaterialLooseData& from, SLdrAshMaterialLooseData& to);
  static SLdrAshMaterialLooseData MakeCopy(const SLdrAshMaterialLooseData& from);
};
CHECK_SIZEOF(SLdrAshMaterialLooseData, 0x10);

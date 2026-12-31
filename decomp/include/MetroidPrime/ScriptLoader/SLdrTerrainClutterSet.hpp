#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTerrainClutterDescription.hpp"

struct SLdrTerrainClutterSet final {
  TSLdrVector< SLdrTerrainClutterDescription > x0_;

  SLdrTerrainClutterSet();
  SLdrTerrainClutterSet(SLdrTerrainClutterSet&& other) = default;
  ~SLdrTerrainClutterSet();
  SLdrTerrainClutterSet& operator=(SLdrTerrainClutterSet&& other) = default;

  static void Load(SLdrTerrainClutterSet& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTerrainClutterSet& from, SLdrTerrainClutterSet& to);
  static SLdrTerrainClutterSet MakeCopy(const SLdrTerrainClutterSet& from);
};
CHECK_SIZEOF(SLdrTerrainClutterSet, 0x28);

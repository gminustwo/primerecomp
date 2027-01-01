#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTerrainClutterDescription final {
  CObjectId x0_;
  float x10_;
  float x14_;
  float x18_;

  SLdrTerrainClutterDescription();
  SLdrTerrainClutterDescription(SLdrTerrainClutterDescription&& other) = default;
  ~SLdrTerrainClutterDescription();
  SLdrTerrainClutterDescription& operator=(SLdrTerrainClutterDescription&& other) = default;

  static void Load(SLdrTerrainClutterDescription& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTerrainClutterDescription& from, SLdrTerrainClutterDescription& to);
  static SLdrTerrainClutterDescription MakeCopy(const SLdrTerrainClutterDescription& from);
};
CHECK_SIZEOF(SLdrTerrainClutterDescription, 0x1c);

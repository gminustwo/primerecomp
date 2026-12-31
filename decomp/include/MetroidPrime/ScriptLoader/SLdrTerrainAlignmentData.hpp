#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTerrainAlignmentData final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;
  bool x14_;

  SLdrTerrainAlignmentData();
  SLdrTerrainAlignmentData(SLdrTerrainAlignmentData&& other) = default;
  ~SLdrTerrainAlignmentData();
  SLdrTerrainAlignmentData& operator=(SLdrTerrainAlignmentData&& other) = default;

  static void Load(SLdrTerrainAlignmentData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTerrainAlignmentData& from, SLdrTerrainAlignmentData& to);
  static SLdrTerrainAlignmentData MakeCopy(const SLdrTerrainAlignmentData& from);
};
CHECK_SIZEOF(SLdrTerrainAlignmentData, 0x18);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"

struct SLdrTerrainAlignment final : SGOComponentProperties {
  SLdrCollisionFilters x8_;
  SLdrCollisionFilters x1e_;
  float x34_;
  uint x38_;
  ELdrTerrainAlignmentSurfaceType mTerrainAlignmentSurfaceType;
  ELdrTerrainAlignmentRotationTarget mTerrainAlignmentRotationTarget;
  float x44_;
  float x48_;
  float x4c_;
  float x50_;
  bool x54_;
  bool x55_;
  bool x56_;
  bool x57_;
  bool x58_;

  SLdrTerrainAlignment();
  SLdrTerrainAlignment(SLdrTerrainAlignment&& other) = default;
  ~SLdrTerrainAlignment() override;
  SLdrTerrainAlignment& operator=(SLdrTerrainAlignment&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTerrainAlignment& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTerrainAlignment& from, SLdrTerrainAlignment& to);
  static SLdrTerrainAlignment MakeCopy(const SLdrTerrainAlignment& from);
};
CHECK_SIZEOF(SLdrTerrainAlignment, 0x60);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionFlags.hpp"

struct SLdrNavigationMeshDynamicObstruction final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x8_;
  SLdrPathFindRegionFlags mPathFindRegionFlags;
  ELdrPathFindObstructionType mPathFindObstructionType;
  float x40_;
  float x44_;
  bool x48_;
  bool x49_;
  bool x4a_;

  SLdrNavigationMeshDynamicObstruction();
  SLdrNavigationMeshDynamicObstruction(SLdrNavigationMeshDynamicObstruction&& other) = default;
  ~SLdrNavigationMeshDynamicObstruction() override;
  SLdrNavigationMeshDynamicObstruction& operator=(SLdrNavigationMeshDynamicObstruction&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrNavigationMeshDynamicObstruction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNavigationMeshDynamicObstruction& from, SLdrNavigationMeshDynamicObstruction& to);
  static SLdrNavigationMeshDynamicObstruction MakeCopy(const SLdrNavigationMeshDynamicObstruction& from);
};
CHECK_SIZEOF(SLdrNavigationMeshDynamicObstruction, 0x50);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionFlags.hpp"

struct SLdrNavigationMeshDock final : SGOComponentProperties {
  SLdrPathFindRegionFlags mPathFindRegionFlags;
  float x14_;
  float x18_;
  float x1c_;
  bool x20_;
  bool x21_;

  SLdrNavigationMeshDock();
  SLdrNavigationMeshDock(SLdrNavigationMeshDock&& other) = default;
  ~SLdrNavigationMeshDock() override;
  SLdrNavigationMeshDock& operator=(SLdrNavigationMeshDock&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrNavigationMeshDock& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNavigationMeshDock& from, SLdrNavigationMeshDock& to);
  static SLdrNavigationMeshDock MakeCopy(const SLdrNavigationMeshDock& from);
};
CHECK_SIZEOF(SLdrNavigationMeshDock, 0x28);

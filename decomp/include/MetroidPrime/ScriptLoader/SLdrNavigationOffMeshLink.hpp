#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionFlags.hpp"

struct SLdrNavigationOffMeshLink final : SGOComponentProperties {
  SLdrPathFindRegionFlags mPathFindRegionFlags;
  float x14_;
  float x18_;
  uint x1c_;
  bool x20_;

  SLdrNavigationOffMeshLink();
  SLdrNavigationOffMeshLink(SLdrNavigationOffMeshLink&& other) = default;
  ~SLdrNavigationOffMeshLink() override;
  SLdrNavigationOffMeshLink& operator=(SLdrNavigationOffMeshLink&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrNavigationOffMeshLink& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNavigationOffMeshLink& from, SLdrNavigationOffMeshLink& to);
  static SLdrNavigationOffMeshLink MakeCopy(const SLdrNavigationOffMeshLink& from);
};
CHECK_SIZEOF(SLdrNavigationOffMeshLink, 0x28);

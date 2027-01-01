#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionFlags.hpp"

struct SLdrNavigationPathPointOffMeshLink final : SGOComponentProperties {
  SLdrPathFindRegionFlags mPathFindRegionFlags;
  float x14_;

  SLdrNavigationPathPointOffMeshLink();
  SLdrNavigationPathPointOffMeshLink(SLdrNavigationPathPointOffMeshLink&& other) = default;
  ~SLdrNavigationPathPointOffMeshLink() override;
  SLdrNavigationPathPointOffMeshLink& operator=(SLdrNavigationPathPointOffMeshLink&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrNavigationPathPointOffMeshLink& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNavigationPathPointOffMeshLink& from, SLdrNavigationPathPointOffMeshLink& to);
  static SLdrNavigationPathPointOffMeshLink MakeCopy(const SLdrNavigationPathPointOffMeshLink& from);
};
CHECK_SIZEOF(SLdrNavigationPathPointOffMeshLink, 0x18);

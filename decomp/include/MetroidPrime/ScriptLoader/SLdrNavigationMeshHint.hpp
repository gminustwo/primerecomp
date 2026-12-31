#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindCreatureFilterFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionFlags.hpp"

struct SLdrNavigationMeshHint final : SGOComponentProperties {
  SLdrPathFindRegionFlags x8_;
  SLdrPathFindCreatureFilterFlags mPathFindCreatureFilterFlags;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x20_;
  SLdrPathFindRegionFlags x48_;
  ELdrPathFindObstructionType mPathFindObstructionType;
  bool x58_;
  bool x59_;
  bool x5a_;
  bool x5b_;

  SLdrNavigationMeshHint();
  SLdrNavigationMeshHint(SLdrNavigationMeshHint&& other) = default;
  ~SLdrNavigationMeshHint() override;
  SLdrNavigationMeshHint& operator=(SLdrNavigationMeshHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrNavigationMeshHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNavigationMeshHint& from, SLdrNavigationMeshHint& to);
  static SLdrNavigationMeshHint MakeCopy(const SLdrNavigationMeshHint& from);
};
CHECK_SIZEOF(SLdrNavigationMeshHint, 0x60);

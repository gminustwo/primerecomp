#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindCreatureFilterFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindObstructionFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionFlags.hpp"

struct SLdrPathFindRegionParameters final {
  SLdrPathFindRegionFlags mPathFindRegionFlags;
  SLdrPathFindCreatureFilterFlags mPathFindCreatureFilterFlags;
  SLdrPathFindObstructionFlags x11_;
  SLdrPathFindObstructionFlags x16_;
  float x1c_;
  float x20_;
  float x24_;
  float x28_;
  float x2c_;
  float x30_;
  float x34_;
  float x38_;
  float x3c_;
  float x40_;
  ELdrPathFindBuilderType mPathFindBuilderType;
  float x48_;
  float x4c_;

  SLdrPathFindRegionParameters();
  SLdrPathFindRegionParameters(SLdrPathFindRegionParameters&& other) = default;
  ~SLdrPathFindRegionParameters();
  SLdrPathFindRegionParameters& operator=(SLdrPathFindRegionParameters&& other) = default;

  static void Load(SLdrPathFindRegionParameters& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathFindRegionParameters& from, SLdrPathFindRegionParameters& to);
  static SLdrPathFindRegionParameters MakeCopy(const SLdrPathFindRegionParameters& from);
};
CHECK_SIZEOF(SLdrPathFindRegionParameters, 0x50);

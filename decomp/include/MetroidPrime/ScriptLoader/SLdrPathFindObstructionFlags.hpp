#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPathFindObstructionFlags final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;
  bool x4_;

  SLdrPathFindObstructionFlags();
  SLdrPathFindObstructionFlags(SLdrPathFindObstructionFlags&& other) = default;
  ~SLdrPathFindObstructionFlags();
  SLdrPathFindObstructionFlags& operator=(SLdrPathFindObstructionFlags&& other) = default;

  static void Load(SLdrPathFindObstructionFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathFindObstructionFlags& from, SLdrPathFindObstructionFlags& to);
  static SLdrPathFindObstructionFlags MakeCopy(const SLdrPathFindObstructionFlags& from);
};
CHECK_SIZEOF(SLdrPathFindObstructionFlags, 0x5);

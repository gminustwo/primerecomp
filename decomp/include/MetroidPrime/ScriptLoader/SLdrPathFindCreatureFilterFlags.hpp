#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPathFindCreatureFilterFlags final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;
  bool x4_;
  bool x5_;
  bool x6_;
  bool x7_;

  SLdrPathFindCreatureFilterFlags();
  SLdrPathFindCreatureFilterFlags(SLdrPathFindCreatureFilterFlags&& other) = default;
  ~SLdrPathFindCreatureFilterFlags();
  SLdrPathFindCreatureFilterFlags& operator=(SLdrPathFindCreatureFilterFlags&& other) = default;

  static void Load(SLdrPathFindCreatureFilterFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathFindCreatureFilterFlags& from, SLdrPathFindCreatureFilterFlags& to);
  static SLdrPathFindCreatureFilterFlags MakeCopy(const SLdrPathFindCreatureFilterFlags& from);
};
CHECK_SIZEOF(SLdrPathFindCreatureFilterFlags, 0x8);

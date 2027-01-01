#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCollisionOrientations final {
  bool x0_;
  bool x1_;
  bool x2_;

  SLdrCollisionOrientations();
  SLdrCollisionOrientations(SLdrCollisionOrientations&& other) = default;
  ~SLdrCollisionOrientations();
  SLdrCollisionOrientations& operator=(SLdrCollisionOrientations&& other) = default;

  static void Load(SLdrCollisionOrientations& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionOrientations& from, SLdrCollisionOrientations& to);
  static SLdrCollisionOrientations MakeCopy(const SLdrCollisionOrientations& from);
};
CHECK_SIZEOF(SLdrCollisionOrientations, 0x3);

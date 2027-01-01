#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBehaviour_MP1Typedef final {
  int mBehavior;

  SLdrBehaviour_MP1Typedef();
  SLdrBehaviour_MP1Typedef(SLdrBehaviour_MP1Typedef&& other) = default;
  ~SLdrBehaviour_MP1Typedef();
  SLdrBehaviour_MP1Typedef& operator=(SLdrBehaviour_MP1Typedef&& other) = default;

  static void Load(SLdrBehaviour_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBehaviour_MP1Typedef& from, SLdrBehaviour_MP1Typedef& to);
  static SLdrBehaviour_MP1Typedef MakeCopy(const SLdrBehaviour_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrBehaviour_MP1Typedef, 0x4);

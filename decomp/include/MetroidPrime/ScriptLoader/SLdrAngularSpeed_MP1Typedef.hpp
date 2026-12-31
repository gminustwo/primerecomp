#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAngularSpeed_MP1Typedef final {
  float mAnglePerSecond;
  bool mOverride;

  SLdrAngularSpeed_MP1Typedef();
  SLdrAngularSpeed_MP1Typedef(SLdrAngularSpeed_MP1Typedef&& other) = default;
  ~SLdrAngularSpeed_MP1Typedef();
  SLdrAngularSpeed_MP1Typedef& operator=(SLdrAngularSpeed_MP1Typedef&& other) = default;

  static void Load(SLdrAngularSpeed_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAngularSpeed_MP1Typedef& from, SLdrAngularSpeed_MP1Typedef& to);
  static SLdrAngularSpeed_MP1Typedef MakeCopy(const SLdrAngularSpeed_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrAngularSpeed_MP1Typedef, 0x8);

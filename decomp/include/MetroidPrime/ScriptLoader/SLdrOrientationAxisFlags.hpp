#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrOrientationAxisFlags final {
  bool mX;
  bool mY;
  bool mZ;

  SLdrOrientationAxisFlags();
  SLdrOrientationAxisFlags(SLdrOrientationAxisFlags&& other) = default;
  ~SLdrOrientationAxisFlags();
  SLdrOrientationAxisFlags& operator=(SLdrOrientationAxisFlags&& other) = default;

  static void Load(SLdrOrientationAxisFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOrientationAxisFlags& from, SLdrOrientationAxisFlags& to);
  static SLdrOrientationAxisFlags MakeCopy(const SLdrOrientationAxisFlags& from);
};
CHECK_SIZEOF(SLdrOrientationAxisFlags, 0x3);

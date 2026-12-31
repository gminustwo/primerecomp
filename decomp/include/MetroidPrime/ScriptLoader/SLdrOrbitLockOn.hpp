#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrOrbitLockOn final {
  CColor4f x0_;
  CMayaSpline mSpline;
  bool x48_;

  SLdrOrbitLockOn();
  SLdrOrbitLockOn(SLdrOrbitLockOn&& other) = default;
  ~SLdrOrbitLockOn();
  SLdrOrbitLockOn& operator=(SLdrOrbitLockOn&& other) = default;

  static void Load(SLdrOrbitLockOn& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOrbitLockOn& from, SLdrOrbitLockOn& to);
  static SLdrOrbitLockOn MakeCopy(const SLdrOrbitLockOn& from);
};
CHECK_SIZEOF(SLdrOrbitLockOn, 0x50);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrMirvMissileCameraShakeData_MP1Typedef final {
  SLdrVector_MP1Typedef x0_;
  SLdrVector_MP1Typedef xc_;
  float x18_;
  bool x1c_;
  bool x1d_;

  SLdrMirvMissileCameraShakeData_MP1Typedef();
  SLdrMirvMissileCameraShakeData_MP1Typedef(SLdrMirvMissileCameraShakeData_MP1Typedef&& other) = default;
  ~SLdrMirvMissileCameraShakeData_MP1Typedef();
  SLdrMirvMissileCameraShakeData_MP1Typedef& operator=(SLdrMirvMissileCameraShakeData_MP1Typedef&& other) = default;

  static void Load(SLdrMirvMissileCameraShakeData_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMirvMissileCameraShakeData_MP1Typedef& from, SLdrMirvMissileCameraShakeData_MP1Typedef& to);
  static SLdrMirvMissileCameraShakeData_MP1Typedef MakeCopy(const SLdrMirvMissileCameraShakeData_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrMirvMissileCameraShakeData_MP1Typedef, 0x20);

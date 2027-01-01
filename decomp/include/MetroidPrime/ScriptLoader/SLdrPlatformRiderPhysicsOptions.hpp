#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlatformRiderPhysicsOptions final {
  rstl::rc_ptr< STypedefInterfaceProperties > x0_;
  bool mKeepSidewaysMomentum;
  bool mKeepUpwardMomentum;
  bool mKeepDownwardMomentum;

  SLdrPlatformRiderPhysicsOptions();
  SLdrPlatformRiderPhysicsOptions(SLdrPlatformRiderPhysicsOptions&& other) = default;
  ~SLdrPlatformRiderPhysicsOptions();
  SLdrPlatformRiderPhysicsOptions& operator=(SLdrPlatformRiderPhysicsOptions&& other) = default;

  static void Load(SLdrPlatformRiderPhysicsOptions& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlatformRiderPhysicsOptions& from, SLdrPlatformRiderPhysicsOptions& to);
  static SLdrPlatformRiderPhysicsOptions MakeCopy(const SLdrPlatformRiderPhysicsOptions& from);
};
CHECK_SIZEOF(SLdrPlatformRiderPhysicsOptions, 0x18);

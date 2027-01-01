#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPhysicsLandedThisFrameData final {
  ELdrPhysicsLandedThisFrameComparisonType mPhysicsLandedThisFrameComparisonType;
  float mFallSpeed;
  bool mCompareFallSpeed;

  SLdrPhysicsLandedThisFrameData();
  SLdrPhysicsLandedThisFrameData(SLdrPhysicsLandedThisFrameData&& other) = default;
  ~SLdrPhysicsLandedThisFrameData();
  SLdrPhysicsLandedThisFrameData& operator=(SLdrPhysicsLandedThisFrameData&& other) = default;

  static void Load(SLdrPhysicsLandedThisFrameData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhysicsLandedThisFrameData& from, SLdrPhysicsLandedThisFrameData& to);
  static SLdrPhysicsLandedThisFrameData MakeCopy(const SLdrPhysicsLandedThisFrameData& from);
};
CHECK_SIZEOF(SLdrPhysicsLandedThisFrameData, 0xc);

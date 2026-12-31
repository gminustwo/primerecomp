#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrExplosionData.hpp"

struct SLdrProjectileBounceData final {
  SLdrExplosionData mExplosionData;
  CVector3f mVelocity;
  int mMaxBounces;
  float mGravity;
  float mRestitution;
  float mKineticFriction;
  ELdrOriginatorVelocityOptions mOriginatorVelocityOptions;
  bool mReflectVelocity;
  bool mSetVelocity;
  bool mBounceOffFloors;
  bool mBounceOffWalls;
  bool mBounceOffCeilings;
  bool x5d_;
  bool mClearMover;

  SLdrProjectileBounceData();
  SLdrProjectileBounceData(SLdrProjectileBounceData&& other) = default;
  ~SLdrProjectileBounceData();
  SLdrProjectileBounceData& operator=(SLdrProjectileBounceData&& other) = default;

  static void Load(SLdrProjectileBounceData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileBounceData& from, SLdrProjectileBounceData& to);
  static SLdrProjectileBounceData MakeCopy(const SLdrProjectileBounceData& from);
};
CHECK_SIZEOF(SLdrProjectileBounceData, 0x60);

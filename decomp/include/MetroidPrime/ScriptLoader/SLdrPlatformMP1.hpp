#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealth_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrPlatformMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mCollisionExtent;
  SLdrVector_MP1Typedef mCollisionOffset;
  CObjectId mModel;
  SLdrAnimSet_MP1Typedef mAnimSet;
  CObjectId mDcln;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrHealth_MP1Typedef mHealth;
  SLdrVulnerability_MP1Typedef mVulnerability;
  float mSpeed;
  float mXrayAlpha;
  int mMaxRainSplashes;
  int mRainGenRate;
  float x1f8_;
  ELdrReceiveDecal mReceiveDecal;
  bool mDetectCollision;
  bool mRainSplashes;
  bool x1ff_;
  bool x200_;
  bool x201_;
  bool x202_;
  bool x203_;
  bool x204_;
  bool x205_;
  bool x206_;

  SLdrPlatformMP1();
  SLdrPlatformMP1(SLdrPlatformMP1&& other) = default;
  ~SLdrPlatformMP1() override;
  SLdrPlatformMP1& operator=(SLdrPlatformMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlatformMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlatformMP1& from, SLdrPlatformMP1& to);
  static SLdrPlatformMP1 MakeCopy(const SLdrPlatformMP1& from);
};
CHECK_SIZEOF(SLdrPlatformMP1, 0x208);

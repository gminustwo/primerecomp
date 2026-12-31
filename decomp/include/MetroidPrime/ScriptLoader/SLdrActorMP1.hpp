#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealth_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMapInfo_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrActorMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mCollisionExtent;
  SLdrVector_MP1Typedef mCollisionOffset;
  CObjectId mModel;
  SLdrAnimSet_MP1Typedef mAnimSet;
  SLdrHealth_MP1Typedef mHealth;
  SLdrVulnerability_MP1Typedef mVulnerability;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrMapInfo_MP1Typedef mMapInfo;
  SLdrMinMaxDouble x1f0_;
  SLdrMinMaxDouble x1f8_;
  float mMass;
  float mZMomentum;
  ELdrReceiveDecal mReceiveDecal;
  int mShaderIdx;
  float mXrayAlpha;
  ELdrReceiveShadowDecal_MP1Enum mReceiveShadowDecal;
  float x218_;
  bool x21c_;
  bool x21d_;
  bool x21e_;
  bool mLooping;
  bool mImmovable;
  bool mSolid;
  bool mCameraPassthrough;
  bool x223_;
  bool mNoThermalHotZ;
  bool x225_;
  bool x226_;
  bool mScaleAdvancementDelta;
  bool mMaterialFlag54;
  bool x229_;
  bool x22a_;
  bool x22b_;
  bool x22c_;
  bool x22d_;
  bool x22e_;

  SLdrActorMP1();
  SLdrActorMP1(SLdrActorMP1&& other) = default;
  ~SLdrActorMP1() override;
  SLdrActorMP1& operator=(SLdrActorMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrActorMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorMP1& from, SLdrActorMP1& to);
  static SLdrActorMP1 MakeCopy(const SLdrActorMP1& from);
};
CHECK_SIZEOF(SLdrActorMP1, 0x230);

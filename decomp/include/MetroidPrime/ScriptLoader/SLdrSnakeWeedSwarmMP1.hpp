#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"

struct SLdrSnakeWeedSwarmMP1 final : SGOComponentProperties {
  SLdrAnimSet_MP1Typedef mAnimSet;
  CObjectId mSfxId1;
  CObjectId mSfxId2;
  CObjectId mSfxId3;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrContactDamage_MP1Typedef mContactDamage;
  float x188_;
  float mSpacing;
  float mHeight;
  float mVariance;
  float mWeaponDamageRadius;
  float mMaxPlayerDistance;
  float mLoweredTime;
  float mLoweredTimeVariation;
  float mMaxDepth;
  float mSpeed;
  float mSpeedVariation;
  float mSlopeAngle;
  float mScaleMin;
  float mScaleMax;
  float mDistanceBelowGround;
  float x1c4_;

  SLdrSnakeWeedSwarmMP1();
  SLdrSnakeWeedSwarmMP1(SLdrSnakeWeedSwarmMP1&& other) = default;
  ~SLdrSnakeWeedSwarmMP1() override;
  SLdrSnakeWeedSwarmMP1& operator=(SLdrSnakeWeedSwarmMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSnakeWeedSwarmMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSnakeWeedSwarmMP1& from, SLdrSnakeWeedSwarmMP1& to);
  static SLdrSnakeWeedSwarmMP1 MakeCopy(const SLdrSnakeWeedSwarmMP1& from);
};
CHECK_SIZEOF(SLdrSnakeWeedSwarmMP1, 0x1c8);

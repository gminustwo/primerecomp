#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

struct SLdrFishCloudMP1 final : SGOComponentProperties {
  CObjectId mModel;
  SLdrAnimSet_MP1Typedef mAnimSet;
  SLdrColor_MP1Typedef mColor;
  CObjectId mPart1;
  CObjectId mPart2;
  CObjectId mPart3;
  CObjectId mPart4;
  CObjectId mDeathSfx;
  SLdrMinMaxDouble xb8_;
  SLdrMinMaxDouble xc0_;
  SLdrMinMaxDouble xc8_;
  float xd0_;
  float mNumBoids;
  float mSpeed;
  float xdc_;
  float mSeparationRadius;
  float mCohesionMagnitude;
  float mAlignmentWeight;
  float mSeparationMagnitude;
  float mWeaponRepelMagnitude;
  float mPlayerRepelMagnitude;
  float mContainmentMagnitude;
  float mScatterVel;
  float mMaxScatterAngle;
  float mWeaponRepelDampingSpeed;
  float mPlayerRepelDampingSpeed;
  float mContainmentRadius;
  int mUpdateShift;
  float mWeaponKillRadius;
  int mPartCount1;
  uint mPartCount2;
  uint mPartCount3;
  uint mPartCount4;
  float x128_;
  float x12c_;
  float x130_;
  float x134_;
  float x138_;
  float x13c_;
  float x140_;
  float x144_;
  bool mKillable;
  bool mRepelFromThreats;
  bool mHotInThermal;
  bool x14b_;
  bool x14c_;
  bool x14d_;
  bool x14e_;

  SLdrFishCloudMP1();
  SLdrFishCloudMP1(SLdrFishCloudMP1&& other) = default;
  ~SLdrFishCloudMP1() override;
  SLdrFishCloudMP1& operator=(SLdrFishCloudMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFishCloudMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFishCloudMP1& from, SLdrFishCloudMP1& to);
  static SLdrFishCloudMP1 MakeCopy(const SLdrFishCloudMP1& from);
};
CHECK_SIZEOF(SLdrFishCloudMP1, 0x150);

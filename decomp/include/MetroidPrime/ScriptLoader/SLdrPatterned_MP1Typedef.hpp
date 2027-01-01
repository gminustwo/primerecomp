#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealth_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrPatterned_MP1Typedef final {
  SLdrVector_MP1Typedef mBodyOrigin;
  CVector3f xc_;
  CObjectId mDeathSfx;
  SLdrAnimSet_MP1Typedef mAnimSet;
  CObjectId mStateMachineId;
  SLdrVector_MP1Typedef mParticle1Scale;
  rstl::string x88_;
  CObjectId mParticle1;
  CObjectId mElectric;
  SLdrVector_MP1Typedef mParticle2Scale;
  CObjectId mParticle2;
  CObjectId mIceShatterSfx;
  SLdrContactDamage_MP1Typedef mContactDamage;
  SLdrHealth_MP1Typedef mHealth;
  SLdrVulnerability_MP1Typedef mVulnerability;
  float mMass;
  float mSpeed;
  float mTurnSpeed;
  float mDetectionRange;
  float mDetectionHeightRange;
  float mDetectionAngle;
  float mMinAttackRange;
  float mMaxAttackRange;
  float mAverageAttackTime;
  float mAttackTimeVariation;
  float mLeashRadius;
  float mPlayerLeashRadius;
  float mPlayerLeashTime;
  float mDamageWaitTime;
  float mHalfExtent;
  float mHeight;
  float x1d4_;
  float x1d8_;
  float mStepUpHeight;
  float mXDamage;
  float mFrozenXDamage;
  float mXDamageDelay;
  float mIntoFreezeDur;
  float mOutOfFreezeDur;
  float mFreezeDur;
  int mPathfindingIndex;
  float mShadowStrength;
  bool x200_;
  bool x201_;
  bool x202_;
  bool x203_;
  bool mActive;
  bool x205_;
  bool x206_;
  bool x207_;
  bool x208_;
  bool x209_;

  SLdrPatterned_MP1Typedef();
  SLdrPatterned_MP1Typedef(SLdrPatterned_MP1Typedef&& other) = default;
  ~SLdrPatterned_MP1Typedef();
  SLdrPatterned_MP1Typedef& operator=(SLdrPatterned_MP1Typedef&& other) = default;

  static void Load(SLdrPatterned_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPatterned_MP1Typedef& from, SLdrPatterned_MP1Typedef& to);
  static SLdrPatterned_MP1Typedef MakeCopy(const SLdrPatterned_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrPatterned_MP1Typedef, 0x210);

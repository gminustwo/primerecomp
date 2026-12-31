#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrDebrisExtendedMP1 final : SGOComponentProperties {
  SLdrColor_MP1Typedef mColor;
  SLdrColor_MP1Typedef mEndsColor;
  SLdrVector_MP1Typedef mEndScale;
  SLdrVector_MP1Typedef mLocalOffset;
  CObjectId mModel;
  CObjectId mParticle0;
  SLdrVector_MP1Typedef mParticle0Scale;
  CObjectId mParticle1;
  SLdrVector_MP1Typedef mParticle1Scale;
  CObjectId mParticle2;
  SLdrVector_MP1Typedef mParticle2Scale;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CMayaSpline mSpline;
  float mLinConeAngle;
  float mLinMinMag;
  float mLinMaxMag;
  float mAngMinMag;
  float mAngMaxMag;
  float mMinDuration;
  float mMaxDuration;
  float mColorInT;
  float mColorOutT;
  float mScaleOutStartT;
  float mRestitution;
  float mDownwardSpeed;
  int mParticleOr0;
  int mParticleOr1;
  int mParticleOr2;
  float x204_;
  bool mParticle1GlobalTranslation;
  bool mDeferDeleteTillParticle1Done;
  bool mParticle2GlobalTranslation;
  bool mDeferDeleteTillParticle2Done;
  bool mSolid;
  bool mDieOnProjectile;
  bool mNoBounce;
  bool x20f_;
  bool x210_;

  SLdrDebrisExtendedMP1();
  SLdrDebrisExtendedMP1(SLdrDebrisExtendedMP1&& other) = default;
  ~SLdrDebrisExtendedMP1() override;
  SLdrDebrisExtendedMP1& operator=(SLdrDebrisExtendedMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDebrisExtendedMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDebrisExtendedMP1& from, SLdrDebrisExtendedMP1& to);
  static SLdrDebrisExtendedMP1 MakeCopy(const SLdrDebrisExtendedMP1& from);
};
CHECK_SIZEOF(SLdrDebrisExtendedMP1, 0x218);

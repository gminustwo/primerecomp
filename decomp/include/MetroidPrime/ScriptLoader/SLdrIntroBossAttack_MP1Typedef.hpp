#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"

struct SLdrIntroBossAttack_MP1Typedef final {
  CObjectId mContactFxId;
  CObjectId mPulseFxId;
  CObjectId mTextureId;
  CObjectId mGlowTextureId;
  SLdrColor_MP1Typedef mInnerColor;
  SLdrColor_MP1Typedef mOuterColor;
  int mBeamAttributes;
  float mLength;
  float mRadius;
  float mExpansionSpeed;
  float mLifeTime;
  float mPulseSpeed;
  float mShutdownTime;
  float mContactFxScale;
  float mPulseFxScale;
  float mTravelSpeed;
  bool x88_;

  SLdrIntroBossAttack_MP1Typedef();
  SLdrIntroBossAttack_MP1Typedef(SLdrIntroBossAttack_MP1Typedef&& other) = default;
  ~SLdrIntroBossAttack_MP1Typedef();
  SLdrIntroBossAttack_MP1Typedef& operator=(SLdrIntroBossAttack_MP1Typedef&& other) = default;

  static void Load(SLdrIntroBossAttack_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIntroBossAttack_MP1Typedef& from, SLdrIntroBossAttack_MP1Typedef& to);
  static SLdrIntroBossAttack_MP1Typedef MakeCopy(const SLdrIntroBossAttack_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrIntroBossAttack_MP1Typedef, 0x8c);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrDebrisMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mVelocity;
  SLdrColor_MP1Typedef mEndsColor;
  CObjectId mModel;
  CObjectId mParticleId;
  SLdrVector_MP1Typedef mParticleScale;
  SLdrActorInformation_MP1Typedef mActorInformation;
  float mZImpulse;
  float mMass;
  float mRestitution;
  float mDuration;
  int mScaleType;
  bool mRandomAngImpulse;
  bool x14d_;

  SLdrDebrisMP1();
  SLdrDebrisMP1(SLdrDebrisMP1&& other) = default;
  ~SLdrDebrisMP1() override;
  SLdrDebrisMP1& operator=(SLdrDebrisMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDebrisMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDebrisMP1& from, SLdrDebrisMP1& to);
  static SLdrDebrisMP1 MakeCopy(const SLdrDebrisMP1& from);
};
CHECK_SIZEOF(SLdrDebrisMP1, 0x150);

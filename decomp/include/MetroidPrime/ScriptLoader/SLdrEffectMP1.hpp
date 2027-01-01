#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEffectExternalVariableDefaultInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLighting_MP1Typedef.hpp"

struct SLdrEffectMP1 final : SGOComponentProperties {
  CObjectId mPartId;
  CObjectId mElscId;
  SLdrLighting_MP1Typedef mLighting;
  TSLdrVector< SLdrEffectExternalVariableDefaultInfo > x88_;
  float mRateInverseCamDist;
  float mRateInverseCamDistRate;
  float mDuration;
  float mDurationResetWhileVisible;
  float mRateCamDistRangeMin;
  float mRateCamDistRangeMax;
  float mRateCamDistRangeFarRate;
  float xcc_;
  float xd0_;
  float xd4_;
  float xd8_;
  bool mHotInThermal;
  bool xdd_;
  bool xde_;
  bool mNoTimerUnlessAreaOccluded;
  bool mRebuildSystemsOnActivate;
  bool mUseRateInverseCamDist;
  bool mUseRateCamDistRange;
  bool mCombatVisorVisible;
  bool mThermalVisorVisible;
  bool mXrayVisorVisible;
  bool mDieWhenSystemsDone;
  bool xe7_;
  bool xe8_;
  bool xe9_;

  SLdrEffectMP1();
  SLdrEffectMP1(SLdrEffectMP1&& other) = default;
  ~SLdrEffectMP1() override;
  SLdrEffectMP1& operator=(SLdrEffectMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrEffectMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrEffectMP1& from, SLdrEffectMP1& to);
  static SLdrEffectMP1 MakeCopy(const SLdrEffectMP1& from);
};
CHECK_SIZEOF(SLdrEffectMP1, 0xf0);

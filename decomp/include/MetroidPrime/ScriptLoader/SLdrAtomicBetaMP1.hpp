#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrAtomicBetaMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mElectricId;
  CObjectId mWeaponId;
  CObjectId mParticleId;
  CObjectId x330_;
  CObjectId x340_;
  CObjectId x350_;
  SLdrContactDamage_MP1Typedef mProjectileDamage;
  SLdrVulnerability_MP1Typedef mVulnerability;
  float mBeamFadeSpeed;
  float mBeamRadius;
  float mMoveSpeed;
  float mMinSpeed;
  float mMaxSpeed;
  float mSpeedStep;
  float mBeamDamageInterval;

  SLdrAtomicBetaMP1();
  SLdrAtomicBetaMP1(SLdrAtomicBetaMP1&& other) = default;
  ~SLdrAtomicBetaMP1() override;
  SLdrAtomicBetaMP1& operator=(SLdrAtomicBetaMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAtomicBetaMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAtomicBetaMP1& from, SLdrAtomicBetaMP1& to);
  static SLdrAtomicBetaMP1 MakeCopy(const SLdrAtomicBetaMP1& from);
};
CHECK_SIZEOF(SLdrAtomicBetaMP1, 0x418);

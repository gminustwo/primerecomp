#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntroBossAttack_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMirvMissileCameraShakeData_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectedShadowDataMP1.hpp"

struct SLdrRidleyMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId x300_;
  CObjectId x310_;
  CObjectId x320_;
  CObjectId x330_;
  CObjectId x340_;
  CObjectId x350_;
  CObjectId x360_;
  CObjectId x370_;
  CObjectId x380_;
  CObjectId x390_;
  CObjectId x3a0_;
  CObjectId x3b0_;
  CObjectId x3c0_;
  CObjectId x3d0_;
  SLdrContactDamage_MP1Typedef x3e0_;
  SLdrIntroBossAttack_MP1Typedef mIntroBossAttack;
  SLdrContactDamage_MP1Typedef x494_;
  SLdrMirvMissileCameraShakeData_MP1Typedef x4bc_;
  SLdrContactDamage_MP1Typedef x4dc_;
  SLdrMirvMissileCameraShakeData_MP1Typedef x504_;
  SLdrContactDamage_MP1Typedef x524_;
  SLdrMirvMissileCameraShakeData_MP1Typedef x54c_;
  SLdrContactDamage_MP1Typedef x56c_;
  SLdrContactDamage_MP1Typedef x594_;
  SLdrContactDamage_MP1Typedef x5bc_;
  SLdrContactDamage_MP1Typedef x5e4_;
  SLdrContactDamage_MP1Typedef x60c_;
  CMayaSpline mSpline;
  SLdrProjectedShadowDataMP1 mProjectedShadowDataMP1;
  float x678_;
  float x67c_;
  float x680_;
  float x684_;
  float x688_;
  float x68c_;
  float x690_;
  float x694_;
  float x698_;
  float x69c_;
  float x6a0_;

  SLdrRidleyMP1();
  SLdrRidleyMP1(SLdrRidleyMP1&& other) = default;
  ~SLdrRidleyMP1() override;
  SLdrRidleyMP1& operator=(SLdrRidleyMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRidleyMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRidleyMP1& from, SLdrRidleyMP1& to);
  static SLdrRidleyMP1 MakeCopy(const SLdrRidleyMP1& from);
};
CHECK_SIZEOF(SLdrRidleyMP1, 0x6a8);

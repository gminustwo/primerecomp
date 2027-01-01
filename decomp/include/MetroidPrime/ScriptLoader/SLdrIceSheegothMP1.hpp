#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrIceSheegothMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrVector_MP1Typedef mVector;
  CObjectId x30c_;
  CObjectId x31c_;
  CObjectId x32c_;
  CObjectId x33c_;
  CObjectId x34c_;
  CObjectId x35c_;
  CObjectId x36c_;
  CObjectId x37c_;
  CObjectId x38c_;
  CObjectId x39c_;
  CObjectId x3ac_;
  CObjectId x3bc_;
  CObjectId x3cc_;
  CObjectId x3dc_;
  CObjectId x3ec_;
  SLdrVulnerability_MP1Typedef x3fc_;
  SLdrVulnerability_MP1Typedef x470_;
  SLdrVulnerability_MP1Typedef x4e4_;
  SLdrContactDamage_MP1Typedef x558_;
  SLdrContactDamage_MP1Typedef mFireBreathDamage;
  SLdrContactDamage_MP1Typedef x5a8_;
  float x5d0_;
  float x5d4_;
  float x5d8_;
  float x5dc_;
  float x5e0_;
  float x5e4_;
  float x5e8_;
  float x5ec_;
  float x5f0_;
  float mMaxInterestTime;
  bool x5f8_;
  bool x5f9_;
  bool x5fa_;

  SLdrIceSheegothMP1();
  SLdrIceSheegothMP1(SLdrIceSheegothMP1&& other) = default;
  ~SLdrIceSheegothMP1() override;
  SLdrIceSheegothMP1& operator=(SLdrIceSheegothMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrIceSheegothMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIceSheegothMP1& from, SLdrIceSheegothMP1& to);
  static SLdrIceSheegothMP1 MakeCopy(const SLdrIceSheegothMP1& from);
};
CHECK_SIZEOF(SLdrIceSheegothMP1, 0x600);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlameThrowerInfo_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrMagdoliteMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mHeadlessModel;
  CObjectId mHeadlessSkin;
  SLdrContactDamage_MP1Typedef mFlameThrowerDamage;
  SLdrContactDamage_MP1Typedef mHeadContactDamage;
  SLdrVulnerability_MP1Typedef mHeadVuln;
  SLdrVulnerability_MP1Typedef mBodyVuln;
  SLdrFlameThrowerInfo_MP1Typedef mFlameThrowerInfo;
  float mHeadTrackAngle;
  float mLosAngle;
  float mInitialDelay;
  float mMinDelay;
  float mMaxDelay;
  float mMinHp;
  float x4a8_;
  float x4ac_;
  float x4b0_;
  bool x4b4_;

  SLdrMagdoliteMP1();
  SLdrMagdoliteMP1(SLdrMagdoliteMP1&& other) = default;
  ~SLdrMagdoliteMP1() override;
  SLdrMagdoliteMP1& operator=(SLdrMagdoliteMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMagdoliteMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMagdoliteMP1& from, SLdrMagdoliteMP1& to);
  static SLdrMagdoliteMP1 MakeCopy(const SLdrMagdoliteMP1& from);
};
CHECK_SIZEOF(SLdrMagdoliteMP1, 0x4b8);

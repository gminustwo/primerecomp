#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVulnerability_MP1Typedef.hpp"

struct SLdrOculusMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  SLdrVulnerability_MP1Typedef mVulnerability;
  SLdrContactDamage_MP1Typedef mContactDamage;
  float mAdvanceWpRadius;
  float x3a0_;
  float mAlignAngVel;
  float x3a8_;
  float mPlayerObstructionMinDist;
  float mHaltDelay;
  float mForwardMoveWeight;
  float x3b8_;
  float x3bc_;

  SLdrOculusMP1();
  SLdrOculusMP1(SLdrOculusMP1&& other) = default;
  ~SLdrOculusMP1() override;
  SLdrOculusMP1& operator=(SLdrOculusMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrOculusMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOculusMP1& from, SLdrOculusMP1& to);
  static SLdrOculusMP1 MakeCopy(const SLdrOculusMP1& from);
};
CHECK_SIZEOF(SLdrOculusMP1, 0x3c0);

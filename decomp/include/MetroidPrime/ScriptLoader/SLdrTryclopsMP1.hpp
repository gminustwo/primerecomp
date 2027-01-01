#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrTryclopsMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  float mSuckForceMultiplier;
  float mSuckAngle;
  float mSuckRange;
  float mLaunchSpeed;

  SLdrTryclopsMP1();
  SLdrTryclopsMP1(SLdrTryclopsMP1&& other) = default;
  ~SLdrTryclopsMP1() override;
  SLdrTryclopsMP1& operator=(SLdrTryclopsMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTryclopsMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTryclopsMP1& from, SLdrTryclopsMP1& to);
  static SLdrTryclopsMP1 MakeCopy(const SLdrTryclopsMP1& from);
};
CHECK_SIZEOF(SLdrTryclopsMP1, 0x310);

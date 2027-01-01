#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrSpankWeedMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  float mMaxDetectionRange;
  float mMaxHearingRange;
  float mMaxSightRange;
  float mHideTime;
  bool x310_;

  SLdrSpankWeedMP1();
  SLdrSpankWeedMP1(SLdrSpankWeedMP1&& other) = default;
  ~SLdrSpankWeedMP1() override;
  SLdrSpankWeedMP1& operator=(SLdrSpankWeedMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSpankWeedMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpankWeedMP1& from, SLdrSpankWeedMP1& to);
  static SLdrSpankWeedMP1 MakeCopy(const SLdrSpankWeedMP1& from);
};
CHECK_SIZEOF(SLdrSpankWeedMP1, 0x318);

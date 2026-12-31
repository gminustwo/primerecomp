#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrFlickerBatMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  int mFlavor;
  bool x304_;
  bool mStartsVisible;
  bool mEnableLineOfSight;

  SLdrFlickerBatMP1();
  SLdrFlickerBatMP1(SLdrFlickerBatMP1&& other) = default;
  ~SLdrFlickerBatMP1() override;
  SLdrFlickerBatMP1& operator=(SLdrFlickerBatMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFlickerBatMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlickerBatMP1& from, SLdrFlickerBatMP1& to);
  static SLdrFlickerBatMP1 MakeCopy(const SLdrFlickerBatMP1& from);
};
CHECK_SIZEOF(SLdrFlickerBatMP1, 0x308);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrGeemerMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;
  CObjectId mHaltSfx;
  CObjectId mGetUpSfx;
  CObjectId mCrouchSfx;
  float mAdvanceWpRadius;
  float x334_;
  float mAlignAngVel;
  float x33c_;
  float mPlayerObstructionMinDist;
  float mHaltDelay;
  float mForwardMoveWeight;
  float x34c_;
  bool x350_;
  bool x351_;

  SLdrGeemerMP1();
  SLdrGeemerMP1(SLdrGeemerMP1&& other) = default;
  ~SLdrGeemerMP1() override;
  SLdrGeemerMP1& operator=(SLdrGeemerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGeemerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGeemerMP1& from, SLdrGeemerMP1& to);
  static SLdrGeemerMP1 MakeCopy(const SLdrGeemerMP1& from);
};
CHECK_SIZEOF(SLdrGeemerMP1, 0x358);

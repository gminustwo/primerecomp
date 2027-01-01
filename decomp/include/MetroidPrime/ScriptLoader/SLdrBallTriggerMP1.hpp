#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrBallTriggerMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mForceAngle;
  float mForce;
  float mMinAngle;
  float mMaxDistance;
  bool mStopPlayer;
  bool x21_;

  SLdrBallTriggerMP1();
  SLdrBallTriggerMP1(SLdrBallTriggerMP1&& other) = default;
  ~SLdrBallTriggerMP1() override;
  SLdrBallTriggerMP1& operator=(SLdrBallTriggerMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBallTriggerMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBallTriggerMP1& from, SLdrBallTriggerMP1& to);
  static SLdrBallTriggerMP1 MakeCopy(const SLdrBallTriggerMP1& from);
};
CHECK_SIZEOF(SLdrBallTriggerMP1, 0x28);

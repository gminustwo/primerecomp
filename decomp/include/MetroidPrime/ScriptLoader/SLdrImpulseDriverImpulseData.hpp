#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrImpulseDriverImpulseData final {
  float mMaxVelocity;
  float mAcceleration;
  float mDuration;
  float mDeceleration;
  float mPassiveDeceleration;
  float mMinVelocity;

  SLdrImpulseDriverImpulseData();
  SLdrImpulseDriverImpulseData(SLdrImpulseDriverImpulseData&& other) = default;
  ~SLdrImpulseDriverImpulseData();
  SLdrImpulseDriverImpulseData& operator=(SLdrImpulseDriverImpulseData&& other) = default;

  static void Load(SLdrImpulseDriverImpulseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrImpulseDriverImpulseData& from, SLdrImpulseDriverImpulseData& to);
  static SLdrImpulseDriverImpulseData MakeCopy(const SLdrImpulseDriverImpulseData& from);
};
CHECK_SIZEOF(SLdrImpulseDriverImpulseData, 0x18);

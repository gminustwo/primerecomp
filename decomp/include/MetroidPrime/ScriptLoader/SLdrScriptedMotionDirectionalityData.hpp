#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScriptedMotionDirectionalityData final {
  bool mReverse;
  bool mPingPong;
  bool mLoop;

  SLdrScriptedMotionDirectionalityData();
  SLdrScriptedMotionDirectionalityData(SLdrScriptedMotionDirectionalityData&& other) = default;
  ~SLdrScriptedMotionDirectionalityData();
  SLdrScriptedMotionDirectionalityData& operator=(SLdrScriptedMotionDirectionalityData&& other) = default;

  static void Load(SLdrScriptedMotionDirectionalityData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionDirectionalityData& from, SLdrScriptedMotionDirectionalityData& to);
  static SLdrScriptedMotionDirectionalityData MakeCopy(const SLdrScriptedMotionDirectionalityData& from);
};
CHECK_SIZEOF(SLdrScriptedMotionDirectionalityData, 0x3);

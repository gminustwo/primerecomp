#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIScriptedMotionControl.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionCommonDefiniteData.hpp"

struct SLdrScriptedMotionTrack final {
  SLdrScriptedMotionCommonDefiniteData mScriptedMotionCommonDefiniteData;
  TSLdrVector< rstl::rc_ptr< SLdrIScriptedMotionControl > > x20_;

  SLdrScriptedMotionTrack();
  SLdrScriptedMotionTrack(SLdrScriptedMotionTrack&& other) = default;
  ~SLdrScriptedMotionTrack();
  SLdrScriptedMotionTrack& operator=(SLdrScriptedMotionTrack&& other) = default;

  static void Load(SLdrScriptedMotionTrack& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionTrack& from, SLdrScriptedMotionTrack& to);
  static SLdrScriptedMotionTrack MakeCopy(const SLdrScriptedMotionTrack& from);
};
CHECK_SIZEOF(SLdrScriptedMotionTrack, 0x48);

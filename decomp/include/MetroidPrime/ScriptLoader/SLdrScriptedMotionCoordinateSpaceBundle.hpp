#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTargetBundle.hpp"

struct SLdrScriptedMotionCoordinateSpaceBundle final {
  SLdrScriptedMotionTargetBundle mScriptedMotionTargetBundle;
  ELdrScriptedMotionCoordinateSpace mScriptedMotionCoordinateSpace;

  SLdrScriptedMotionCoordinateSpaceBundle();
  SLdrScriptedMotionCoordinateSpaceBundle(SLdrScriptedMotionCoordinateSpaceBundle&& other) = default;
  ~SLdrScriptedMotionCoordinateSpaceBundle();
  SLdrScriptedMotionCoordinateSpaceBundle& operator=(SLdrScriptedMotionCoordinateSpaceBundle&& other) = default;

  static void Load(SLdrScriptedMotionCoordinateSpaceBundle& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionCoordinateSpaceBundle& from, SLdrScriptedMotionCoordinateSpaceBundle& to);
  static SLdrScriptedMotionCoordinateSpaceBundle MakeCopy(const SLdrScriptedMotionCoordinateSpaceBundle& from);
};
CHECK_SIZEOF(SLdrScriptedMotionCoordinateSpaceBundle, 0xc);

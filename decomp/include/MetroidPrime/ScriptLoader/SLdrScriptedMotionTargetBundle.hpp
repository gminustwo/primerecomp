#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScriptedMotionTargetBundle final {
  CDataEnumValue x0_;
  ELdrScriptedMotionTarget mScriptedMotionTarget;

  SLdrScriptedMotionTargetBundle();
  SLdrScriptedMotionTargetBundle(SLdrScriptedMotionTargetBundle&& other) = default;
  ~SLdrScriptedMotionTargetBundle();
  SLdrScriptedMotionTargetBundle& operator=(SLdrScriptedMotionTargetBundle&& other) = default;

  static void Load(SLdrScriptedMotionTargetBundle& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionTargetBundle& from, SLdrScriptedMotionTargetBundle& to);
  static SLdrScriptedMotionTargetBundle MakeCopy(const SLdrScriptedMotionTargetBundle& from);
};
CHECK_SIZEOF(SLdrScriptedMotionTargetBundle, 0x8);

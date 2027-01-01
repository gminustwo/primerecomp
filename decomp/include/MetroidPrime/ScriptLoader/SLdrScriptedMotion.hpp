#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionDirectionalityData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionTrack.hpp"

struct SLdrScriptedMotion final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  SLdrScriptedMotionDirectionalityData mScriptedMotionDirectionalityData;
  TSLdrVector< SLdrScriptedMotionTrack > x20_;
  ELdrScriptedMotionMovedObjects mScriptedMotionMovedObjects;

  SLdrScriptedMotion();
  SLdrScriptedMotion(SLdrScriptedMotion&& other) = default;
  ~SLdrScriptedMotion() override;
  SLdrScriptedMotion& operator=(SLdrScriptedMotion&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScriptedMotion& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotion& from, SLdrScriptedMotion& to);
  static SLdrScriptedMotion MakeCopy(const SLdrScriptedMotion& from);
};
CHECK_SIZEOF(SLdrScriptedMotion, 0x50);

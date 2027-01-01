#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionDirectionalityData.hpp"

struct SLdrScriptedMotionCommonDefiniteData final {
  CDataEnumValue mTag;
  rstl::rc_ptr< STypedefInterfaceProperties > mInitialTime;
  SLdrScriptedMotionDirectionalityData mScriptedMotionDirectionalityData;
  bool mOverrideInitialTime;
  bool mOverrideDirectionality;

  SLdrScriptedMotionCommonDefiniteData();
  SLdrScriptedMotionCommonDefiniteData(SLdrScriptedMotionCommonDefiniteData&& other) = default;
  ~SLdrScriptedMotionCommonDefiniteData();
  SLdrScriptedMotionCommonDefiniteData& operator=(SLdrScriptedMotionCommonDefiniteData&& other) = default;

  static void Load(SLdrScriptedMotionCommonDefiniteData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionCommonDefiniteData& from, SLdrScriptedMotionCommonDefiniteData& to);
  static SLdrScriptedMotionCommonDefiniteData MakeCopy(const SLdrScriptedMotionCommonDefiniteData& from);
};
CHECK_SIZEOF(SLdrScriptedMotionCommonDefiniteData, 0x20);

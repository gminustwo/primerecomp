#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTriggerDetectionStatesGroup final {
  rstl::rc_ptr< STypedefInterfaceProperties > mWantedStates;
  rstl::rc_ptr< STypedefInterfaceProperties > mUnwantedStates;
  bool mUseWantedStates;
  bool mUseUnwantedStates;

  SLdrTriggerDetectionStatesGroup();
  SLdrTriggerDetectionStatesGroup(SLdrTriggerDetectionStatesGroup&& other) = default;
  ~SLdrTriggerDetectionStatesGroup();
  SLdrTriggerDetectionStatesGroup& operator=(SLdrTriggerDetectionStatesGroup&& other) = default;

  static void Load(SLdrTriggerDetectionStatesGroup& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerDetectionStatesGroup& from, SLdrTriggerDetectionStatesGroup& to);
  static SLdrTriggerDetectionStatesGroup MakeCopy(const SLdrTriggerDetectionStatesGroup& from);
};
CHECK_SIZEOF(SLdrTriggerDetectionStatesGroup, 0x28);

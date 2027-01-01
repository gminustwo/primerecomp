#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTriggerDetectionObjectTypes final {
  bool mWatchedObject;
  bool mAi;
  bool mCamera;
  bool mProjectile;
  bool mPlayer;
  bool x5_;
  bool mPickup;

  SLdrTriggerDetectionObjectTypes();
  SLdrTriggerDetectionObjectTypes(SLdrTriggerDetectionObjectTypes&& other) = default;
  ~SLdrTriggerDetectionObjectTypes();
  SLdrTriggerDetectionObjectTypes& operator=(SLdrTriggerDetectionObjectTypes&& other) = default;

  static void Load(SLdrTriggerDetectionObjectTypes& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerDetectionObjectTypes& from, SLdrTriggerDetectionObjectTypes& to);
  static SLdrTriggerDetectionObjectTypes MakeCopy(const SLdrTriggerDetectionObjectTypes& from);
};
CHECK_SIZEOF(SLdrTriggerDetectionObjectTypes, 0x7);

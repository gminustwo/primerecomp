#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLocomotionModeControl final {
  float x0_;
  float x4_;
  float x8_;
  float mTurnToFaceTargetThreshold;

  SLdrLocomotionModeControl();
  SLdrLocomotionModeControl(SLdrLocomotionModeControl&& other) = default;
  ~SLdrLocomotionModeControl();
  SLdrLocomotionModeControl& operator=(SLdrLocomotionModeControl&& other) = default;

  static void Load(SLdrLocomotionModeControl& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLocomotionModeControl& from, SLdrLocomotionModeControl& to);
  static SLdrLocomotionModeControl MakeCopy(const SLdrLocomotionModeControl& from);
};
CHECK_SIZEOF(SLdrLocomotionModeControl, 0x10);

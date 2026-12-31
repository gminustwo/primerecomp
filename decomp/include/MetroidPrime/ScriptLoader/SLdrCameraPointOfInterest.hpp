#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraPointOfInterest final : SGOComponentProperties {
  float mPriority;
  float mMinRate;
  float mMaxRate;

  SLdrCameraPointOfInterest();
  SLdrCameraPointOfInterest(SLdrCameraPointOfInterest&& other) = default;
  ~SLdrCameraPointOfInterest() override;
  SLdrCameraPointOfInterest& operator=(SLdrCameraPointOfInterest&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraPointOfInterest& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraPointOfInterest& from, SLdrCameraPointOfInterest& to);
  static SLdrCameraPointOfInterest MakeCopy(const SLdrCameraPointOfInterest& from);
};
CHECK_SIZEOF(SLdrCameraPointOfInterest, 0x18);

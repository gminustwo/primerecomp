#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHeadTrackingConstraints.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

struct SLdrHeadTrackingSetup final {
  rstl::string mHeadLocator;
  rstl::string x18_;
  SLdrHeadTrackingConstraints mLimits;
  SLdrHeadTrackingConstraints mLoseLimits;
  SLdrHeadTrackingConstraints mRegainLimits;
  SLdrMinMaxDouble mLookAwayTime;
  SLdrMinMaxDouble mPoiDistance;
  float mBlendSpeed;
  float mHeightOffset;
  float mStillSpeed;
  float mStillTime;
  float mPoiSearchInterval;
  float x78_;
  bool mEnabled;
  bool mTrackTarget;
  bool mLooksAway;
  bool mTrackPois;

  SLdrHeadTrackingSetup();
  SLdrHeadTrackingSetup(SLdrHeadTrackingSetup&& other) = default;
  ~SLdrHeadTrackingSetup();
  SLdrHeadTrackingSetup& operator=(SLdrHeadTrackingSetup&& other) = default;

  static void Load(SLdrHeadTrackingSetup& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHeadTrackingSetup& from, SLdrHeadTrackingSetup& to);
  static SLdrHeadTrackingSetup MakeCopy(const SLdrHeadTrackingSetup& from);
};
CHECK_SIZEOF(SLdrHeadTrackingSetup, 0x80);

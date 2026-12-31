#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWaypointMP1 final : SGOComponentProperties {
  float mSpeed;
  float mPause;
  int mPatternTranslate;
  int mPatternOrient;
  int mPatternFit;
  int mBehavior;
  int mBehaviorOrient;
  int mBehaviorModifiers;
  int mAnimation;

  SLdrWaypointMP1();
  SLdrWaypointMP1(SLdrWaypointMP1&& other) = default;
  ~SLdrWaypointMP1() override;
  SLdrWaypointMP1& operator=(SLdrWaypointMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWaypointMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaypointMP1& from, SLdrWaypointMP1& to);
  static SLdrWaypointMP1 MakeCopy(const SLdrWaypointMP1& from);
};
CHECK_SIZEOF(SLdrWaypointMP1, 0x30);

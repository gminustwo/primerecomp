#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSpiderBallWaypointMP1 final : SGOComponentProperties {
  int x8_;

  SLdrSpiderBallWaypointMP1();
  SLdrSpiderBallWaypointMP1(SLdrSpiderBallWaypointMP1&& other) = default;
  ~SLdrSpiderBallWaypointMP1() override;
  SLdrSpiderBallWaypointMP1& operator=(SLdrSpiderBallWaypointMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSpiderBallWaypointMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpiderBallWaypointMP1& from, SLdrSpiderBallWaypointMP1& to);
  static SLdrSpiderBallWaypointMP1 MakeCopy(const SLdrSpiderBallWaypointMP1& from);
};
CHECK_SIZEOF(SLdrSpiderBallWaypointMP1, 0x10);

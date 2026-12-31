#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraWaypointMP1 final : SGOComponentProperties {
  float mHfov;
  uint xc_;

  SLdrCameraWaypointMP1();
  SLdrCameraWaypointMP1(SLdrCameraWaypointMP1&& other) = default;
  ~SLdrCameraWaypointMP1() override;
  SLdrCameraWaypointMP1& operator=(SLdrCameraWaypointMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraWaypointMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraWaypointMP1& from, SLdrCameraWaypointMP1& to);
  static SLdrCameraWaypointMP1 MakeCopy(const SLdrCameraWaypointMP1& from);
};
CHECK_SIZEOF(SLdrCameraWaypointMP1, 0x10);

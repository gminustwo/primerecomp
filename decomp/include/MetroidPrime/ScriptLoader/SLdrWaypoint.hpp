#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWaypoint final : SGOComponentProperties {
  float x8_;
  float xc_;

  SLdrWaypoint();
  SLdrWaypoint(SLdrWaypoint&& other) = default;
  ~SLdrWaypoint() override;
  SLdrWaypoint& operator=(SLdrWaypoint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWaypoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaypoint& from, SLdrWaypoint& to);
  static SLdrWaypoint MakeCopy(const SLdrWaypoint& from);
};
CHECK_SIZEOF(SLdrWaypoint, 0x10);

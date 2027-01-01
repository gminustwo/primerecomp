#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHeadTrackingSetup.hpp"

struct SLdrCreatureHeadTracking final : SGOComponentProperties {
  SLdrHeadTrackingSetup mHeadTrackingSetup;

  SLdrCreatureHeadTracking();
  SLdrCreatureHeadTracking(SLdrCreatureHeadTracking&& other) = default;
  ~SLdrCreatureHeadTracking() override;
  SLdrCreatureHeadTracking& operator=(SLdrCreatureHeadTracking&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureHeadTracking& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureHeadTracking& from, SLdrCreatureHeadTracking& to);
  static SLdrCreatureHeadTracking MakeCopy(const SLdrCreatureHeadTracking& from);
};
CHECK_SIZEOF(SLdrCreatureHeadTracking, 0x88);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIPostCommonData.hpp"

struct SLdrFleePoint final : SGOComponentProperties {
  SLdrAIPostCommonData mAIPostCommonData;

  SLdrFleePoint();
  SLdrFleePoint(SLdrFleePoint&& other) = default;
  ~SLdrFleePoint() override;
  SLdrFleePoint& operator=(SLdrFleePoint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFleePoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFleePoint& from, SLdrFleePoint& to);
  static SLdrFleePoint MakeCopy(const SLdrFleePoint& from);
};
CHECK_SIZEOF(SLdrFleePoint, 0x30);

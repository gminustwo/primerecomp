#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIPostCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionFlags.hpp"

struct SLdrWanderPoint final : SGOComponentProperties {
  SLdrAIPostCommonData mAIPostCommonData;
  SLdrFactionFlags mFactionFlags;
  float x98_;
  float x9c_;

  SLdrWanderPoint();
  SLdrWanderPoint(SLdrWanderPoint&& other) = default;
  ~SLdrWanderPoint() override;
  SLdrWanderPoint& operator=(SLdrWanderPoint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrWanderPoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWanderPoint& from, SLdrWanderPoint& to);
  static SLdrWanderPoint MakeCopy(const SLdrWanderPoint& from);
};
CHECK_SIZEOF(SLdrWanderPoint, 0xa0);

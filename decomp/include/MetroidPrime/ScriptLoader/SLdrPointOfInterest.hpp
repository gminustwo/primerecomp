#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIPostCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionFlags.hpp"

struct SLdrPointOfInterest final : SGOComponentProperties {
  SLdrAIPostCommonData mAIPostCommonData;
  SLdrFactionFlags mFactionFlags;

  SLdrPointOfInterest();
  SLdrPointOfInterest(SLdrPointOfInterest&& other) = default;
  ~SLdrPointOfInterest() override;
  SLdrPointOfInterest& operator=(SLdrPointOfInterest&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPointOfInterest& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPointOfInterest& from, SLdrPointOfInterest& to);
  static SLdrPointOfInterest MakeCopy(const SLdrPointOfInterest& from);
};
CHECK_SIZEOF(SLdrPointOfInterest, 0x98);

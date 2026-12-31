#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPatterned_MP1Typedef.hpp"

struct SLdrFlaahgraTentacleMP1 final : SGOComponentProperties {
  SLdrPatterned_MP1Typedef mPatterned;
  SLdrActorInformation_MP1Typedef mActorInformation;

  SLdrFlaahgraTentacleMP1();
  SLdrFlaahgraTentacleMP1(SLdrFlaahgraTentacleMP1&& other) = default;
  ~SLdrFlaahgraTentacleMP1() override;
  SLdrFlaahgraTentacleMP1& operator=(SLdrFlaahgraTentacleMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFlaahgraTentacleMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlaahgraTentacleMP1& from, SLdrFlaahgraTentacleMP1& to);
  static SLdrFlaahgraTentacleMP1 MakeCopy(const SLdrFlaahgraTentacleMP1& from);
};
CHECK_SIZEOF(SLdrFlaahgraTentacleMP1, 0x300);

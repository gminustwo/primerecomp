#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScriptedAnimationData final : SGOComponentProperties {
  int x8_;

  SLdrScriptedAnimationData();
  SLdrScriptedAnimationData(SLdrScriptedAnimationData&& other) = default;
  ~SLdrScriptedAnimationData() override;
  SLdrScriptedAnimationData& operator=(SLdrScriptedAnimationData&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScriptedAnimationData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedAnimationData& from, SLdrScriptedAnimationData& to);
  static SLdrScriptedAnimationData MakeCopy(const SLdrScriptedAnimationData& from);
};
CHECK_SIZEOF(SLdrScriptedAnimationData, 0x10);

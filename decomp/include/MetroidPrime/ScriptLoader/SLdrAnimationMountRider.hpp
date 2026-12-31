#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimationMountRider final : SGOComponentProperties {
  SLdrAnimationMountRider();
  SLdrAnimationMountRider(SLdrAnimationMountRider&& other) = default;
  ~SLdrAnimationMountRider() override;
  SLdrAnimationMountRider& operator=(SLdrAnimationMountRider&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimationMountRider& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimationMountRider& from, SLdrAnimationMountRider& to);
  static SLdrAnimationMountRider MakeCopy(const SLdrAnimationMountRider& from);
};
CHECK_SIZEOF(SLdrAnimationMountRider, 0x8);

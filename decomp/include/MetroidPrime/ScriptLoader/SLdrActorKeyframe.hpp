#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorKeyframeAnimationInfo.hpp"

struct SLdrActorKeyframe final : SGOComponentProperties {
  CObjectId x8_;
  TSLdrVector< SLdrActorKeyframeAnimationInfo > x18_;
  int x40_;
  bool x44_;
  bool x45_;
  bool x46_;
  bool x47_;

  SLdrActorKeyframe();
  SLdrActorKeyframe(SLdrActorKeyframe&& other) = default;
  ~SLdrActorKeyframe() override;
  SLdrActorKeyframe& operator=(SLdrActorKeyframe&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrActorKeyframe& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorKeyframe& from, SLdrActorKeyframe& to);
  static SLdrActorKeyframe MakeCopy(const SLdrActorKeyframe& from);
};
CHECK_SIZEOF(SLdrActorKeyframe, 0x48);

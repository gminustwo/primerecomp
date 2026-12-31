#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerKeyframeAnimationInfo.hpp"

struct SLdrPlayerKeyframe final : SGOComponentProperties {
  SLdrPlayerKeyframeAnimationInfo x8_;
  SLdrPlayerKeyframeAnimationInfo x40_;
  SLdrPlayerKeyframeAnimationInfo x78_;
  SLdrPlayerKeyframeAnimationInfo xb0_;
  SLdrPlayerKeyframeAnimationInfo xe8_;
  SLdrPlayerKeyframeAnimationInfo x120_;
  SLdrPlayerKeyframeAnimationInfo x158_;
  SLdrPlayerKeyframeAnimationInfo x190_;
  SLdrPlayerKeyframeAnimationInfo x1c8_;
  bool x200_;
  bool x201_;
  bool x202_;
  bool x203_;
  bool x204_;

  SLdrPlayerKeyframe();
  SLdrPlayerKeyframe(SLdrPlayerKeyframe&& other) = default;
  ~SLdrPlayerKeyframe() override;
  SLdrPlayerKeyframe& operator=(SLdrPlayerKeyframe&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerKeyframe& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerKeyframe& from, SLdrPlayerKeyframe& to);
  static SLdrPlayerKeyframe MakeCopy(const SLdrPlayerKeyframe& from);
};
CHECK_SIZEOF(SLdrPlayerKeyframe, 0x208);

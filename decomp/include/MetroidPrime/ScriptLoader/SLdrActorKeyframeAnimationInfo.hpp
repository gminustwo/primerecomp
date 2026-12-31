#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrActorKeyframeAnimationInfo final {
  rstl::string x0_;
  CMayaSpline x18_;
  CMayaSpline x50_;
  uint x88_;
  float x8c_;
  uint x90_;
  uint x94_;
  bool x98_;
  bool x99_;
  bool x9a_;
  bool x9b_;
  bool x9c_;
  bool x9d_;
  bool x9e_;
  bool x9f_;
  bool xa0_;
  bool xa1_;

  SLdrActorKeyframeAnimationInfo();
  SLdrActorKeyframeAnimationInfo(SLdrActorKeyframeAnimationInfo&& other) = default;
  ~SLdrActorKeyframeAnimationInfo();
  SLdrActorKeyframeAnimationInfo& operator=(SLdrActorKeyframeAnimationInfo&& other) = default;

  static void Load(SLdrActorKeyframeAnimationInfo& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorKeyframeAnimationInfo& from, SLdrActorKeyframeAnimationInfo& to);
  static SLdrActorKeyframeAnimationInfo MakeCopy(const SLdrActorKeyframeAnimationInfo& from);
};
CHECK_SIZEOF(SLdrActorKeyframeAnimationInfo, 0xa8);

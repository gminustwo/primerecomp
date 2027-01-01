#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrActorKeyframeMP1 final : SGOComponentProperties {
  rstl::string mAnimation;
  float mLifetime;
  int mFadeOut;
  float mPlaybackRate;
  bool mLooping;

  SLdrActorKeyframeMP1();
  SLdrActorKeyframeMP1(SLdrActorKeyframeMP1&& other) = default;
  ~SLdrActorKeyframeMP1() override;
  SLdrActorKeyframeMP1& operator=(SLdrActorKeyframeMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrActorKeyframeMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorKeyframeMP1& from, SLdrActorKeyframeMP1& to);
  static SLdrActorKeyframeMP1 MakeCopy(const SLdrActorKeyframeMP1& from);
};
CHECK_SIZEOF(SLdrActorKeyframeMP1, 0x30);

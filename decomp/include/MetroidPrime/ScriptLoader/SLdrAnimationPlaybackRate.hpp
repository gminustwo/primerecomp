#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimationPlaybackRate final : SGOComponentProperties {
  SLdrAnimationPlaybackRate();
  SLdrAnimationPlaybackRate(SLdrAnimationPlaybackRate&& other) = default;
  ~SLdrAnimationPlaybackRate() override;
  SLdrAnimationPlaybackRate& operator=(SLdrAnimationPlaybackRate&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimationPlaybackRate& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimationPlaybackRate& from, SLdrAnimationPlaybackRate& to);
  static SLdrAnimationPlaybackRate MakeCopy(const SLdrAnimationPlaybackRate& from);
};
CHECK_SIZEOF(SLdrAnimationPlaybackRate, 0x8);

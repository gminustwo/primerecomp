#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimationEventListener final : SGOComponentProperties {
  bool x8_;

  SLdrAnimationEventListener();
  SLdrAnimationEventListener(SLdrAnimationEventListener&& other) = default;
  ~SLdrAnimationEventListener() override;
  SLdrAnimationEventListener& operator=(SLdrAnimationEventListener&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimationEventListener& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimationEventListener& from, SLdrAnimationEventListener& to);
  static SLdrAnimationEventListener MakeCopy(const SLdrAnimationEventListener& from);
};
CHECK_SIZEOF(SLdrAnimationEventListener, 0x10);

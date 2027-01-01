#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimationUserEventRouter final : SGOComponentProperties {
  SLdrAnimationUserEventRouter();
  SLdrAnimationUserEventRouter(SLdrAnimationUserEventRouter&& other) = default;
  ~SLdrAnimationUserEventRouter() override;
  SLdrAnimationUserEventRouter& operator=(SLdrAnimationUserEventRouter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimationUserEventRouter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimationUserEventRouter& from, SLdrAnimationUserEventRouter& to);
  static SLdrAnimationUserEventRouter MakeCopy(const SLdrAnimationUserEventRouter& from);
};
CHECK_SIZEOF(SLdrAnimationUserEventRouter, 0x8);

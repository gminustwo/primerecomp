#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrContextInteractionAnimation final {
  rstl::string x0_;

  SLdrContextInteractionAnimation();
  SLdrContextInteractionAnimation(SLdrContextInteractionAnimation&& other) = default;
  ~SLdrContextInteractionAnimation();
  SLdrContextInteractionAnimation& operator=(SLdrContextInteractionAnimation&& other) = default;

  static void Load(SLdrContextInteractionAnimation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrContextInteractionAnimation& from, SLdrContextInteractionAnimation& to);
  static SLdrContextInteractionAnimation MakeCopy(const SLdrContextInteractionAnimation& from);
};
CHECK_SIZEOF(SLdrContextInteractionAnimation, 0x18);

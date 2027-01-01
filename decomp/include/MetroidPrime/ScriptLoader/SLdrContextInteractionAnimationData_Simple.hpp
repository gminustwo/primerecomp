#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContextInteractionAnimation.hpp"

struct SLdrContextInteractionAnimationData_Simple final {
  SLdrContextInteractionAnimation x0_;
  SLdrContextInteractionAnimation x18_;

  SLdrContextInteractionAnimationData_Simple();
  SLdrContextInteractionAnimationData_Simple(SLdrContextInteractionAnimationData_Simple&& other) = default;
  ~SLdrContextInteractionAnimationData_Simple();
  SLdrContextInteractionAnimationData_Simple& operator=(SLdrContextInteractionAnimationData_Simple&& other) = default;

  static void Load(SLdrContextInteractionAnimationData_Simple& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrContextInteractionAnimationData_Simple& from, SLdrContextInteractionAnimationData_Simple& to);
  static SLdrContextInteractionAnimationData_Simple MakeCopy(const SLdrContextInteractionAnimationData_Simple& from);
};
CHECK_SIZEOF(SLdrContextInteractionAnimationData_Simple, 0x30);

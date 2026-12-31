#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContextInteractionAnimation.hpp"

struct SLdrContextInteractionAnimationData_LoopGrid final {
  SLdrContextInteractionAnimation x0_;
  SLdrContextInteractionAnimation x18_;
  SLdrContextInteractionAnimation x30_;
  SLdrContextInteractionAnimation x48_;
  SLdrContextInteractionAnimation x60_;
  SLdrContextInteractionAnimation x78_;

  SLdrContextInteractionAnimationData_LoopGrid();
  SLdrContextInteractionAnimationData_LoopGrid(SLdrContextInteractionAnimationData_LoopGrid&& other) = default;
  ~SLdrContextInteractionAnimationData_LoopGrid();
  SLdrContextInteractionAnimationData_LoopGrid& operator=(SLdrContextInteractionAnimationData_LoopGrid&& other) = default;

  static void Load(SLdrContextInteractionAnimationData_LoopGrid& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrContextInteractionAnimationData_LoopGrid& from, SLdrContextInteractionAnimationData_LoopGrid& to);
  static SLdrContextInteractionAnimationData_LoopGrid MakeCopy(const SLdrContextInteractionAnimationData_LoopGrid& from);
};
CHECK_SIZEOF(SLdrContextInteractionAnimationData_LoopGrid, 0x90);

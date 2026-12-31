#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContextInteractionAnimationData_LoopGrid.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContextInteractionAnimationData_Simple.hpp"

struct SLdrContextInteractionAnimationData final {
  CObjectId x0_;
  SLdrContextInteractionAnimationData_Simple mContextInteractionAnimationData_Simple;
  SLdrContextInteractionAnimationData_LoopGrid mContextInteractionAnimationData_LoopGrid;
  ELdrContextInteractionType mContextInteractionType;

  SLdrContextInteractionAnimationData();
  SLdrContextInteractionAnimationData(SLdrContextInteractionAnimationData&& other) = default;
  ~SLdrContextInteractionAnimationData();
  SLdrContextInteractionAnimationData& operator=(SLdrContextInteractionAnimationData&& other) = default;

  static void Load(SLdrContextInteractionAnimationData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrContextInteractionAnimationData& from, SLdrContextInteractionAnimationData& to);
  static SLdrContextInteractionAnimationData MakeCopy(const SLdrContextInteractionAnimationData& from);
};
CHECK_SIZEOF(SLdrContextInteractionAnimationData, 0xd8);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTeamSizeTargetPriorityModifiers final {
  float mUntargetedModifier;
  float mBalanceModifier;
  int mMinTargeterDifference;
  int mMaxTargeters;
  float mPriorityModifier;
  bool mPreferUntargeted;
  bool mBalanceTargeters;

  SLdrTeamSizeTargetPriorityModifiers();
  SLdrTeamSizeTargetPriorityModifiers(SLdrTeamSizeTargetPriorityModifiers&& other) = default;
  ~SLdrTeamSizeTargetPriorityModifiers();
  SLdrTeamSizeTargetPriorityModifiers& operator=(SLdrTeamSizeTargetPriorityModifiers&& other) = default;

  static void Load(SLdrTeamSizeTargetPriorityModifiers& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTeamSizeTargetPriorityModifiers& from, SLdrTeamSizeTargetPriorityModifiers& to);
  static SLdrTeamSizeTargetPriorityModifiers MakeCopy(const SLdrTeamSizeTargetPriorityModifiers& from);
};
CHECK_SIZEOF(SLdrTeamSizeTargetPriorityModifiers, 0x18);

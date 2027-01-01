#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMixStateTransitionData final {
  CMayaSpline x0_;
  CMayaSpline x38_;
  ELdrMixStateType mMixStateType;
  ELdrMusicFadeTimeUnitType x74_;
  uint x78_;
  ELdrMusicFadeTimeUnitType x7c_;
  ELdrMusicFadeTimeUnitType x80_;
  bool x84_;
  bool x85_;
  bool x86_;

  SLdrMixStateTransitionData();
  SLdrMixStateTransitionData(SLdrMixStateTransitionData&& other) = default;
  ~SLdrMixStateTransitionData();
  SLdrMixStateTransitionData& operator=(SLdrMixStateTransitionData&& other) = default;

  static void Load(SLdrMixStateTransitionData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMixStateTransitionData& from, SLdrMixStateTransitionData& to);
  static SLdrMixStateTransitionData MakeCopy(const SLdrMixStateTransitionData& from);
};
CHECK_SIZEOF(SLdrMixStateTransitionData, 0x88);

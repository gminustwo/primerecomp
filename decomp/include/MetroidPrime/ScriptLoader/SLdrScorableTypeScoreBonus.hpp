#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScorableTypeScoreBonus final {
  CDataEnumValue x0_;
  float x4_;

  SLdrScorableTypeScoreBonus();
  SLdrScorableTypeScoreBonus(SLdrScorableTypeScoreBonus&& other) = default;
  ~SLdrScorableTypeScoreBonus();
  SLdrScorableTypeScoreBonus& operator=(SLdrScorableTypeScoreBonus&& other) = default;

  static void Load(SLdrScorableTypeScoreBonus& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScorableTypeScoreBonus& from, SLdrScorableTypeScoreBonus& to);
  static SLdrScorableTypeScoreBonus MakeCopy(const SLdrScorableTypeScoreBonus& from);
};
CHECK_SIZEOF(SLdrScorableTypeScoreBonus, 0x8);

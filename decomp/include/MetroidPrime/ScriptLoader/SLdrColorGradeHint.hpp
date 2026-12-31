#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameHintData.hpp"

struct SLdrColorGradeHint final : SGOComponentProperties {
  SLdrGameHintData mGameHintData;
  float xc_;
  float x10_;
  bool x14_;

  SLdrColorGradeHint();
  SLdrColorGradeHint(SLdrColorGradeHint&& other) = default;
  ~SLdrColorGradeHint() override;
  SLdrColorGradeHint& operator=(SLdrColorGradeHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrColorGradeHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrColorGradeHint& from, SLdrColorGradeHint& to);
  static SLdrColorGradeHint MakeCopy(const SLdrColorGradeHint& from);
};
CHECK_SIZEOF(SLdrColorGradeHint, 0x18);

#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameHintData.hpp"

struct SLdrBGMHint final : SGOComponentProperties {
  SLdrGameHintData mGameHintData;

  SLdrBGMHint();
  SLdrBGMHint(SLdrBGMHint&& other) = default;
  ~SLdrBGMHint() override;
  SLdrBGMHint& operator=(SLdrBGMHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrBGMHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBGMHint& from, SLdrBGMHint& to);
  static SLdrBGMHint MakeCopy(const SLdrBGMHint& from);
};
CHECK_SIZEOF(SLdrBGMHint, 0x10);

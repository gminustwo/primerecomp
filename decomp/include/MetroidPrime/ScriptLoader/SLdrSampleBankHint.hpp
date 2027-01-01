#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGameHintData.hpp"

struct SLdrSampleBankHint final : SGOComponentProperties {
  SLdrGameHintData mGameHintData;
  CObjectId mBank;
  uint mChannel;

  SLdrSampleBankHint();
  SLdrSampleBankHint(SLdrSampleBankHint&& other) = default;
  ~SLdrSampleBankHint() override;
  SLdrSampleBankHint& operator=(SLdrSampleBankHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSampleBankHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSampleBankHint& from, SLdrSampleBankHint& to);
  static SLdrSampleBankHint MakeCopy(const SLdrSampleBankHint& from);
};
CHECK_SIZEOF(SLdrSampleBankHint, 0x20);

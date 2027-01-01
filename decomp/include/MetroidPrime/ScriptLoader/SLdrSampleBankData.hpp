#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSampleBankData final : SGOComponentProperties {
  CObjectId x8_;
  uint x18_;

  SLdrSampleBankData();
  SLdrSampleBankData(SLdrSampleBankData&& other) = default;
  ~SLdrSampleBankData() override;
  SLdrSampleBankData& operator=(SLdrSampleBankData&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSampleBankData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSampleBankData& from, SLdrSampleBankData& to);
  static SLdrSampleBankData MakeCopy(const SLdrSampleBankData& from);
};
CHECK_SIZEOF(SLdrSampleBankData, 0x20);

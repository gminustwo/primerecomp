#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSamplerVoiceBankData final : SGOComponentProperties {
  CObjectId x8_;
  uint x18_;

  SLdrSamplerVoiceBankData();
  SLdrSamplerVoiceBankData(SLdrSamplerVoiceBankData&& other) = default;
  ~SLdrSamplerVoiceBankData() override;
  SLdrSamplerVoiceBankData& operator=(SLdrSamplerVoiceBankData&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSamplerVoiceBankData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSamplerVoiceBankData& from, SLdrSamplerVoiceBankData& to);
  static SLdrSamplerVoiceBankData MakeCopy(const SLdrSamplerVoiceBankData& from);
};
CHECK_SIZEOF(SLdrSamplerVoiceBankData, 0x20);

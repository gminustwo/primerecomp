#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioSampleBankData final {
  CObjectId x0_;
  uint x10_;

  SLdrAudioSampleBankData();
  SLdrAudioSampleBankData(SLdrAudioSampleBankData&& other) = default;
  ~SLdrAudioSampleBankData();
  SLdrAudioSampleBankData& operator=(SLdrAudioSampleBankData&& other) = default;

  static void Load(SLdrAudioSampleBankData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioSampleBankData& from, SLdrAudioSampleBankData& to);
  static SLdrAudioSampleBankData MakeCopy(const SLdrAudioSampleBankData& from);
};
CHECK_SIZEOF(SLdrAudioSampleBankData, 0x14);

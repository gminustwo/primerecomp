#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAudioSampleBank final : SGOComponentProperties {
  CObjectId x8_;
  uint x18_;

  SLdrAudioSampleBank();
  SLdrAudioSampleBank(SLdrAudioSampleBank&& other) = default;
  ~SLdrAudioSampleBank() override;
  SLdrAudioSampleBank& operator=(SLdrAudioSampleBank&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAudioSampleBank& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioSampleBank& from, SLdrAudioSampleBank& to);
  static SLdrAudioSampleBank MakeCopy(const SLdrAudioSampleBank& from);
};
CHECK_SIZEOF(SLdrAudioSampleBank, 0x20);
